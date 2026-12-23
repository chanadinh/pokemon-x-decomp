Battle frontier helpers (batch 8) reproduction, 2026-12-23

  make -C reconstructed/battle_core_8 test
  python3 -I reconstructed/battle_core_8/reproduction/verify_rea.py     (REA session outputs/rea-battle-14; exporter outputs/rea-items/export_core_8.py)
  python3 -I reconstructed/battle_core_8/reproduction/check_bindings.py (output is record-comparison.json)
  python3 -I outputs/rea-items/mutate.py reconstructed/battle_core_8 outputs/rea-items/mutations_core_8.json   (245 mutations)
