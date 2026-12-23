#!/usr/bin/env python3
"""Check the survey claims of battle_low_6 against REA's procedure list.

Needs outputs/rea-battle-10/267-list_procedures-response.json (REA's list_procedures of the
DllBattle carrier; not committed). Confirms that each of the 25 reconstructed functions is a
procedure of the carrier whose start lies in the half-open range 10802000-10840000, that none
is an import thunk, that no other milestone's evidence/functions.json lists any of them, and that
the two functions chosen as frontier (a fixed list in this script) are each a recorded callee of
another milestone's function.
The output holds only facts that later milestones cannot change. No original data is
retained; the output is a summary.
"""
import argparse
import json
import re
import sys
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve()
LOW, HIGH = 0x10802000, 0x10840000
FUNCTIONS = (0x10806ae4, 0x10806b78, 0x1080703c, 0x108070b0, 0x108083c0, 0x10808434, 0x108084b8, 0x10808634,
             0x1080890c, 0x10808f84, 0x1080979c, 0x108099d8, 0x10809814, 0x10809a4c, 0x10809abc, 0x1080b088,
             0x1080b1b4, 0x1080c2ec, 0x1080c49c, 0x1080c51c, 0x1080c598, 0x1080cabc, 0x1080cba8, 0x1081cb44,
             0x1083b030)
# Chosen as frontier: each is a recorded callee of another milestone's function (battle_moves_12 calls 1081cb44, battle_low_5 calls 1083b030).
FRONTIER = (0x1081cb44, 0x1083b030)


def run(root):
    listing = root / 'outputs/rea-battle-10/267-list_procedures-response.json'
    entries = json.loads(listing.read_text())['result']['structuredContent']['normalized_result']
    procedures = {int(e['address'], 16): e['procedure'] for e in entries
                  if e['address'].startswith('0x') and not e['procedure']['external']}
    mine = HERE.parents[1].name
    for function in FUNCTIONS:
        if function not in procedures or not LOW <= function < HIGH or procedures[function]['thunk']:
            raise ValueError('%#x is not a plain procedure of the range' % function)
    covered_elsewhere, called = set(), set()
    for functions in sorted((root / 'reconstructed').glob('*/evidence/functions.json')):
        if functions.parents[1].name == mine:
            continue
        for row in json.loads(functions.read_text()):
            covered_elsewhere.add(int(row['address'], 16))
            for callee in row.get('callees') or []:
                called.add(int(callee if isinstance(callee, str) else callee['address'], 16))
    clash = sorted(hex(f) for f in FUNCTIONS if f in covered_elsewhere)
    if clash:
        raise ValueError('Already reconstructed elsewhere: %s' % clash)
    if not set(FRONTIER) <= set(FUNCTIONS) or not set(FRONTIER) <= called:
        raise ValueError('A frontier function is not called from another milestone')
    return {'reconstructed_here': len(FUNCTIONS), 'frontier_functions': len(FRONTIER),
            'every_frontier_function_called_from_another_milestone': True, 'all_match': True}


def main():
    root = HERE.parents[3]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.parse_args()
    try:
        record = run(root)
    except (OSError, ValueError, KeyError) as exc:
        parser.exit(1, f'error: {exc}\n')
    json.dump(record, sys.stdout, indent=2)
    print()


if __name__ == '__main__':
    main()
