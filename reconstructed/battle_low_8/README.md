# Battle low-address command handlers, batch 8 (10802000-10840000)

This milestone reconstructs 26 small `DllBattle.cro` functions in the low band
`10802000`-`10840000`: 26 more handlers of the command table whose first parts
battle_low_5, battle_low_6 and battle_low_7 took. A handler takes the battle
context (`ctx`) and the command's argument words, and returns 1 when it is done;
the sixteen stepped ones also take a step counter and return 0 until their last
step, and three take the context alone. None of the 26 is called by committed
code (the frontier is not touched by this batch). All 26 have a live REA/Ghidra
listing (session `outputs/rea-battle-14`). The names are analyst
interpretations; the functions are named by address. Runtime addresses are
static − `0x1015b000`.

## Functions

"Entry" means one of the 14-byte entries of the battler's record that start at
`+0x116`. "Message" means the builder at `ctx+0x1f8` (`10874010` starts it with 1 and
a message number, `10873fd8` adds a word, `1087405c` sends it to `ctx+0xc8`).
"Marker test" means the word `ctx+0x30` holds the code pointer `108072e4` and
`ctx+0x34` is zero (a member-function pointer test). "Code" is the answer of
`10873164` on `ctx[0]`, the table at `ctx+8` and the first argument's low byte;
"kind" is that code's `10872954` answer.

