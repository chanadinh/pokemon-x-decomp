# Battle low-address command handlers, batch 5 (10802000-10840000)

This milestone reconstructs 22 small `DllBattle.cro` functions of a command
table in `10807814`-`10839ba4`, in the low band `10802000`-`10840000`. The
earlier low batches took the page state machine; this one takes a second
coherent family found by the same survey of the band's short uncovered
functions: handlers that take the battle context (`ctx`) and, for most, a
pointer to the command's argument words, and return 1 when done (two stepped
ones return 0 until their last step). All 22 have a live REA/Ghidra listing
(session `outputs/rea-battle-11`). The names are analyst interpretations; the
functions are named by address. Runtime addresses are static − `0x1015b000`.

## Functions

| Address | Behavior |
| --- | --- |
| `10807814` | The battler the first argument names (an entry of the table at `ctx+8`, with the original's two traps): halfword `+0x10` cleared and `108003fc` on its first word |
| `10808524` | The battler's halfword `+0x12` takes the second argument |
| `10808ab4` | `1082a974` on the battler |
| `1080cb44` | `1086fd8c` on the battler with the second argument's low halfword |
| `1080e940` | The battler's halfword `+0x208` cleared |
| `1080fec8` | The battler's halfword `+0x14` cleared |
| `10809888` | `108712c0` on `ctx+0x40` with a code (trap for codes `0xa` and above) and the second argument |
| `1080b244` | `10870554` on `ctx[0]` with the 28-byte entry `code` of the table at `ctx+8` (trap from code 4) |
| `108086b0`, `1080c020` | Two steps over a step counter: step 0 runs a service on `ctx+0xc8` (`10876308` with 2, `1083e800`) and advances, step 1 answers whether another service (`108762f4`, `1083c984`) says yes |
| `1080c960` | Step 0: `1083b030` on `ctx+0xc8` with the argument's low byte; later steps answer whether `1083ef8c` says yes |
| `1080c074` | Sets two flag bytes and the word `+0x7e0` of the context's first object and calls `1080046c(10)` |
| `1080c618`, `1080cc30` | Set or clear byte `b` of row `a` of the 5 × 10 flag table at `10b07aa6` (trap when out of range) |
| `1080ea24`, `1080f3fc`, `1080f420` | `108298ec`, `1086f878` and `10829658` on `ctx+0x40` with the argument bytes |
| `10816aa0`, `10816bf0` | `1086dcc0` and two `1086de9c` calls on the context's sub-blocks (`+0x88`, `+0x428`) |
| `10816ce0` | Allocates `0x18ac` bytes (literal `10816d2c`), constructs the object (`1086d6f8`) and stores it at `+0x820` with the flag byte `+0x817` |
| `1081701c` | `1086d8fc` on the object at `+0x820`, then two words of the data object `108d10d8` (`+0xb8`) are copied to `+0x50` |
| `10839ba4` | Clears the word at `+0x6b8` |

Calls to routines that are not reconstructed are services named by their
static address (the battle_low_2 interface). Where the original calls the
abort helper `10800394(0, 0, 0)` (REA's "FAULT"), the host calls an abort
callback and carries on, as the original does.

## Evidence

All 1,472 instruction bytes and 16 literal bytes match live REA bytes and the
original `DllBattle.cro`. Three literals are ABS32 relocations whose original
words and values are checked (the flag table `10b07aa6` twice and the data
object `108d10d8`); the fourth is the allocation size. REA lists the abort
call as one `FAULT` line; the evidence lists the four instructions and
[`reproduction/verify_rea.py`](reproduction/verify_rea.py) checks them by
bytes and decoder.

## Validation

`make -C reconstructed/battle_low_5 test` runs 1,900 cases: every function on
100 random memory images each (battler ids below and above `0x18`, empty
table slots, argument words with high bits set, service answers drawn from
both outcomes), checking the service calls, aborts, return value and the
whole memory byte for byte. ASan/UBSan pass; 50 mutations are each detected by
a failing test (one survivor, the `0x18` boundary, led to a wider test).

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms
that each function is a plain procedure of the band in REA's list and that no
other milestone lists it. At the time of this batch 114 of the band's 569
procedures were covered (455 uncovered); later batches change these figures,
so the record does not hold them.

## Limits

The services and the data objects remain external. No running-game comparison
has been made. Static evidence and host comparisons do not establish a
matching original build.
