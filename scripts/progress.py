#!/usr/bin/env python3
"""Count reconstructed code for the README's progress table.

Takes the union, by start address, of every implemented function in the
git-tracked milestones' evidence/functions.json (body_bytes) and
evidence/provenance.json (verified_functions[].instruction_bytes), plus any
milestone directories named on the command line (for batches not yet
committed). Where two records give one address, the larger size counts.

One main-program function (52 bytes) is reconstructed without a per-function
evidence record and is added as a constant, as in the published figures.

  python3 scripts/progress.py [extra_milestone_dir ...]
"""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOTAL_GAME = 8_782_284
TOTAL_MAIN = 4_439_772
TOTAL_DLLBATTLE = 840_188
FIXED_MAIN_FUNCTIONS, FIXED_MAIN_BYTES = 1, 52
CRO_BASE = 0x10000000


def tracked_dirs():
    out = subprocess.run(['git', '-C', str(ROOT), 'ls-files', 'reconstructed/*/evidence/functions.json',
                          'reconstructed/*/evidence/provenance.json'], capture_output=True, text=True, check=True)
    return sorted({Path(line).parts[1] for line in out.stdout.split()})


def rows(directory):
    found = {}
    functions = directory / 'evidence/functions.json'
    if functions.exists():
        for row in json.loads(functions.read_text(encoding='utf-8')):
            if row.get('implemented', True) and row.get('body_bytes'):
                a = int(str(row['address']), 16)
                found[a] = max(found.get(a, 0), int(row['body_bytes']))
    provenance = directory / 'evidence/provenance.json'
    if provenance.exists():
        data = json.loads(provenance.read_text(encoding='utf-8'))
        for row in data.get('verified_functions', []) if isinstance(data, dict) else []:
            if row.get('implemented', True) and row.get('instruction_bytes'):
                a = int(str(row['address']), 16)
                found[a] = max(found.get(a, 0), int(row['instruction_bytes']))
    return found


def main():
    names = tracked_dirs() + [Path(arg).name for arg in sys.argv[1:]]
    union = {}
    for name in dict.fromkeys(names):
        directory = ROOT / 'reconstructed' / name
        found = rows(directory)
        if name in sys.argv[1:] or any(Path(a).name == name for a in sys.argv[1:]):
            print(f'{name:24} {len(found):4} functions {sum(found.values()):7} bytes')
        for a, b in found.items():
            union[a] = max(union.get(a, 0), b)
    main_rows = {a: b for a, b in union.items() if a < CRO_BASE}
    cro_rows = {a: b for a, b in union.items() if a >= CRO_BASE}
    functions = len(union) + FIXED_MAIN_FUNCTIONS
    total = sum(union.values()) + FIXED_MAIN_BYTES
    print(f'all game code: {functions:,} functions, {total:,} bytes, {100 * total / TOTAL_GAME:.2f}%')
    print(f'main program: {len(main_rows) + FIXED_MAIN_FUNCTIONS:,} functions, '
          f'{sum(main_rows.values()) + FIXED_MAIN_BYTES:,} bytes, '
          f'{100 * (sum(main_rows.values()) + FIXED_MAIN_BYTES) / TOTAL_MAIN:.2f}%')
    print(f'DllBattle: {len(cro_rows):,} functions, {sum(cro_rows.values()):,} bytes, '
          f'{100 * sum(cro_rows.values()) / TOTAL_DLLBATTLE:.2f}%')


if __name__ == '__main__':
    main()
