#!/usr/bin/env python3
"""Check the survey claims of battle_low_7 against REA's procedure list.

Needs outputs/rea-battle-10/267-list_procedures-response.json (REA's list_procedures of the
DllBattle carrier; not committed). Confirms that each of the 25 reconstructed functions is a
procedure of the carrier whose start lies in the half-open range 10802000-10840000, that none
is an import thunk, that no other milestone's evidence/functions.json lists any of them, and that
the function chosen as frontier (a fixed list in this script) is a recorded callee of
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
FUNCTIONS = (0x10808584, 0x10808c24, 0x10808d18, 0x1080afdc, 0x1080b0fc, 0x1080bda8, 0x1080c244,
             0x1080c354, 0x1080c3ec, 0x1080d694, 0x1080d7ac, 0x1080d840, 0x1080d8f4, 0x1080d984,
             0x1080d9ec, 0x1080da6c, 0x1080daec, 0x1080e824, 0x1080e8b0, 0x1080e9a0, 0x1080f804,
             0x10810c3c, 0x10811984, 0x10811a3c, 0x1082ad20)
# Chosen as frontier: a recorded callee of another milestone's function (battle_low_6's 108084b8 calls 1082ad20).
FRONTIER = (0x1082ad20,)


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
