Battle mid-band condition cases (batch 4, band 10880000-108a6000) reproduction, 2026-11-23

Implemented: 15 DllBattle functions of the band (see README.md for addresses).

  make -C reconstructed/battle_mid_4 test

Evidence verification against live REA observations and the original module
(analysis carrier as in reconstructed/battle_damage/reproduction/README.txt;
REA session outputs/rea-battle-11; exporter outputs/rea-moves/export_mid_4.py):

  python3 -I reconstructed/battle_mid_4/reproduction/verify_rea.py

Twelve functions have Ghidra listings; three (10880050, 108825fc, 10888380),
whose abort-helper calls REA lists as a single fault line, are listed by the
battle_power decoder from the live bytes. One literal word (10880184) is an
ABS32 relocation.

Overlap check (needs the other milestones' evidence):

  python3 -I reconstructed/battle_mid_4/reproduction/check_bindings.py

Its output is record-comparison.json. Mutation testing:
outputs/rea-moves/mutate_mid_4.py (mutations in mutations_mid_4.py).
