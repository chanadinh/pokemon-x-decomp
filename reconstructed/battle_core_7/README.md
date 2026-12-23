# Battle frontier helpers, batch 7

This milestone reconstructs 24 small `DllBattle.cro` functions in `10840000`-`10880000`
and `108a6000` up. Every one was called by already reconstructed code when it was chosen
(the frontier), and none has an uncovered callee other than import thunks, helpers that
other milestones already cover, and virtual calls; those are callbacks here. Each has a
live REA/Ghidra listing (session `outputs/rea-battle-14`).

Calls go through one callback, `call`, with the target address and up to five words;
three functions end by falling through into the function placed after them in the
module, which is the callback `next`. Aborts (REA's "FAULT")
are `abort`.

| Address | Function | Behavior |
| --- | --- | --- |
| `1084c808`, `1084c720`, `1084b3e8` | `px_battle_listed_*` | Is the value one of 3, 3 or 4 halfwords of a fixed list (`1086fe6c`, reused from battle_core_2) |
| `1084c0ec`, `108c8540` | `px_battle_import_7e4_of`, `px_battle_import_98c_of` | Tail call of an import with a word of the object |
| `1084aa9c`, `1084b81c`, `108544ec`, `108762f4`, `108c8754`, `1084bab4` | `px_battle_flag_40_of_1b`, `byte_10_of_10`, `byte_0_of_10`, `state_is_3`, `half_150`, `below_12` | Plain accessors and tests |
| `108568ec` | `px_battle_set_low_bit_b7` | Clear bit 0 of byte `+0xb7` of a record and, when a global flag byte is clear, OR in the argument |
| `108759c8` | `px_battle_store_abs_vector` | Copy three words; a negative first float is negated and a flag byte set (NaN, zero and -0.0 are not negative) |
| `1086c218` | `px_battle_record_35` | Command `0x35` through the writer (`1086c22c`) |
| `1085a18c` | `px_battle_reset_pair` | Five import calls on word `+0x65c`; two loop iterations and the final call with `s0` = 0.0 |
| `10871b10` | `px_battle_prior_equal_count` | Earlier entries of the ten-byte list at `+0x7ec` equal to entry `i` (0 for entry 4) |
| `1086dcc0` | `px_battle_find_in_list` | Index of a byte in that list (10 when absent), stored with the byte; falls through |
| `108683e4`, `10871bac` | `px_battle_entry_continue_68`, `_71` | Bounds-checked table entry (`+0x84 + 4 i` of word `+8`), then fall through |
| `1084af8c` | `px_battle_log_entry_slot` | Unless `1086c2cc` returns 10: commands `0x38` and `0x6a` for an entry |
| `10860270` | `px_battle_clear_target` | Release two references and clear a record |
| `10865118` | `px_battle_set_slot_value` | Clear slots 1-5, set one slot, commands `0x10` and `0x3c` |
| `108577b4` | `px_battle_clear_idle_35` | For six slots, clear byte `+0x35` unless a virtual test says to skip |
| `10870900` | `px_battle_combine_packed_3` | Three 5-bit codes of a word looked up and combined with `10860c80` and `10860b80` |

## Evidence

All 1656 instruction bytes and 36 literal bytes match live REA bytes and the original
`DllBattle.cro`. Four literal words (three halfword lists and one global) are ABS32
relocations whose original words and values are checked. REA's text stands where the
decoder refuses (`blx`, VFP forms).

## Validation

`make -C reconstructed/battle_core_7 test` runs 11831 cases (list contents,
every accessor byte, all float classes including NaN and -0.0, every branch of the
call sequences against an exact call log, whole-memory comparison after each update).
ASan/UBSan pass. 115 mutations are each detected.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms no overlap
with any other milestone (committed or on disk), that all 24 start inside the batch
ranges, and that each is a recorded callee of another milestone's function
([record](reproduction/record-comparison.json)).

## Limits

The calls, virtual calls and fall-through targets are callbacks. The fixed lists are
inputs (their relocated addresses), not data from the module. No running-game comparison
has been made. Static evidence and host comparisons do not establish a matching original
build.
