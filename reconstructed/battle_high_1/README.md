# Battle high-address functions, batch 1 (108a6000 and up)

This milestone reconstructs 35 `DllBattle.cro` functions of 16 to 504 bytes at `108a6000` and
up, the first batch of the "high" lane (this lane takes every function from that address on).
One of them, `108c9b28`, was called by already reconstructed code when it was chosen (the
frontier; `108c76b0` is called by the batch `battle_low_8`, which was not committed yet); the
rest are coherent families of small object methods around `108c4e70`-`108ccf77`: tear-down and
release methods, virtual-method queries, and forwarders that call a virtual method and tail
call a helper. None has an uncovered callee other than import thunks, helpers that stay open
(they are callbacks here) and virtual calls. Each has a live REA/Ghidra listing (session
`outputs/rea-battle-14`); no jump-table function is included.

Calls go through one callback, `call`, with the target address and up to five words. A virtual
call reads the method pointer from the table at the object's first word and calls it with the
object. Tail branches are calls whose result is returned. `108c825c` and `108c7638` run on
into the code that follows (`108c8288`, and a second entry inside the same REA body); the first
calls the second directly. Aborts (REA's "FAULT") are `abort`; the host continues with the
code after the fault idiom.

| Address | Function | Behavior |
| --- | --- | --- |
| `108c6d24`, `108c6d4c` | `px_battle_high_init_self_pointer`, `px_battle_high_call_066c_then_01c4` | The first calls `10801cac` and stores the object's own address at `+0x48`; the second calls `1080066c` and tail calls `108001c4` with its result |
| `108c6d9c`, `108c6d64` | `px_battle_high_reset_table_free_buffer`, `_delete` | Store the table address `108db930` (a relocated literal) at `+0`, free the buffer at `+0x14` through `10800234` and null it; the second then tail calls `108001c4` on the object |
| `108ccebc` | `px_battle_high_reset_table_release_children` | Store the table address `108db898` at `+0` and release the children at `+0x34`, `+0x38`, `+0x3c` with their method `+4` |
| `108cc8a4`, `108ccb84`, `108ccf20` | `px_battle_high_release_children_a`, `_b`, `_c` | Three byte-identical bodies: release the same three children, the last by tail call (0 when it is absent) |
| `108c9e58` | `px_battle_high_clear_word_and_byte` | Zero the word at `+0` and the byte at `+4`, return the object |
| `108c8440`, `108c758c` | `px_battle_high_byte_5_nonzero`, `px_battle_high_slot_838_empty` | Byte `+5` is nonzero; word `+0x838` of the 56-byte entry `index` is zero |
| `108c7424` | `px_battle_high_pool_address` | Call `1080019c`, follow `+0x1c` and the word it points to, add `0x129a8` |
| `108c8f08`, `108c8f94`, `108c8760` | `px_battle_high_kind_is_1_or_3`, `_kind_not_4`, `px_battle_high_both_flags_set` | Virtual-method (`+0x5c`, `+0x60`, `+0x98`) results tested against 1/3, 4, and two flag bytes (`+0x4e`, `+0x15a`) |
| `108c75e0`, `108c7638`, `108c924c` | `px_battle_high_flags_match_815`, `_flag_by_index_84`, `px_battle_high_select_flag_or_value` | Bit 0 of a virtual result against byte `+0x815` of the object at `+0xc`; the flag byte `+0x84 + index` of that object (abort from index 4); the value or its bit 0 chosen by a virtual test |
| `108c8e4c` | `px_battle_high_limit_below_virtual` | Is the byte at `+8+5*index+2` below the virtual result (`+0x94` or `+0x98` by the byte at `+8+5*index`) of the object at `+4` (abort for index 6 and up) |
| `108c4e70`, `108c45d0` | `px_battle_high_condition_kind_5`, `_kind_2` | Conditions that need kind 5 (two calls, `1084c5a8` then `108007a4`) or kind 2 (`1084bfc0` compared with the sixth argument, and the fifth argument at most 3) |
| `108c7924` | `px_battle_high_side_code` | `(byte +0x815 & 1) ^ 1`, replaced by the candidate `code + 2 * (value & 1)` when `10870368` accepts it |
| `108c9b28` | `px_battle_high_find_recent_entry` | Walk the ring of 8-byte entries backwards from the cursor at `+0` (wrapping through `0x18f`) and return the halfword of the first live entry whose key matches; 0 at the cursor or at an empty entry |
| `108c8f80`, `108c91fc`, `108c9018`, `108c9220` | `px_battle_high_halfword_of_79b0`, `px_battle_high_forward_82f4_to_6670`, `_forward_vcall_110_to_707d0`, `_forward_vcall_5c_to_f7c4` | Forwarders: a call of a helper on a field of the object (halfword of the result; or two calls; or a virtual call followed by a tail call) |
| `108c825c`, `108c8288` | `px_battle_high_forward_vcall_5c_to_8288`, `px_battle_high_adjust_f7c8_by_kind_3` | The first makes a virtual call and runs on into the second with the word at `+0xc`; the second adds 2 (masked to a byte) to the result of `1086f7c8` when the byte at `[+0x10] + 1` is 3 |
| `108c5df4`, `108c5cc8` | `px_battle_high_forward_when_active`, `px_battle_high_clear_flag_64_when_active` | When the virtual test `+0x98` holds: tail call `10801d14` with the target at `+0xb0` and two words of the record at `+0x68`; or call `10800a74` and clear byte `+0x64` |
| `108bc73c`, `108bc710`, `108c78c0` | `px_battle_high_byte_19_tail_4`, `px_battle_high_check_then_forward`, `px_battle_high_position_or_ff` | Byte `+0x19` with 4 tail called into `10880264`, or tested by `1087c024` before `108678f8`; `10873164`'s position 10 mapped to `0xff`, else tail call `10872954` |
| `108c76b0` | `px_battle_high_record_slot` | Only when the state byte at `[+0x10]` is 3: find the key group of the record's byte `+0x19` (the four lower bounds at `108d10db`, abort when none), pick the own or other slot table (`+0x18c` / `+0x1c8`), the slot (0 or 3 plus the offset in the group, abort from 6 up) by the side byte `+0x815`, store the record's halfword `+0xc` and byte `+0x153`, and the second record's three fields unless both keys are real and on the same side of `0xc` |

## Evidence

All 2368 instruction bytes and 20 literal bytes match live REA bytes and the original
`DllBattle.cro`. Four of the five literal words (`108db930` twice, `108db898` and the group bounds
`108d10db`) are ABS32 relocations whose original words and
values are checked; the fifth is the constant `0x18f`. Three REA bodies include a 4-byte
range at a branch target outside the function (`108707d0`, `1086f7c4`, `10801d14`); these are
verified as listed. REA's text stands where the decoder refuses (`blx`, some `ldr` and `ldrb`
forms).

