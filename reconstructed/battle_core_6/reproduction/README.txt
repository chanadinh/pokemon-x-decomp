Battle client-side screen methods (batch 6) reproduction, 2026-11-23

  make -C reconstructed/battle_core_6 test
  python3 -I reconstructed/battle_core_6/reproduction/verify_rea.py     (REA session outputs/rea-battle-11; exporter outputs/rea-items/export_core_6.py)
  python3 -I reconstructed/battle_core_6/reproduction/check_bindings.py (output is record-comparison.json)
  python3 -I outputs/rea-items/mutate.py reconstructed/battle_core_6 outputs/rea-items/mutations_core_6.json   (54 mutations)