| Address | Behavior |
| --- | --- |
| `10807878` | Entry `i` (trap from 4): its byte `+8` gains the third argument's low byte, capped at its byte `+9`; with byte `+0xc` set, byte `+2` takes the result |
| `10807930` | Stage byte `+0x103 + k` of the battler (`k` the second argument's low byte, 1 to 7; any other `k` is the abort) rises by the third argument's low byte to 12 at most; a signed stage of 12 or more stays |
| `10808b0c` | The same stage byte falls by the third argument's low byte to 0 at least; a signed stage of 0 or below stays |
| `10809b2c` | Halfword `+0x166` and byte `+0x168` cleared; halfword `+0x158` counts up below 9999; byte `+0x205` counts up and wraps from 3 to 0, and byte `+0x202` plus it is cleared; byte `+0x20c` becomes 0x1f (with halfword `+0x20a` cleared) unless it already is |
| `1080ffc4` | Of the 38 words from `+0x1c`, those holding the effect number the second argument names (not 0x1f) are cleared: low bits 3 or 4 give a six-bit number at bit 3 or 9, other nonzero low bits mean 0x1f; slot 2 also clears word `+0x40` and byte `+0xbd` |
| `108098e4` | `108c76b0` on `ctx[0]` and the first battler with a six-byte record (the second battler's word, the third argument's low halfword) unless the second argument is 0x1f or the third is zero, else with none |
| `10808994` | Swaps two slots of a side of the table at `ctx+8` (words `ctx+0x120`, `+0x124`, `+0x128`; traps for a side from 4 and a slot at or above the side's count byte), then prepares the Pokemon of the first slot: halfword `+0x15a` takes the fourth argument's low halfword (trap from 9999), `+0x158` cleared, bit 7 of `+0x1b` set, `10800414` clears 0x90 bytes from `+0x172`, halfword `+0x202` and bytes `+0x204` to `+0x206` cleared, `1082a8bc` called |
| `10807e78` | A script cursor: `ctx[0x1c]` holds a byte base and cursors from `+8` (byte `ctx+0x90` picks one); a byte with bits 4 to 6 equal to 2 moves it on by one. With `ctx+0xc8` set it first asks `10807138` (zero ends the command with 0) and then also sets bit 3 of byte `ctx+0x22` when the script byte's bit 7 is set |
| `1080bb98` | Copies the bytes `10874810` hands back for `ctx[0x54]` (all but the first) to the buffer `ctx[0x18]` through `1080042c` unless 0xc00 would be exceeded (then a failure byte is set); with `ctx[0xc4]` set also `10811714` on the bytes and their first byte to `ctx+0x97` |
| `1080eb3c` | Byte `ctx+0xcc` moves among 0, 1 and 2 by a roll (`108003dc` on `ctx+0x58` and 100) and words `+0xa8` and `+0xac` become `ctx+0xcc` and 1 |
| `10806f70` | Step 0: `1083b268` on `ctx+0xc8` and the code; step 1: once `10839bb0` says yes, `108721b4` on the battler the first argument names, done |
| `10807a4c` | Step 0: done at once on the marker test, else `10871ed8` with the code and 1; step 1: once `10871e3c` says yes, the byte of the 24-byte table `10b07a8e` the first argument names becomes 1 (trap from 0x18) |
| `10807f20` | Step 0: three numbers go through `10871b10` and `10872954`; the slots of a side (trap from 4 and at or above the count byte) are swapped and `10871a58` called with the side, the kinds and the slots; step 1: whether `10871a28` says yes |
| `10808054` | Step 0: `1082a720` on the two battlers the first two arguments name and `1083b110` on their kinds (255 for the code 10); step 1: whether `108399ec` says yes |
| `10808300` | The kind goes first; step 0 is done at once on the marker test or without flag 4 of byte `+0x81c` of `ctx[0]`, else `1083f2b4` with the kind; step 1: whether `108749bc` says yes |
| `10808708` | Step 0: unless flag 0x200 of word `+0xa8` of the object at `ctx[0]+0x10` is set, a value from `108717dc` goes into message 0x3d with byte `+0x815`; it goes on into step 1: once `10874c04` says yes, `10871718`, then `1087168c` (zero is done) or the step advances; step 2: whether `10871590` says yes |
| `10808810` | The code goes first; step 0 is done at once on the marker test or without the flag, else `1083c770` (second argument not zero, step +1) or `1083b9f0` (step +2); step 1 `1083c424`, step 2 `1083b17c` |
| `10808fec` | Four steps of messages 0x38, 0x39 (with a value from `10871440` when not zero), 0x3b with byte `+0x90`, then a wait on `10874c04`; later steps answer 1 |
| `1080c8a0` | The kind goes first; later steps answer `108724b8`; step 0 is done at once on the marker test or when `1086fe6c` says yes (without the flag), else `10872524` with the kind and the second argument's low halfword |
| `1080c9ac` | Step 0: the battler loses flag 0x40 of byte `+0x1b` and its word `+4` is cleared; `1083f078` with the code and the marker test; step 1: wait on `1083e628`; later steps answer 1 |
| `1080d3d0` | Four steps on `ctx+0xc8`: `10874dd4`; wait on `10874c7c`; message 0xbd; wait on `10874c04`; later steps answer 1 |
| `1080d594` | Step 0: the first argument 1, 2, 3, 4 picks 0x5c, 0x5d, 0x5f, 0x5e for `108723b8` (any other is the abort and done); step 1: once `10874c04` says yes `1083c2d4`; step 2: once `10842074` says yes the object `ctx[0x40]` loses its byte `+1` and word `+4`, done |
| `1080ed7c` | Step 0: the object `ctx[0x40]` takes byte and halfword from the arguments, `1083c2d4` below 5, done at once on the marker test; step 1: once `10842074` says yes `108723b8` with the halfword of the table `108d1ca0` (stride 4); step 2: wait on `10874c04` |
| `1080fdb0` | Done at once on the marker test; step 0: for a code other than 10, `1087198c` on the record `108707d4` gives, then `10872524` with the kind and 0x278 or 0x275 by the second argument; step 1: wait on `108724b8` |
| `1080ff24` | Step 0: second argument zero makes the step 2, else message 0x44 with byte `+0x19` of the record `108707d4` gives and the step 1; step 1: once `10874c04` says yes the step is 2 |
| `10810384` | Step 0: byte `+0xb0` of the object at `ctx[0]+0x10` set makes the step 2, else `10843a1c` with the kind and a halfword; step 1: the step advances once `10844d48` says no; step 2: message 0x45; step 3: whether `10874c04` says yes |

Calls to routines that are not reconstructed are services named by their
static address (the battle_low_2 interface). Where the original calls the
abort helper `10800394(0, 0, 0)` (REA's "FAULT"), the host calls an abort
callback and carries on, as the original does. `108098e4` hands a stack record
to `108c76b0` and `1080bb98` receives a pointer from `10874810` through a
stack word; the host passes them through two callbacks. `10807930` and
`10808b0c` jump through a table of eight words inside the function (the first
entry is the abort), which the host reads as a switch.

## Evidence

All 5,916 instruction bytes and 120 literal bytes match live REA bytes and the
original `DllBattle.cro`. Twenty-six literals are ABS32 relocations whose
original words and values are checked (the two jump tables of eight words, the
code pointer `108072e4` seven times, and the data `10b07a8e`, `108d2482` and
`108d1ca0` once each); four literals are plain numbers (9999 twice, 0x20a and
0x275). REA lists the abort call as one `FAULT` line; the evidence lists the
four instructions and [`reproduction/verify_rea.py`](reproduction/verify_rea.py)
checks them by bytes and decoder.

## Validation

`make -C reconstructed/battle_low_8 test` runs 13,337 cases: every function on 200
or 300 random memory images each (battler ids below and above `0x18`, empty
table slots, argument words with high bits set, step counters 0 to 5, 7 and
`0xffffffff`, service answers drawn from both outcomes with two independent
yes/no answers per trial), checking the service calls and aborts in order,
the return value and the whole memory byte for byte, plus exhaustive sweeps
of stage bytes against deltas and stat numbers for `10807930` and `10808b0c`,
of the three states against every roll for `1080eb3c`, and of the flag table
for `10807a4c`. ASan/UBSan pass; 506 mutations are each detected by a failing
test. Eleven mutants survived at first and led to wider tests (the side 4
boundary of `10807f20`, two independent yes/no answers per trial, battler numbers
0x80 to 0x97 for the flag table of `10807a4c`, sides from 0x80 for `10808994`,
battler words with every byte set for the record of `108098e4`, stage cursors above
0x7f, buffer fill levels that cross 0xff, step numbers 0x81 to 0x84 for
`1080d594`, wanted bytes with bit 7 set and the wanted number 0x1e for
`1080ffc4`); two equivalent mutants (for example `> -1` where the equal case stores
the same value) were replaced by ones that change behavior, and five that did not
compile (an unused variable) by ones that do.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms
that each function is a plain procedure of the band in REA's list and that no
other milestone lists it. At the time of this batch 190 of the band's 569
procedures were covered, this batch included (379 uncovered); later batches
change these figures, so the record does not hold them.

## Limits

The services, the data tables and the battler records remain external. No
running-game comparison has been made. Static evidence and host comparisons do
not establish a matching original build.
