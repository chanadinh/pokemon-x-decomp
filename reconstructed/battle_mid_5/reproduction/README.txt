Battle mid-band script-command handlers and related functions (batch 5, band 10880000-108a6000) reproduction, 2026-12-23

Implemented: 20 DllBattle functions of the band (see README.md for addresses).

  make -C reconstructed/battle_mid_5 test

Evidence verification against live REA observations and the original module
(analysis carrier as in reconstructed/battle_damage/reproduction/README.txt;
REA session outputs/rea-battle-14; exporter outputs/rea-moves/export_mid_5.py):

  python3 -I reconstructed/battle_mid_5/reproduction/verify_rea.py

Nineteen functions have Ghidra listings; one (10882338, the case 4c), whose
abort-helper calls REA lists as FAULT lines, is listed by the battle_power
decoder from the live bytes. Four literal words (108802a4, 10887a78, 108a09e4,
108a09e8) are ABS32 relocations; three more literal words are float constants.

Overlap check (needs the other milestones' evidence):

  python3 -I reconstructed/battle_mid_5/reproduction/check_bindings.py

Its output is record-comparison.json. Mutation testing:
outputs/rea-moves/mutate_mid_5.py (mutations in mutations_mid_5.py).
