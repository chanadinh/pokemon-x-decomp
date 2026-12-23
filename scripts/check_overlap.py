#!/usr/bin/env python3
"""Report functions claimed by more than one milestone.

  python3 scripts/check_overlap.py battle_low_5 battle_core_6

Reads every reconstructed/*/evidence/functions.json on disk (implemented rows
only) and lists each address that the named milestones share with any other
milestone. Exits non-zero on an overlap.
"""
import collections
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
owners = collections.defaultdict(list)
for path in sorted(ROOT.glob('reconstructed/*/evidence/functions.json')):
    for row in json.loads(path.read_text(encoding='utf-8')):
        if row.get('implemented', True):
            owners[int(str(row['address']), 16)].append(path.parts[-3])
named = set(sys.argv[1:])
clash = {hex(a): o for a, o in sorted(owners.items()) if len(o) > 1 and named & set(o)}
for name in sys.argv[1:]:
    print(f'{name}: {sum(1 for o in owners.values() if name in o)} functions')
print('overlaps:', clash if clash else 'none')
sys.exit(1 if clash else 0)
