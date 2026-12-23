# Battle frontier helpers, batch 9

This milestone reconstructs 20 `DllBattle.cro` functions of 72 to 264 bytes in `10840000`-`10880000`
and `108a6000` up. Every one was called by already reconstructed code when it was chosen
(the frontier), and none has an uncovered callee other than import thunks, helpers that
other milestones already cover or that stay open (they are callbacks here), and virtual
calls. Each has a live REA/Ghidra listing (session `outputs/rea-battle-14`). Eight of them
dispatch through a jump table (`ldrcc pc, [pc, rN, lsl #2]` over a bounded index); the
tables are modelled as `switch` statements from the relocated words of the original module
(the previous batch left such functions out).

Calls go through one callback, `call`, with the target address and up to five words. Tail
branches and the one fall-through into the next function of the module (`10874420`) are
calls whose result is returned. Aborts (REA's "FAULT") are `abort`; the host continues with
the code after the fault idiom. Registers that a callee leaves behind and the listing does
not set are passed as 0.

| Address | Function | Behavior |
| --- | --- | --- |
| `108743a8` | `px_battle_stat_half_for_kind` | Jump table over `kind - 6` of a call of `108620d4`: kinds 6 and 7 give 6, kinds 8 to 12 give the halfwords at `+0xf6` ... `+0xfe`, any other kind falls into `10874420` with the object in `r0` and `r3` |
| `10860e00` | `px_battle_kind_flags` | Jump table over a kind below 6: 1, 3, 4 and 5 give 1; 2 gives `((n + 2) << 3 & 0x1f8) \| 2` for `n` from a call of `108003dc(word +0x54 of 108fca00, 3)`; 0 and 6 up abort and give 0 |
| `10872954` | `px_battle_parity_value` | Jump table over the byte at `+1` of the record at `+0x10`: whether bit 0 of the value equals the byte at `+0x816` picks a row (five bytes) of the table `108d1d00` (kind 1) or `108d1d0a` (kinds 2 and 3) indexed by the value halved, or a small result (kinds 0 and 4); kinds 5 up abort |
| `1086de1c` | `px_battle_kind_count_code` | Jump table over a kind below 5 that only limits the count (0, below 2, below 3, 0, no limit; abort otherwise, also for kinds 5 up), then `(2 * count + 1 - (value & 1)) & 0xff` |
| `1084b82c` | `px_battle_twelve_minus_byte` | Jump table over an index 1 to 7 (abort for 0 and 8 up): 12 minus the signed byte at `+0x103 + index` |
| `10850998`, `1084fe30` | `px_battle_apply_offsets_f44c`, `_f908` | Jump table over the byte at `+0xe1` (8 and 10 entries) gives an index into the 24-byte entries of `108cf44c` or `108cf908`; calls `108015ec`, `108015f4`, `108568ec(1)` and tail calls `10853d20(word +0xf4, entry word +8)` |
| `108706e4` | `px_battle_add_clamped` | Add an amount to a record at `+0x10c`: clamp the 16-bit total below `0x1ff`, then add to one of six bytes chosen by a jump table (offsets 2, 3, 4, 6, 7, 5; abort above), clamped to `0xfc`; set the flag byte `+9` |
| `10874810` | `px_battle_entry_half` | A record of the object (`+8`) or of the data block `10b07ad8` (`+0x33c`, null when the halfword at `+0x1ab0` is 0, abort when the byte at `+0x11` is 0); stores the address `+4` through the pointer and returns the halfword at `+2` |
| `1087168c` | `px_battle_prune_halves` | Clear the halfword pair at `+0x2a0`, walk the three halfwords at `+0xa48` of the owner and clear those that a call of `1080031c` rejects (or all when the byte at `+0x4b` is 1); 1 when one was kept |
| `10871e3c` | `px_battle_marker_1085_check` | Trace marker `0x1085`; 1 when word `+0x6b8` is `0xff`, else 0 unless `108003f4(0xd025c, -1)` accepts, then the result of `10801094(word, 3 or 2)` |
| `1084b67c` | `px_battle_slots_compatible` | Two entries of the 24-word table at `+0x84` of the block at `+8` (abort for index 24 up or an empty entry); only for kind 2 of the record at `+0x10` of the owner, and when the flag passes `1080049c(flag, 0xb)`, whether `108673f8` of the two `10873164` positions is 0 |
| `1086ed04` | `px_battle_clear_ready_flags` | For each of four units in use (`+0x27` is not `0xff`): abort unless its state byte `+0x1782` is 0 or 4, clear it, and call `1086eff8` when the high nibble of the byte `+0x1783` is set |
| `1086fde0` | `px_battle_switch_slot_owner` | Change the byte at `+9`: when word `+0x29c` is set release the word at `+0x34` and call `1086fd30(10)`; then claim slot 10 with `108712c0` for a non-zero owner |
| `10871a58` | `px_battle_reset_and_start` | Marker `0x12b4`; reset the bytes around `+0x6c8`, two virtual calls (`+0xbc`, `+0xc0`), the first non-zero result is returned, else a tail call of `1080024c` |
| `1086fbcc` | `px_battle_push_history` | Per-unit history of six entries of eight bytes: when full, shift five entries with `108747fc`, then add the value and count up to 6 |
| `10871718` | `px_battle_collect_halves` | When the byte at `+0xe8` is 0, copy one halfword of the word at `+0xd8` into the list at `+0xec` (count from the word at `+0xd4`), set the byte; then push those values onto the three-halfword list of the owner (the original also tests the byte and the index against the count again and would take 0; both tests always hold at that point) |
| `10874a94` | `px_battle_reset_and_query` | Marker `0xb55`; reset the bytes around `+0x6c8`, fill three of them with virtual calls (`+0x10c`), store a byte at `+0x740` and set word `+0x6b8` to 100 when a virtual call (`+0xbc`) answers |
| `1086fff0` | `px_battle_load_stats` | Store the flag, call the owner's getters into bytes `+0x100`, `+0x101`, `+0x103` (`+0x102` = `0x12`) and five halfwords `+0xf6` ... `+0xfe`; for halfword `+0xc` = `0x1ec` and a zero flag clear the low five bits of `+0x1b` and store a halfword at `+0x14e`; tail call `108009b4` |
| `1086eef4` | `px_battle_queue_message` | Call `1086eff8` when the global byte at `108fca00` is set; for each of four units in use, mark it busy (abort when it already is), store the kind and length, copy the payload (`1080042c`), clear two words and the low nibble of the flags |

## Evidence

All 3220 instruction bytes and 300 literal bytes match live REA bytes and the original
`DllBattle.cro`. 65 literal words are ABS32 relocations whose original words and values
are checked: ten literal addresses (the trace global three times, `108fca00` twice, the two
five-byte-row tables, `10b07ad8` and the two 24-byte-entry tables) and the 55 words of the
eight jump tables. Each jump table is retained as literals; the verifier checks that the
dispatch instruction sits eight bytes before the table, that every word is a relocation, and
that every target is an instruction of the function. The other literals are the marker
constants and offsets (`0x1783`, `0x1ab0`, `0x1085`, `0xd025c`, `0x12b4`, `0xd002b`, `0xa48`,
`0xb55`, `0x14e`, `0x1fe`). REA's text stands where the decoder refuses (`blx`, halfword
`ldrh`/`strh` forms).

