Battle mid-band script-command handlers (batch 6, band 10880000-108a6000) reproduction, 2026-12-23

Implemented: 21 DllBattle functions of the band (see README.md for addresses).

  make -C reconstructed/battle_mid_6 test

Evidence verification against live REA observations and the original module
(analysis carrier as in reconstructed/battle_damage/reproduction/README.txt;
REA session outputs/rea-battle-14; exporter outputs/rea-moves/export_mid_6.py):

  python3 -I reconstructed/battle_mid_6/reproduction/verify_rea.py

All 21 functions have Ghidra listings. None has a literal pool or an ABS32
relocation, so literals.json, data.json and relocations.json are empty.

Overlap check (needs the other milestones' evidence):

  python3 -I reconstructed/battle_mid_6/reproduction/check_bindings.py

Its output is record-comparison.json. Mutation testing:
outputs/rea-moves/mutate_mid_6.py (mutations in mutations_mid_6.py).
