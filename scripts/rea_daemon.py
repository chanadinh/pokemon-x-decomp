#!/usr/bin/env python3
"""Keep one REA MCP session warm and serve queued tool calls to several workers.

  python3 -I scripts/rea_daemon.py SESSION_DIR QUEUE_DIR

Starts scripts/run_rea_mcp.sh, performs the MCP handshake, writes `ready`,
then takes job files `QUEUE_DIR/<number>.json` ({"name": ..., "arguments":
...}) in numeric order. Each call is recorded in SESSION_DIR as
NNN-<tool>-request.json / NNN-<tool>-response.json, which is what
scripts/rea_query.py waits on; the newest call is named in `last.txt`, every
response is also appended to `mcp-transcript.jsonl`, and the server's stderr
goes to `mcp-stderr.log`. On exit it writes `stopped` with the reason.

Jobs are read as UTF-8 with carriage returns stripped, so a job written by a
Windows tool cannot inject a control character into the session. Files whose
names start with a dot are ignored (writers rename them into place).
"""
import json
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROTOCOL = '2025-06-18'


class Session:
    def __init__(self, directory, queue):
        self.dir, self.queue = directory, queue
        directory.mkdir(parents=True, exist_ok=True)
        queue.mkdir(parents=True, exist_ok=True)
        # Resuming into an existing session continues its numbering, so workers waiting on
        # this directory (scripts/rea_query.py) keep matching their answers.
        numbers = [int(p.name.split('-', 1)[0]) for p in directory.glob('*-request.json') if p.name[:3].isdigit()]
        self.seq = max(numbers, default=0)
        for stale in ('stopped', 'ready'):
            (directory / stale).unlink(missing_ok=True)
        self.stderr = open(directory / 'mcp-stderr.log', 'ab')
        self.proc = subprocess.Popen(['bash', str(ROOT / 'scripts/run_rea_mcp.sh')], stdin=subprocess.PIPE,
                                     stdout=subprocess.PIPE, stderr=self.stderr, cwd=ROOT)
        self.transcript = open(directory / 'mcp-transcript.jsonl', 'a', encoding='utf-8', newline='\n')

    def write(self, name, payload):
        (self.dir / name).write_text(json.dumps(payload, indent=2) + '\n', encoding='utf-8', newline='\n')

    def send(self, message):
        self.proc.stdin.write((json.dumps(message) + '\n').encode('utf-8'))
        self.proc.stdin.flush()

    def receive(self, wanted):
        while True:
            line = self.proc.stdout.readline()
            if not line:
                raise RuntimeError('REA MCP server exited')
            line = line.strip()
            if not line:
                continue
            try:
                message = json.loads(line)
            except json.JSONDecodeError:
                continue
            if message.get('id') == wanted and ('result' in message or 'error' in message):
                return message

    def call(self, label, method, params=None, notify=False):
        self.seq += 1
        request = {'jsonrpc': '2.0', 'method': method}
        if params is not None:
            request['params'] = params
        if not notify:
            request['id'] = self.seq
        name = f'{self.seq:03d}-{label}'
        self.write(f'{name}-request.json', request)
        self.send(request)
        (self.dir / 'last.txt').write_text(name + '\n', encoding='utf-8', newline='\n')
        if notify:
            return None
        message = self.receive(self.seq)
        response = {k: v for k, v in message.items() if k in ('result', 'error')}
        self.transcript.write(json.dumps(response) + '\n')
        self.transcript.flush()
        self.write(f'{name}-response.json', response)
        return response

    def jobs(self):
        def number(path):
            try:
                return int(path.stem)
            except ValueError:
                return None
        while True:
            pending = sorted((p for p in self.queue.glob('*.json') if not p.name.startswith('.')
                              and number(p) is not None), key=number)
            if not pending:
                if self.proc.poll() is not None:
                    raise RuntimeError('REA MCP server exited')
                time.sleep(0.2)
                continue
            for path in pending:
                try:
                    text = path.read_text(encoding='utf-8', errors='replace').replace('\r', '')
                    path.unlink()
                except FileNotFoundError:  # withdrawn by its writer between listing and reading
                    continue
                try:
                    job = json.loads(text)
                except json.JSONDecodeError as error:
                    (self.dir / 'rejected.log').open('a', encoding='utf-8').write(f'{path.name}: {error}\n')
                    continue
                yield job


def main():
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    session = Session(Path(sys.argv[1]), Path(sys.argv[2]))
    reason = 'stopped'
    try:
        session.call('initialize', 'initialize', {'protocolVersion': PROTOCOL, 'capabilities': {},
                                                  'clientInfo': {'name': 'pokemon-x-local-analysis', 'version': '1'}})
        session.call('notifications-initialized', 'notifications/initialized', notify=True)
        session.call('tools-list', 'tools/list')
        (session.dir / 'ready').write_text('ready\n', encoding='utf-8', newline='\n')
        for job in session.jobs():
            name = str(job.get('name', 'unknown'))
            session.call(name, 'tools/call', {'name': name, 'arguments': job.get('arguments', {})})
    except KeyboardInterrupt:
        reason = 'interrupted'
    except Exception as error:  # recorded for rea_query.py, which reports it
        reason = f'{type(error).__name__}: {error}'
    finally:
        (session.dir / 'stopped').write_text(reason + '\n', encoding='utf-8', newline='\n')
        (session.dir / 'last.txt').write_text(reason + '\n', encoding='utf-8', newline='\n')
        if session.proc.poll() is None:
            session.proc.terminate()


if __name__ == '__main__':
    main()
