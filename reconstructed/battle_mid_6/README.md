# Battle mid-band script-command handlers, batch 6

This milestone reconstructs 21 `DllBattle.cro` functions in the static band
`10880000`–`108a6000`. All are script-command handlers of the family
[battle_mid_5](../battle_mid_5/README.md) began: functions of
`(reader, object, command)` that read their arguments from a reader through the
argument readers `10800504` (one integer), `10801acc` (one float), `10801ab4`
(one 12-byte vector) and, in two of them, `10801af4` (a block of 16 bytes), and
then act on the battle object, on the entries of one of its lists, or on an
object that `1086e340` finds. Each has a live REA/Ghidra listing (session
`outputs/rea-battle-14`).

The names are analyst interpretations; the functions are named by address.
Runtime addresses are static − `0x1015b000`. The handlers keep their arguments
in a buffer standing for their stack frame (`api->scratch`, the frame's
offsets); the readers fill it. `command+0xc` holds the index of one of the
object's lists, and in several handlers `command+8` minus `command+4` (the
"span") is passed on. No handler here passes a float in a VFP register, which
battle_mid_5 could not model; the floats of `108837c0` only move as bits.

## Functions

| Address | Behavior |
| --- | --- |
| `10881278`, `1088777c`, `1088434c` | Two integers. With the first 1 every object `1086e340(object, 1, i)` finds for the count `108567f8(object)` (signed; none when not above 0) is visited, otherwise the one for index 0. A found object that answers its method `+0x98` is given the truth value of the second integer: through the method `+0xfc` (with a 0 as well), through `+0x108`, or, in `1088434c` and only when the byte `object+0xed` is set, by `10800a6c(word object+0x1ec, word found+0xa4, truth value, -1)`. The method table is read again after the first call |
| `108863bc` | Three integers; the object `1086e340(object, first, 0)` finds, when it answers `+0x98`: method `+0xd0` with the low byte of the second integer, method `+0xcc` with 0, and, for the third integer 1, the word `+0x74` becomes `0x13` |
| `10882d18`, `10887194`, `10885f14` | Two integers; the handle `10854a98(word object+0x1a0, 0x22, first, 0)` (the abort helper `108003a4(0, 0, 0)`, which returns, when it is 0) and, for each of the count (signed, read once) entries of the list at `+0x34c` (count `+0x324`): `1085f5fc(entry, handle, 2, 0, truth value)`, with `3, 1` in `10887194`; `10885f14` calls `1085f5fc(entry, handle, 2, 2, truth value)` only for an entry whose word `+0xb0` is nonzero. The truth value is also stored at the frame's `+0` |
| `10884f20`, `10884fd0` | Two integers; for every non-null entry of the list at `+0x448` (count `+0x45c`): the handle `10854a98(…, 0x22, first, 0)`; when set it becomes the entry's word `+0x70` and the truth value of the second integer its byte `+0x6c`, otherwise `108003a4(0, 0, 0)`. The two functions are byte for byte the same code |
| `10885e74`, `10888894` | An integer and a vector; for each of the count entries of the list at `+0x34c` (count `+0x324`), or `+0x2fc` (count `+0x2d4`, read again on each pass, a pass beyond it has the entry 0, and nothing is given for an index of 10 or more), the vector's three words are copied to the frame's `+0x14` and, for a non-null entry, `1085419c(object, entry, span, integer, frame+0x14)` is called, the vector's address also stored at the frame's `+0` |
| `10883ba8`, `108873c8` | A vector and an integer; for each entry of the list at `+0x34c` (count `+0x324`), or `+0x2fc` (count `+0x2d4` read again, index below 10, null entries skipped): with the integer and the byte `object+0x25d` both nonzero the entry's method `+0x88` is called with 1 (in `10883ba8` even for a null entry), then, for a non-null entry and the span 0, its method `+0xc` with the vector's address, otherwise `10857b60(word object+0x194, entry, answer of its method +8, vector's address, span)` with the span also stored at the frame's `+0` |
| `108837c0` | A float, three integers and a float; into every non-null entry of the list at `+0x448` (count `+0x45c`): the first float's bits at `+0x1d8`, the byte `+0x1dc` the truth value of the first integer, the words `+0x1e0`, `+0x1e4` the next two integers and `+0x1e8` the second float's bits |
| `1088133c` | Two integers and a vector; with the first integer 0 the first entry of the list at `+0x2fc` of the list the second integer selects (count `+0x2d4`, nothing when not above 0), with 1 the first of the list at `+0x34c`, with any other value nothing; the entry `object+4*index+0x470` is given the vector through its method `+0x18`, then the first entry at `+0x7c`, 0 at `+0x80`, the span at `+0x84` and the byte 1 at `+0x88`; a null first entry does nothing |
| `10882068` | Two integers and a vector; the entry `object+4*index+0x470` is given the vector through its method `+0x18`; its byte `+0x78` becomes the low byte of `10855c34(object, first, 0)`, the words `+0x80`, `+0x84` the second integer and the span, and the byte `+0x88` 1 |
| `10880748` | An integer read and dropped; the span, 0x28 when it is 0. For each of the six slots (word `object+4*i+0x798` of the table at `object+0x190`, read again each time, null skipped) with the owner `o` = its word `+0xc`: `10874420(o, 0xd)` and `10874420(o, 0xe)` (dropped); a slot whose word `+4` (an object) answers nonzero through its method `+0xbc`, or whose word `+0x40` already is the value, is left alone; otherwise, unless `1085f844(o)` answers nonzero while the word `+0x3c` is 0, its byte `+0x35` is cleared; then the byte `+0x50` is 1, the word `+0x40` the value, `+0x48` the span and `+0x4c` 5 |
| `1089e240` | An integer; the entry E at `object+4*10855c34(object, integer, 0)+0x100`, when set and answering its method `+0x98`: the object q is the method `+0x20` of E's word `+0x68` given that word and the low byte of the word `+0x6c`; when E's halfword `+0x138` is `0x2a9` and its halfword `+0x13a` differs from the byte `q+0x153`, that byte becomes the halfword and `108011b4(word E+0x12c, byte)` is called |
| `10886758` | Three integers; the first is written back as the word `w` at `object+4*first+0x6d0`; with the second integer 8 and `w` 0 the answer of the object's method `+0xf4` (1 or 2) makes the second integer 9 or 10 (also stored at the frame's `+0xc`); the object at `object+4*w+0x118`, when it answers `+0x98`: `10801744(word +0xb8, second)` and `1080174c(word +0xb8, truth value of the third)` |
| `10885104`, `10885208` | Three integers and a block of 16 bytes (the five frame words from `+4` cleared first); the handle at `object+4*index+0x414` (nothing when null) gives, through the chain `108004c4(method +0x80 of its table, handle+4)`, `108004cc(that, the block)`, `108004d4(handle+8, that)`, an object `t`; the word `+0x10` (`+0x14` in `10885208`) of `108004e4(t)` keeps its top byte and takes the low bytes of the three integers in its other three bytes, stored through a second `108004e4(t)` |

