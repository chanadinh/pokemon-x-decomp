# Battle client-side screen methods, batch 6

This milestone reconstructs 28 small `DllBattle.cro` functions in `10840000`-`10880000`
and `108a6000` up: methods of the battle screen objects (`108410c8` to `108444fc`
and a few in `1085`-`1087`), mostly an outward clone family. None had a committed
caller when it was chosen, none has an uncovered callee other than import thunks
and virtual calls (callbacks here). Each has a live REA/Ghidra listing (session
`outputs/rea-battle-11`).

Most methods begin with a trace marker: word `+0x6c` of the global `108fcb18` is
set to a constant unique to the method unless it already has it. The constant is
part of each function's identity and appears in its name (`px_ui_*_<marker>`).

| Address | Function | Behavior |
| --- | --- | --- |
| `10842270`, `10843000`, `108435a0`, `1084397c`, `10843ac8`, `108444bc`, `1084456c` | `px_ui_mark_*` | Only the trace marker |
| `1084224c`, `10844060` | `px_ui_true_*` | Marker, then return 1 |
| `10842290`, `10872188` | `px_ui_reset_14f8`, `px_ui_reset_f96` | Marker and clear a few words and bytes |
| `10843020`, `10843aa0`, `108435c0`, `10874f4c` | `px_ui_half_220`, `px_ui_byte_224`, `px_ui_byte_225`, `px_ui_free_93` | Marker and a field of the helper object at `+0x190` |
| `108410c8`, `1084399c`, `10842660` | `px_ui_set_742`, `px_ui_clear_byte_1375`, `px_ui_set_state_712` | Marker and small stores |
| `108439c8`, `1085fa68`, `10876360`, `10856670` | `px_ui_signed_byte_840`, `px_ui_entry_key`, `px_ui_clear_19`, `px_ui_group_list` | Plain accessors and a clear (group list address `+28 group +4`, abort for 4 or more) |
| `10878668`, `10878c70`, `10879624` | `px_ui_above`, `px_ui_equals`, `px_ui_differs` | Compare the import `10800484(0x100)` with a word |
| `1084344c`, `10842c0c`, `10842c30` | `px_ui_state_is_68`, `_a0`, `_67` | Tests of the state id returned by the virtual method at `+0x80` |

## Evidence

All 948 instruction bytes and 144 literal bytes match live REA bytes and the
original `DllBattle.cro`. 18 literal words (the trace global) are ABS32
relocations whose original words and values are checked; the other literals are
the marker constants. REA's text stands where the decoder refuses (`blx`).

## Validation

`make -C reconstructed/battle_core_6 test` runs 757 cases (every marker from several
starting values, with neighbouring words checked untouched, every field store against
a poison pattern, all state ids and comparison values). ASan/UBSan pass. 54 mutations
are each detected.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms no overlap
with any other milestone (committed or on disk) and that all 28 start inside the batch
ranges ([record](reproduction/record-comparison.json)). The frontier list is empty.

## Limits

The virtual calls and imports are callbacks. No running-game comparison has been made.
Static evidence and host comparisons do not establish a matching original build.
