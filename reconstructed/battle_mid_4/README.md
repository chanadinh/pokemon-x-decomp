# Battle mid-band condition cases, batch 4

This milestone reconstructs 15 `DllBattle.cro` functions in the static band
`10880000`–`108a6000`: condition cases, the targets of the jump table of the
switch at `108a0fbc` (named `caseD_NN` in REA). Each takes a context and an
array of argument words, evaluates one condition of a battle script and
returns its value. Each has a live REA/Ghidra listing (session
`outputs/rea-battle-11`; three are listed by the decoder, see Evidence).

The names are analyst interpretations; the functions are named by address.
Runtime addresses are static − `0x1015b000`. The context holds the battle
object at `+0x8`, the slots at `+0x1c` and `+0x20`, a table pointer at `+0`,
the current id's data at `+0x4` and a halfword at `+0xc6`.

## Functions

| Address | Case | Behavior |
| --- | --- | --- |
| `10880050` | `1b` | Counts the members of one team of a slot's side that lack property 2 (`108007cc`) and have a nonzero value `0xd`; the slot (below 10) and the team (below 4) are checked by the abort helper `10800394`, which returns |
| `10880124` | `16` | The halfword at `+0xc6` has property 3 (`10800494`) |
| `10880140` | `2e` | The battler's item (`+0x12`): 0 when none, else the tail call `108003ac` with the global's handle (`+0x5c`), the item and 2 |
| `10880188` | `50` | The battler's value minus the slot `+0x1c`'s value, for the key in the second argument's low byte |
| `108801d4` | `1e` | The first argument's low byte against a count (`10863d44`): 5 means at most 5, 9 at least 9, anything else equality |
| `108814f8` | `3e` | `108a08f0` of the context and the first argument equals the second argument's low byte |
| `10881544` | `38` | The battler's byte `+0x170` |
| `10881568` | `34` | The battler's halfword `+0x14` |
| `108815f0`, `1088256c`, `108825b4` | `5e`, `5f`, `5d` | The battler's value 8 against its value 0xa: signed greater, different, signed smaller |
| `10882324` | `2b` | `108799d8` of the context and both arguments, inverted |
| `108825fc` | `12` | Whether any entry (14 bytes from `+0x11c`, as many as the byte `+0x152`) of the slot at `+0x1c` has property 3 |
| `10888380` | `4e` | The largest `10854cdc` over those entries is nonzero and smaller than the one of the battler's own entry |
| `108a535c` | `5c` | Resolves the first argument and falls through into `108a5378` with 3 and the result, modelled as a tail call |

The battler is the first argument resolved (`1085dc68`) and looked up in the
battle object (`108707d4`).

## Evidence

All 1,296 instruction bytes and the 4 literal bytes (one ABS32 relocation,
whose original word matches and whose value equals symbol plus addend) match
live REA bytes and the original `DllBattle.cro`. Twelve functions have REA
listings; for `10880050`, `108825fc` and `10888380` REA lists the abort-helper
calls as one fault line, so they are listed by the
[move-power milestone's decoder](../battle_power/README.md#decoder) from the
live bytes. The fall-through target `108a5378` is not part of this milestone.

Three of these cases (`10880124`, `10882324`, `10881544`) were left out of
[battle_mid_3](../battle_mid_3/README.md) because their dispatcher is not
reconstructed; it still is not, and the cases are reconstructed here as
functions of their own.

## Validation

`make -C reconstructed/battle_mid_4 test` runs 1,275 cases against a recording
mock: every case against the exact call sequence and return value, the
comparison operators over signed values, the count thresholds, the argument
masks, the entry loops (including an entry count that shrinks between passes
so the abort helper is reached) and the team and slot bounds. ASan/UBSan pass.
166 mutations are each detected (a mutant that hangs counts as detected).

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms
that none of the 15 functions is covered elsewhere, that each starts in the
band, and records the number of callees outside the batch; it records no
coverage figure, which would change as later milestones are added
([record](reproduction/record-comparison.json)).

## Limits

The callees (the helpers, the import thunks and `108a5378`) and the
jump-table dispatcher stay external. The case names are analyst
interpretations. No running-game comparison has been made. Static evidence
and host comparisons do not establish a matching original build.
