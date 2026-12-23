Battle high-address functions (batch 1) reproduction, 2026-12-23

  make -C reconstructed/battle_high_1 test
  python3 -I reconstructed/battle_high_1/reproduction/verify_rea.py     (REA session outputs/rea-battle-14; exporter outputs/rea-high/export_high_1.py)
  python3 -I reconstructed/battle_high_1/reproduction/check_bindings.py (output is record-comparison.json)
  python3 -I outputs/rea-high/mutate.py reconstructed/battle_high_1 outputs/rea-high/mutations_high_1.json   (507 mutations)