## Validation

`make -C reconstructed/battle_core_9 test` runs 8230 cases (every table index and the
out-of-range ones, all branches of the clamps, the member and virtual calls against an exact
call log, whole-memory comparison after each update). ASan/UBSan pass. 739 mutations
(each literal, comparison, boolean operator and sum, and each statement of the 20 functions,
and a hand-picked set of replacements) are each detected. Nineteen generated mutations were
equivalent (listed with the reason in [`reproduction/README.txt`](reproduction/README.txt)) and
were removed; twenty that did not compile were replaced by compiling forms (for example an
assignment to a constant instead of a removed statement). Observing two of the original's
behaviors needed more than final memory: the tests count the stores to the method marker
(the original stores only when it differs) and to the full history counter.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms no overlap
with any other milestone (committed or on disk), that all 20 start inside the batch
ranges, and that each is a recorded callee of another milestone's function
([record](reproduction/record-comparison.json)). At the time of this batch every one had
at least one caller in another milestone; for five of them (`1087168c`, `10871718`,
`10871a58`, `10871e3c`, `10874810`) the only callers are in the not yet committed
`battle_low_8`.

## Limits

The calls, virtual calls and fall-through targets are callbacks, so the registers the
original leaves for them (for example `r1`-`r3` after a call) are modelled only where a
listing sets them. The fixed tables are inputs (their relocated addresses), not data from
the module; the jump tables are checked against the module but the `switch` statements are
the reconstruction's own coding of them. The list at `+0xa48` of the owner holds three
halfwords followed by its count at `+0xa4e`, as the tests model it. No running-game
comparison has been made. Static evidence and host comparisons do not establish a matching
original build.
