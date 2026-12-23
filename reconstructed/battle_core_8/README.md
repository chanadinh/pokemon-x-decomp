# Battle frontier helpers, batch 8

This milestone reconstructs 18 `DllBattle.cro` functions of 8 to 264 bytes in `10840000`-`10880000`
and `108a6000` up. Every one was called by already reconstructed code when it was chosen
(the frontier), and none has an uncovered callee other than import thunks, helpers that
other milestones already cover or that stay open (they are callbacks here), and virtual
calls. Each has a live REA/Ghidra listing (session `outputs/rea-battle-14`); jump-table
functions were left out.

Calls go through one callback, `call`, with the target address and up to five words. Tail
branches and fall-through into the next function of the module (`10873158` into `10873164`,
`10874634`, `10874a74`, `1085dc68`, `10867a88`) are calls whose result is returned. Aborts
(REA's "FAULT") are `abort`; the host continues with the code after the fault idiom.

| Address | Function | Behavior |
| --- | --- | --- |
| `10873164`, `10873158` | `px_battle_group_entry_position`, `_of` | Find the key's group (four byte lower bounds, width 6), the entry of that group whose byte `+0x19` equals the key, and return the position of the n-th occurrence of the group number in the ten-byte list at `+0x7ec` (10 when absent); `10873158` loads its two arguments from words `+4` and `+8` and falls into it |
| `10869eb8` | `px_battle_byte_for_key` | Byte `+0x11e` of the first 14-byte entry (`+0x11c`, count at `+0x152`) whose halfword equals the key, else 0 |
| `108673f8` | `px_battle_row_contains` | Is the key in either of the two byte lists (`+4`, `+9`; counts in the halfwords at `+0` and `+2`) of a 14-byte table row (abort for index 6 and up) |
| `10876308` | `px_battle_dispatch_if_state_3` | Only when byte `+0x694` is 3: store the new state and tail call the member-function pointer of its 24-byte table entry (plain or virtual, with an arithmetic `this` adjustment) |
| `108713a0` | `px_battle_ratio_fixed_4096` | `halfword +0x10` over `halfword +0xe` as a 12-bit fixed point value, rounded away from zero; division by zero saturates, 0/0 is 0 (double precision, `vcvt.s32.f64` semantics) |
| `10853d20` | `px_battle_sum_offsets` | Sum the float triples at `+0x28` along the `+0xc` chain of a record up to a stop record and store the sum, with the high bits of byte `+0xb7` cleared, in another record |
| `10856954` | `px_battle_release_children` | When byte `+0xa0` is 1, clear it and a few fields, call the virtual method `+4` of the three children at `+0x7c`, `+0x80`, `+0x84` and null them, set byte `+8` |
| `1086b098` | `px_battle_log_message_1f` | Optionally set bit 0 of byte `+0x16c` and write command `0x1f`; then a fixed sequence of message-builder calls around the word at `+0x437c` |
| `10867a88`, `1084aaac` | `px_battle_open_entry_d`, `_3_4` | Allocate a typed entry (`10869f7c`), fill its fields along one of two paths chosen by an import-like test, set bit 23, then tail call `10867b48` (and, for `1084aaac`, `108658d4(0x53, 1)`) |
| `108712c0` | `px_battle_claim_slot` | Claim slot `index` unless taken, set its fields, fill ten words with `0x1f`, and call `1086f878` unless the six-bit window of the packed argument is `0x1f` |
| `10869784` | `px_battle_remove_word` | Remove the first word equal to the key from the array and decrement the two counts (`+0x6e`, `+0x70`) |
| `1086a7fc` | `px_battle_move_entry_to_free` | Move the 16-byte entry at an address to the first free slot at or after `start` by shifting the entries between, through a scratch copy; -1 unless it lies after the free slot |
| `10874634` | `px_battle_word_4_continue` | Load word `+4` and fall into `1087463c` with the other registers unchanged |
| `10874a74`, `10871850` | `px_battle_mark_b66_continue`, `px_battle_marker_10a8_check` | Trace marker (`108fcb18 +0x6c` = `0xb66` or `0x10a8`); the first tail calls `10855830`, the second tests an import with a flag |
| `1085dc68` | `px_battle_select_byte_c2_c3` | Select byte `+0xc2` or `+0xc3` by selector 0-3 (abort above), continuing into `1085dce4` for object kinds 1, 2 and 4 |

## Evidence

All 2716 instruction bytes and 60 literal bytes match live REA bytes and the original
`DllBattle.cro`. Six literal words (the trace global twice, the global at `108f8328` and
three tables) are ABS32 relocations whose original words and values
are checked; the other literals are the marker constants, `0x183` and three doubles
(0.0, 4096.0, 0.5). REA's text stands where the decoder refuses (`blx`, `mul`, some `ldr` forms, VFP forms).

## Validation

`make -C reconstructed/battle_core_8 test` runs 53651 cases (every key group and abort,
member-pointer dispatch with positive and negative adjustments, the fixed-point ratio against
an exact integer model including saturation, chains of float triples, all branches of the
call sequences against an exact call log, whole-memory comparison after each update).
ASan/UBSan pass. 245 mutations are each detected; the mutations that were equivalent in
the reachable domain (for example the sign of the rounding constant, which only matters for
negative or NaN ratios that the unsigned inputs cannot produce, and loop bounds that cannot
change a result) were replaced by observable ones.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms no overlap
with any other milestone (committed or on disk), that all 18 start inside the batch
ranges, and that each is a recorded callee of another milestone's function
([record](reproduction/record-comparison.json)). At the time of this batch every one had
at least one committed caller.

## Limits

The calls, virtual calls and fall-through targets are callbacks, so the registers the
original leaves for them (for example `r1`-`r3` after a call) are modelled only where a
listing sets them. The fixed tables are inputs (their relocated addresses), not data from
the module. Floating-point cases avoid NaN operands in the sums; the three-float sum uses
host `float` arithmetic. No running-game comparison has been made. Static evidence and
host comparisons do not establish a matching original build.