## Validation

`make -C reconstructed/battle_high_1 test` runs 20128 cases (every virtual-method result
against the flags it feeds, every release combination of the three children, all branches of the call
sequences against an exact call log, the ring-buffer walk against a reference walk
over wrapped, empty and unmatched entries, and the slot-table update against a reference
model over thousands of random group bounds, keys, sides and second records including the abort
paths; whole-memory comparison after each update). ASan/UBSan pass. 507 mutations are
each detected. Mutants that were equivalent in the reachable domain (for example masking
the loop counter or the side code with `0x7f` instead of `0xff`, which only matters for
values that cannot occur) and mutants that did not build under `-Werror` (a deleted
assignment that leaves a variable unused) were replaced by observable ones.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms no overlap
with any other milestone (committed or on disk), that all 35 start inside the batch
range, and that the frontier function `108c9b28` is a recorded callee of another milestone's
function ([record](reproduction/record-comparison.json)). At the time of this batch it had a
committed caller (`battle_moves_2`).

## Limits

The calls, virtual calls and tail-call targets are callbacks, so the registers the original
leaves for them are modelled only where a listing sets them or an input is passed on
unchanged. The fixed tables are inputs (their relocated addresses), not data from the
module. The names and the description of the object kinds are analyst interpretations. The
bodies of `108cc8a4`, `108ccb84` and `108ccf20` are identical. No running-game comparison
has been made. Static evidence and host comparisons do not establish a matching original build.
