Battle frontier helpers (batch 7) reproduction, 2026-12-23

  make -C reconstructed/battle_core_7 test
  python3 -I reconstructed/battle_core_7/reproduction/verify_rea.py     (REA session outputs/rea-battle-14; exporter outputs/rea-items/export_core_7.py)
  python3 -I reconstructed/battle_core_7/reproduction/check_bindings.py (output is record-comparison.json)
  python3 -I outputs/rea-items/mutate.py reconstructed/battle_core_7 outputs/rea-items/mutations_core_7.json   (115 mutations)
