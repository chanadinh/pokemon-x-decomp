# Battle mid-band script-command handlers, batch 5

This milestone reconstructs 20 `DllBattle.cro` functions in the static band
`10880000`–`108a6000`. Most are script-command handlers: functions of
`(reader, object, command)` that read their arguments from a reader through
the three argument readers `10800504` (one integer), `10801acc` (one float)
and `10801ab4` (one 12-byte vector) and then act on the battle object. The
others are the two callees of [battle_mid_4](../battle_mid_4/README.md)'s
condition cases that lie in the band (`108a08f0` and `108a5378`), the case 4c
beside that milestone's case 4e (`10882338`, also a target of the jump table of
the switch at `108a0fbc`), and a list walk. Each has a live REA/Ghidra listing
(session `outputs/rea-battle-14`; one is listed by the decoder, see Evidence).

The names are analyst interpretations; the functions are named by address.
Runtime addresses are static − `0x1015b000`. The handlers keep their
arguments in a buffer standing for their stack frame (`api->scratch`); the
readers fill it. `command+0xc` holds the index of one of the object's lists.

## Functions

| Address | Behavior |
| --- | --- |
| `10880820` | One integer; the handle of list entry `object+4*index+0x414`, when set: `10800864` with the handle's `+8` and the integer |
| `10880858` | One float; the same handle: when its `+0xc` is nonzero, the float's bits go to `+0x74` |
| `1088070c` | One float; when below 0.0 (ordered, so not for NaN) it becomes 50.0 (also in the buffer); stored to `object+0xf8` |
| `10883888`, `10885080` | Two vectors, copied a word at a time into every entry of the list at `object+4*index+0x448` (signed count at `+0x45c`; null entries skipped): `+0x11c`/`+0x128`, and `+0x104`/`+0x110` |
| `10884af0` | One integer; `10857848` on the object with the integer's truth value twice |
| `108853a0`, `10888130` | One integer; every entry of the list at `+0x34c` (count `+0x324`), or `+0x2fc` (count `+0x2d4`, read again on each pass, null entries skipped), is called through its method `+0xa8` with the truth value |
| `1088638c` | Two integers read and dropped |
| `10887a0c` | One integer, the index of the word at `object+4*index+0x6d0` (written back to the buffer); with that word 0 or 2 the byte `+0x34a` of the object at `+0x190` is set and a pair of the global's words (`+0xc8`, `+0xcc`) goes to its `+0x35c`; otherwise the byte `+0x34b` and the pair at `+0xe0` to `+0x364` |
| `10887ac8` | One integer; its low halfword as a float times the constant `0x3c8efa35` (the degree-to-radian factor), stored at `+0x1f0` of the object at `+0x2ac` |
| `10882108`, `10885748` | Two integers; the object `1086e340` finds (when found) is asked through its method `+0x98` and, when that answers, through `+0x100` (`+0x104`) with the truth value of the second integer; the method table is read again after the first call |
| `10882cb4` | A vector and an integer; with the integer 1 and the byte `object+0x25d` nonzero the vector's third component changes sign; `10800fb4` with the word at `object+0xc8` and the vector |
| `10889668` | Six pairs of integers; when the first array's word selected by the byte `object+0x73d` is nonzero, `1080107c` on the reader; the second array's word the same byte (read again) selects goes into the reader at `+0x18` |
| `108866cc` | An integer and a vector; `1085419c` on the object with the entry at `object+4*index+0x470`, command word 2 minus word 1, the integer and the vector's address (also stored at the frame's `+0`) |
| `10880250` | Marks the nodes of the list at the global's `+0x60` (next at `+4`) whose byte `+0x3b` is the object's byte `+0x19` and whose byte `+0x10` is 5: bit 30 of their word `+0x18` |
| `108a5378` | Whether a node of the chain `1084d3c0(1)`, `1084d370(node)`… has the halfword `+0x38` equal to the argument (the target the case 5c of battle_mid_4 falls into, with the value 3) |
| `108a08f0` | The battler (`108707d4` of the context's `+8` and `1085dc68(context, mode)`): with the mode 1 or 3, or when its value `0x11` (`10874420`, low byte) is 0x17, 0x2a or 0x47 or the byte the table gives for its byte `+0x19` is nonzero, that value; otherwise one of up to three candidate bytes (`10800b9c`, then `10800ba4` for each byte of a global word) picked with `10800484` over their count (called by battle_mid_4's case 3e) |
| `10882338` | Case 4c: with the flag from the first argument, whether some member of the team (the case-1b team walk: abort-checked slot and team, start `1086f7c8`) with a nonzero value `0xd` has a nonzero best `10854cdc` over its entries (14 bytes from `+0x11c`, count `+0x152`) while the slot at `+0x1c` has none; the slot and entry counts are checked by the abort helper `10800394`, which returns |

The words each handler reads and writes are the offsets above; the object
layouts beyond them are not reconstructed.

## Evidence

All 2,460 instruction bytes and the 28 literal bytes (seven words, four of
them ABS32 relocations whose original words match and whose values equal
symbol plus addend, three float constants) match live REA bytes and the
original `DllBattle.cro`. Nineteen functions have REA listings; for
`10882338` REA lists the abort-helper calls as FAULT lines, so it is listed by
the [move-power milestone's decoder](../battle_power/README.md#decoder) from
the live bytes. The decoder also reproduces 451 of the listed instructions
(23 are forms it refuses, such as floating-point and multiply).

## Validation

`make -C reconstructed/battle_mid_5 test` runs 4,840 cases against a recording
mock: every handler against the exact sequence of calls and stores (the
reader calls fill the buffer, other stores are logged), the list counts as
signed values, null entries, other list indices set to catch a wrong offset,
the float comparison over ordered values, NaN, infinities and both zeros, the
stale-table and shrinking-count rereads, the node lists and the three-byte
candidate list, and 1,600 pseudo-random team/slot configurations of the case
4c checked against an independent recount of the calls (plus the shrinking
entry counts that reach the abort helper). ASan/UBSan pass. 295 mutations are
each detected (four mutants that behave like the original, such as a loop bound
the loop's own recheck makes irrelevant, were replaced by detectable ones).

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms
that none of the 20 functions is covered elsewhere, that each starts in the
band, and records the number of callees outside the batch; it records no
coverage figure, which would change as later milestones are added
([record](reproduction/record-comparison.json)).

## Limits

The callees (the argument readers, import thunks, helpers and the methods
reached through loaded pointers) stay external, as do the object layouts beyond
the fields used. Floating-point values are passed to callees only as bits in
memory; the handlers that pass a float in a register to their callees
(`10885310`, `10889acc`, `10887ee4`, `10881cd8` and others) are not part of
this milestone. The value a handler leaves in `r0`, and the registers a callee
leaves besides `r0` (the second call of `108a08f0`, whose `r1` is whatever the
first call returned), are not modelled. The names are analyst interpretations.
No running-game comparison has been made. Static evidence and host
comparisons do not establish a matching original build.
