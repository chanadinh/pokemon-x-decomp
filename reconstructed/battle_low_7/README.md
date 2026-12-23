# Battle low-address command handlers, batch 7 (10802000-10840000)

This milestone reconstructs 25 small `DllBattle.cro` functions in the low band
`10802000`-`10840000`: 24 more handlers of the command table whose first parts
battle_low_5 and battle_low_6 took, and one helper that table leads to. A
handler takes the battle context (`ctx`) and the command's argument words, and
returns 1 when it is done; the seven stepped ones also take a step counter and
return 0 until their last step. One of the 25 was on the frontier, called by
committed code: `1082ad20` (battle_low_6's `108084b8`). All 25 have a live
REA/Ghidra listing (session `outputs/rea-battle-14`). The names are analyst
interpretations; the functions are named by address. Runtime addresses are
static − `0x1015b000`.

## Functions

"Entry" means one of the 14-byte entries of the battler's record that start at
`+0x116`.

| Address | Behavior |
| --- | --- |
| `10808584` | With the second argument's low halfword `i` below 6, the battler's words `+0x20`..`+0x30` and bytes `+0xb5`..`+0xb9` (and slot 2's word `+0x40` and byte `+0xbd`) are cleared; then word `+0x1c+4i` takes the third argument and byte `+0xb4+i` is cleared |
| `10808c24` | `108714fc` on the battler for the numbers 1 to 7 with the low bytes of the seven argument words after the first; the ninth word's low byte goes to `+0x155` when it is at most 3 |
| `10808d18` | Entry named by the second argument's low byte: a zero high nibble of its byte `+0xb` becomes 1 and the battler's byte `+0x156` counts up; the low nibble becomes 1; with its byte `+0xc` set, byte `+5` takes byte `+0xb` |
| `1080afdc` | `1082aea4` on the battler the second argument names and the one the first names (two traps each) |
| `1080b0fc` | Entry `i` (trap from 4): its byte `+2` gains the third argument's low byte, capped at its byte `+3`; with byte `+0xc` set, byte `+8` takes the result |
| `1080c244` | Byte `+0x155` moves by the second argument (signed word): up to a cap of 3 (only when below 3), or down to 0 (only when above 0) |
| `1080c354` | Byte `+0x118` of the entry at `battler + 14i` falls by the third argument's low byte (not below 0) unless byte `+0x122` is set, then `1080047c` on the battler's first word with the index and the new value |
| `1080c3ec` | Of the seven signed bytes `+0x104`..`+0x10a`, those below 6 are set to 6 |
| `1080d8f4` | Builds a seven-byte record (fifth and sixth argument halfwords, then the fourth, second and third low bytes) and passes its address and the battler to `1086fbcc` |
| `1080d984` | Halfword `+0x14e` takes the second argument's low byte |
| `1080d9ec`, `1080da6c` | Clear bit `v & 7` of byte `v >> 3` of the bit sets at `+0x169` and `+0x166` (`v` the second argument's low byte; battle_low_6 sets them) |
| `1080daec` | Byte `+0x15e`, byte `+0x157` and halfwords `+0x162` and `+0x160` take argument words; the halfword counter `+0x15c` counts up while the new `+0x160` repeats and the third word is set, else becomes 0 or 1 |
| `1080e824` | Bytes `+0x100`, `+0x101` and `+0x102` take the five-bit fields at bits 0, 5 and 10 of the second argument |
| `1080e8b0` | Traps when halfword `+0x208` is set; it takes the second argument's low halfword and `1086fd8c(battler, 8)` is called |
| `1080e9a0` | Byte `+0x16d+i` takes the third argument's low byte (`i` the second's low byte; trap from 5) |
| `1080f804` | `1082b064` on the battler, the entry, the fifth argument's low halfword and the third's low byte, with the fourth argument's truth on the stack |
| `1080d694` | Step counter not 0: answers whether `10839818` says yes. Step 0: done at once while the word `ctx+0x30` holds the code pointer `108072e4` and `ctx+0x34` is zero (a member-function pointer test); else `108395d8` with the first argument's low halfword, then step 1 |
| `1080d7ac` | Step 0: the code from `10873164` goes through `10872954` unless it is 10 (then 255) and, with whether the second argument is zero, to `1083e3dc` on `ctx+0xc8`; step 1 answers 1 at once |
| `1080bda8` | The same marker test (done at once); else step 0 passes the code from `10873164` and 1, 1 to `10874a94`, step 1 answers `10874a74` |
| `1080d840` | Three steps on `ctx+0xc8`: `10872188` with the code; `108723b8` with 100 and the argument pointer once `10872050` says yes; the answer of `10874c04` |
| `10810c3c` | Three steps on `ctx`: `1086eef4` with 0x11; `1086ed04` once `1086ed7c` says yes; done |
| `10811984`, `10811a3c` | `1086eef4` with 0xb or 0xe, `ctx+0xa6` and 4; `1086ed04` once `1086ed7c` says yes; then words `+0x138` and `+0x13c` of the relocated object `108d10d8` go to `ctx` and `ctx+4` and `ctx+8` is cleared; always answer 0 |
| `1082ad20` | The record's byte count at `+0x152` bounds the index (trap otherwise); the entry's byte `+0x11e` falls by `amount` (not below 0); with byte `+0x122` set, byte `+0x118` takes it and `1080047c` is called on the record's first word with the index and value |

Calls to routines that are not reconstructed are services named by their
static address (the battle_low_2 interface). Where the original calls the
abort helper `10800394(0, 0, 0)` (REA's "FAULT"), the host calls an abort
callback and carries on, as the original does. `1080d8f4` hands a stack
record to its service; the host passes the seven bytes through a callback.

## Evidence

All 3,856 instruction bytes and 16 literal bytes match live REA bytes and the
original `DllBattle.cro`. Four literals are ABS32 relocations whose original
words and values are checked (the code pointer `108072e4` twice and the data
object `108d10d8` twice). REA lists the abort call as one `FAULT` line; the
evidence lists the four instructions and
[`reproduction/verify_rea.py`](reproduction/verify_rea.py) checks them by bytes
and decoder.

## Validation

`make -C reconstructed/battle_low_7 test` runs 2,661 cases: every function on
100 random memory images each (battler ids below and above `0x18`, empty
table slots, argument words with high bits set, step counters 0, 1, 2, 3, 7
and `0xffffffff`, service answers drawn from both outcomes), checking the
service calls, aborts, return value and the whole memory byte for byte, and
161 combinations of signed word and byte for `1080c244`. ASan/UBSan pass; 161
mutations are each detected by a failing test. Five mutants survived at first
and led to wider tests (every high nibble of the byte `+0xb` of `10808d18`, a
half that is zero in its low byte for `1080e8b0`, the marker with a non-zero
`ctx+0x34`, and the signed-word boundaries of `1080c244`); seven equivalent
mutants (for example `>=` where the equal case stores the same value) were
replaced by ones that change behavior, and five that did not compile (an unused
argument) by ones that do.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms
that each function is a plain procedure of the band in REA's list, that no
other milestone lists it, and that the frontier function is a recorded callee
of another milestone. At the time of this batch 164 of the band's 569
procedures were covered (405 uncovered); later batches change these figures,
so the record does not hold them.

## Limits

The services, the data object and the battler records remain external. No
running-game comparison has been made. Static evidence and host comparisons do
not establish a matching original build.
