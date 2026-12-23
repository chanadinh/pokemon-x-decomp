Battle low-address command handlers, batch 7 (10802000-10840000): reproduction, 2026-12-23

Implemented: 25 DllBattle functions of the band (see README.md for addresses).

  make -C reconstructed/battle_low_7 test

Evidence verification against live REA observations and the original module
(analysis carrier as in reconstructed/battle_damage/reproduction/README.txt;
REA session outputs/rea-battle-14 for the analyses and the byte reads):

  python3 -I reconstructed/battle_low_7/reproduction/verify_rea.py

All 25 are Ghidra functions. REA one-line FAULT is the four-instruction abort call; the retained listings carry the four instructions, checked by bytes and decoder. Four pointer literals are ABS32 relocations (the code pointer 108072e4 twice, the data object 108d10d8 twice), checked by the verifier.

Survey check (needs outputs/rea-battle-10/267-list_procedures-response.json, which is
not committed):

  python3 -I reconstructed/battle_low_7/reproduction/check_bindings.py

Its output is record-comparison.json.

The evidence was exported by outputs/rea-abilities/export_batch.py low7; the
mutations are listed in outputs/rea-abilities/mutations_low7.py and run by
outputs/rea-abilities/mutate.py low7. The planning listings came from
outputs/rea-abilities/low_frontier.py and low6_list.py.