The words each handler reads and writes are the offsets above; the object
layouts beyond them are not reconstructed.

## Evidence

All 4,176 instruction bytes match live REA bytes and the original
`DllBattle.cro`. None of the 21 functions has a literal pool or an ABS32
relocation, so the literal, table and relocation files are empty. All 21 have
REA listings. The [move-power milestone's decoder](../battle_power/README.md#decoder)
also reproduces 1,016 of the listed instructions (28 are forms it refuses: `blx`
through a register and pre-indexed loads and stores with write-back).

## Validation

`make -C reconstructed/battle_mid_6 test` runs 28,126 cases against a recording
mock: every handler against the exact sequence of calls and stores (the reader
calls fill the buffer, other stores are logged, the vectors copied into the
frame included), the list counts as signed values, null entries, other list
indices set to catch a wrong offset, found objects and entries with distinct
method tables so that every method offset shows in the log, the stale-table
rereads (the table swapped after the `+0x98` call) and the shrinking-count
rereads, the index limit of 10, the byte tests against zero, 1 and `0x80`, the
halfword compare against values whose low byte alone would match, and 2,400
configurations of the six slots of `10880748` (all sixteen states of each slot
alone, the rest pseudo-random, plus a seventh slot that must stay untouched).
ASan/UBSan pass. 468 mutations are each detected (seven mutants that behave like the original, such as
a loop bound or a count mask that the loop's own recheck makes irrelevant and
bit masks a later step overwrites, and ten that did not compile were replaced
by detectable ones).

[`reproduction/check_bindings.py`](reproduction/check_bindings.py) confirms
that none of the 21 functions is covered elsewhere, that each starts in the
band, and records the number of callees outside the batch; it records no
coverage figure, which would change as later milestones are added
([record](reproduction/record-comparison.json)).

## Limits

The callees (the argument readers, import thunks, helpers and the methods
reached through loaded pointers) stay external, as do the object layouts beyond
the fields used. The stacked word a handler writes to the frame's `+0` before a
call is stored there; a call with more than two stacked words (`108882dc`, which
passes three) is not part of this milestone, nor are the handlers that pass a
float in a register to their callees (`10885310`, `10889acc`, `10887ee4`,
`10881cd8` and others). The value a handler leaves in `r0`, and the registers a
callee leaves besides `r0`, are not modelled; `10883ba8` calls the method `+0x88`
of a null entry through the words at address 0, as the original does. The names
are analyst interpretations. No running-game comparison has been made. Static
evidence and host comparisons do not establish a matching original build.
