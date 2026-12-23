# Battle low-address command handlers, batch 6 (10802000-10840000)

This milestone reconstructs 25 small `DllBattle.cro` functions in the low band
`10802000`-`10840000`: 23 more handlers of the command table whose first part
battle_low_5 took, and two helpers that table and the earlier batches lead to.
A handler takes the battle context (`ctx`) and the command's argument words,
and returns 1 when it is done; the ten stepped ones also take a step counter
and return 0 until their last step. Two of the 25 were on the frontier, called
by committed code: `1081cb44` (battle_moves_12) and `1083b030` (battle_low_5).
All 25 have a live REA/Ghidra listing (session `outputs/rea-battle-14`). The
names are analyst interpretations; the functions are named by address. Runtime
addresses are static − `0x1015b000`.

## Functions

| Address | Behavior |
| --- | --- |
| `10808434` | The battler's halfword `+0x10` loses the second argument's low halfword; when it does not stay positive it is cleared and `108003fc` is called on the battler's first word |
| `108084b8` | `1082ad20` on the battler with the low bytes of the second and third arguments |
| `108099d8` | Seven bytes `+0x104`..`+0x10a` of the battler set to 6 |
| `10809a4c` | `10871250` on the battler with the second argument's low byte and the third's low halfword |
| `10809abc` | The battler's halfword `+0x150` takes the second argument's low halfword, or 1 for zero |
| `1080b088` | The second argument's low byte goes to `+0x102` unless `+0x100` or `+0x101` already holds it |
| `1080b1b4` | For each of six argument words that is not zero, `108706e4` on the battler with the matching byte of the table `108d10f4` and the word's low byte |
| `1080c2ec` | Halfword `+0x14` takes the second argument, `+0x12` is cleared |
| `1080c49c`, `1080c51c`, `1080c598` | Set bit `v & 7` of byte `v >> 3` of a bit set at `+0x169`, `+0x16c` and `+0x166` of the battler (`v` the second argument's low byte) |
| `1080cabc` | Clears words `+0x20`..`+0x30`, bytes `+0xb5`..`+0xb9`, and the word `+0x40` and byte `+0xbd` of the battler |
| `1080cba8` | Code 0..10 picks a record of the table at `ctx+0x40`; one with the word `+0x274` set has its object at `+0xc` released (`1084d1c8`) and cleared, then `1086fd30`; codes from 11 trap twice |
| `1080703c`, `10809814` | Two steps: step 0 asks `10873164` for a value from the code and passes it to `10872188` on `ctx+0xc8`; step 1 answers whether `10872050` says yes (the two are the same code) |
| `108083c0`, `10808634`, `1080890c` | The same shape with `1083c518`/`1083bdd4`, `108718d0`/`10871850` and `10874a94`/`10874a74` |
| `1080979c` | Step 0 goes through `10873164`, `10872954` and `10843538`; step 1 answers 1 at once |
| `10808f84` | Done at once without an object at `ctx+0xc8`; else `10876308(2)`, then `108762f4` |
| `10806ae4`, `10806b78`, `108070b0` | Answer 1 at once while the word `ctx+0x30` holds the code pointer `108072e4` and `ctx+0x34` is zero (a member-function pointer test); else `10872438`, `108723b8` or `1083b3cc`, then `10874c04` |
| `1081cb44` | Looks up two battlers by index (two traps each) and passes them, a word and a float word to `1081edc4` (the float is only moved through VFP registers) |
| `1083b030` | Page setup: tracks state ids `194a` and `fb3`; asks the object's virtual method `+0xbc`; if it says no it resets six fields, calls `1086fd18` and `10859464` with a table word, otherwise sets the word `+0x6b8` to 200 (step 0) or runs `108574e8` and `1083c68c` and sets 100 |

Calls to routines that are not reconstructed are services named by their
static address (the battle_low_2 interface). Where the original calls the
abort helper `10800394(0, 0, 0)` (REA's "FAULT"), the host calls an abort
callback and carries on, as the original does.

## Evidence

All 3,240 instruction bytes and 36 literal bytes match live REA bytes and the
original `DllBattle.cro`. Seven literals are ABS32 relocations whose original
words and values are checked (the code pointer `108072e4` three times, the byte
table `108d10f4`, the state object `108fcb18` and the word tables `108d8be0`
and `108d8bf8`); the other two are the state ids `194a` and `fb3`. REA lists
the abort call as one `FAULT` line; the evidence lists the four instructions
and [`reproduction/verify_rea.py`](reproduction/verify_rea.py) checks them by
bytes and decoder. `1081cb44` uses VFP instructions the decoder refuses; its
listing is REA's text, checked against the live bytes.

## Validation

`make -C reconstructed/battle_low_6 test` runs 2,500 cases: every function on
100 random memory images each (battler ids below and above `0x18`, empty
table slots, argument words with high bits set, step counters 0, 1, 2, 7 and
`0xffffffff`, service answers drawn from both outcomes), checking the service
calls, aborts, return value and the whole memory byte for byte. ASan/UBSan
pass; 112 mutations are each detected by a failing test. Three mutants
survived at first and led to wider tests (code values `0x80`-`0xff`, the
boundary codes 9-12 and the boundary battler index `0x18`); one equivalent mutant
(moving the slot-2 clears inside the loop of `1080cabc`) was replaced by one that
never runs them. The first store of 0 to `+0x6b8` in `1083b030`'s first branch is
overwritten by the second, so it is not mutated.

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms
that each function is a plain procedure of the band in REA's list, that no
other milestone lists it, and that the two frontier functions are each a
recorded callee of another milestone. At the time of this batch 139 of the
band's 569 procedures were covered (430 uncovered); later batches change these
figures, so the record does not hold them.

## Limits

The services, the data tables and the page object remain external. No
running-game comparison has been made. Static evidence and host comparisons do
not establish a matching original build.
