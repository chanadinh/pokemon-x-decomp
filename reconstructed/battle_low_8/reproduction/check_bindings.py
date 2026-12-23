#!/usr/bin/env python3
"""Check the survey claims of battle_low_8 against REA's procedure list.

Needs outputs/rea-battle-10/267-list_procedures-response.json (REA's list_procedures of the
DllBattle carrier; not committed). Confirms that each of the 26 reconstructed functions is a
procedure of the carrier whose start lies in the half-open range 10802000-10840000, that none
is an import thunk, and that no other milestone's evidence/functions.json lists any of them.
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
FUNCTIONS = (0x10806f70, 0x10807878, 0x10807930, 0x10807a4c, 0x10807e78, 0x10807f20, 0x10808054, 0x10808300,
             0x10808708, 0x10808810, 0x10808994, 0x10808b0c, 0x10808fec, 0x108098e4, 0x10809b2c, 0x1080bb98,
             0x1080c8a0, 0x1080c9ac, 0x1080d3d0, 0x1080d594, 0x1080eb3c, 0x1080ed7c, 0x1080fdb0, 0x1080ff24,
             0x1080ffc4, 0x10810384)


def run(root):
    listing = root / 'outputs/rea-battle-10/267-list_procedures-response.json'
    entries = json.loads(listing.read_text())['result']['structuredContent']['normalized_result']
    procedures = {int(e['address'], 16): e['procedure'] for e in entries
                  if e['address'].startswith('0x') and not e['procedure']['external']}
    mine = HERE.parents[1].name
    for function in FUNCTIONS:
        if function not in procedures or not LOW <= function < HIGH or procedures[function]['thunk']:
            raise ValueError('%#x is not a plain procedure of the range' % function)
    covered_elsewhere = set()
    for functions in sorted((root / 'reconstructed').glob('*/evidence/functions.json')):
        if functions.parents[1].name == mine:
            continue
        for row in json.loads(functions.read_text()):
            covered_elsewhere.add(int(row['address'], 16))
    clash = sorted(hex(f) for f in FUNCTIONS if f in covered_elsewhere)
    if clash:
        raise ValueError('Already reconstructed elsewhere: %s' % clash)
    return {'reconstructed_here': len(FUNCTIONS), 'all_match': True}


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
