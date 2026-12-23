# Roadmap to a complete native Pokémon X PC game

## Goal and current position

The eventual goal is to run the game's logic and content in a native PC
application, with working graphics, audio, controls, saves, progression,
and the agreed feature set. A successful source build is only one part of
that goal. Completion must be demonstrated by playable coverage and
comparisons with the original game.

As of 2026-10-23, the uploaded executable and 133 code modules have been
mapped and linked for static analysis. There are 44,279 candidate functions
and 230 previously exported pseudocode functions. Those counts describe
analysis output, not reconstructed-source completion.

One hundred and twenty-six connected host-source milestones now exist: the `CallWildBattle`
wrapper, its record-preparation path, task creation/request consumption,
the per-record encounter builder/population/configuration helpers, the
Pokémon constructor/parameter-normalization path, data population/storage,
base/extra/derived/refresh state orchestration, HP/stat calculation,
constructor move insertion/maximum PP, learnset selection/access/caching,
Pokémon name construction/storage, move-resource field dispatch/loading/caching,
message loading/decoding/token-aware length, personal-data selection/fields,
growth-resource selection/loading/caching, archive member/file-stream I/O,
GARC index parsing/resident-table construction, boot-time Pokémon resource
initialization, message-resource construction with move-resource boot, and the first CRO
milestone: the battle damage calculation with its attack and defense helpers, type effectiveness, the type matchup, the event system, handler registration, the attack, defense and move-power ability handlers and every final-damage, type-change, immunity, stat-stage, status-prevention and switch-in handler, and the action services, action processor and stat-stage, weather and ability-change routines they reach.
They include buffer initialization, decoding of a 12-byte record,
optional-context handling, task/list initialization, state flag updates,
creation-parameter preparation, weighted optional-value selection, random
parameter resolution, allocation/manager setup, 26 data-field setters,
checksum/XOR storage transforms, block selection, 13 state-field accessors,
move initialization, auxiliary clearing, HP/PP refresh, HP and five stat updates,
nature adjustment, growth-to-level resolution, and a final script-state write.
Wider setup, archive object construction/platform calls and
resource initialization still use stand-ins in the reconstruction fixtures.
The move-resource fixture connects the newly reconstructed service to maximum PP.
The message-resource fixture connects text loading to the reconstructed name builder.
The personal-data fixture connects species/form selection and field access to learnsets.
The growth fixture connects growth selection/caching to level resolution.
The archive fixture runs that path through reconstructed member reads and file streams.
The index fixture opens the growth archive from GARC bytes and builds its table.
The resource fixture boots every Pokémon data resource and runs the services from it.
The message-construction fixture builds text resources and boots move resources.
The native asset viewer now opens a window, handles pan/zoom input, and displays
selected original raw, ETC1, and ETC1A4 textures through bounded GARC/LZ/BCLIM
and CGFX loading. A separate native model viewer now previews a checked
unskinned model with orbit/zoom controls, wireframes, and an opt-in unlit
textured mode. A field inspector now follows an original-code-backed zone/matrix
selection and loads region terrain/collision data, with an explicitly restricted
inspection marker. The field's BCH environment model now has a native wireframe
an unlit stage-0 textured preview and a six-stage combiner preview with vertex
colors, and directional fragment lighting from the scene environment; the
vertex shader, point lights, projection and scene integration are still missing.
Game-runtime integration, full material/scene rendering,
player movement/collision, the interactive
battle loop, and playable save/load are still missing.
Since then the native model viewer has grown into a walkable field slice:
`--zone` loads a zone from game data, the animated player walks the house and
Vaniville Town in real time, walks on up Route 1 into Aquacorde Town, doors and
stairs change zones, region props are drawn, and NPCs answer with lines chosen
by their zone's own Pawn script. Tall grass on Route 2 starts wild battles on
the game's data, with stats from the reconstructed routines; wins give
experience and level-ups, and Poké Balls add the catch to the party. 328 of 360
zones load. The battle shows the Pokémon's own models with their idle,
attack, damage and faint motions. A platform layer stands in for the 3DS services (guest memory, filesystem,
HID with touch, clock, threads, audio) and a vertex shader interpreter. It runs the Pokémon models' own programs on their real vertices and uniforms, and agrees with the CPU skinning on all 6,704 comparable meshes. `--vertex-shader` lights the battle models with the programs' per-vertex output and runs the GPU's fragment lighting unit with the materials' LUTs and the battle's own lights (traced in DllBattle.cro).
The whole party battles (switching, replacing a fainted
Pokémon). The slice saves and loads (party records through the
reconstructed codec). Battle effects, items, menus, story state, saving and audio are not
implemented. See [the field slice](README.md#play-the-field-slice).
Per-milestone validation records document the actual tests. Game-logic tests
use synthetic memory; native asset tests also compare original-data decoding
with independent references and exercise rendered previews. No running-game
comparison is established.

The [first playable slice](docs/PLAYABLE_SLICE.md) defines an end-to-end
acceptance scenario and records the local asset audit. The original container
and extracted RomFS are already available locally; further uploads are not
needed to begin resource decoding. Their presence does not establish decoded
asset roles or complete asset integrity.

## Milestones and completion criteria

| Milestone | Work | Evidence required to call it complete |
| --- | --- | --- |
| 1. Fix the baseline and reference | Identify exact base-game revision, updates, language targets, and asset inventory. Run a reproducible reference on hardware or a suitable emulator; record inputs, saves, selected memory states, and outputs. | Stable input hashes, repeatable reference runs, a written feature matrix, and automated comparison fixtures. |
| 2. Map systems and build the host foundation | Identify module lifecycle, core structures, allocators, script VM, resource loaders, save layout, and service boundaries. Choose source reconstruction versus static translation per subsystem. Build a native executable with explicit 32-bit game-address handling, module initialization, logging, and asset access. | A repeatable host build can initialize a bounded subsystem and match selected reference computations without invented game dependencies. |
| 3. Implement PC platform support | Replace 3DS graphics/shaders, audio, input/touch, filesystem, timing, threading, and relevant system services. Preserve assumptions about alignment, endianness, pointer width, and execution order. | Original asset samples render correctly; audio plays correctly; controls work; service tests have documented reference behavior. |
| 4. Deliver one complete playable slice | Load one map, display the player, move and collide, run an interaction, start one wild battle, choose an action, finish it, and return to the map. Support a save/load round trip for this slice. | The full scenario runs in the native application with real game logic in the path and a repeatable comparison against the original. |
| 5. Complete the main adventure | Expand maps, story scripts, NPC behavior, transitions, battle rules and AI, party/box management, items, catching, evolution, menus, and saving. | A new game can reach the credits; representative battle and progression scenarios pass regression checks. |
| 6. Cover the full agreed content | Add postgame, optional locations and events, all relevant moves/abilities/items/forms, breeding, special battles, localization, and any included updates. Audit features beyond the main story. | Every item in the feature matrix has a test or a documented playthrough result; save compatibility is checked across milestones. |
| 7. Finish compatibility and distribution | Resolve platform bugs, rendering/audio differences, timing, performance, controller options, and packaging. Handle communication features as their own workstream. | Reproducible Windows builds, clean-machine installs, long playthroughs, save durability, performance targets, and no known progression blockers within the supported scope. |

These phases overlap: platform work and reverse engineering can proceed in
parallel once interfaces are understood. A small vertical slice should
arrive before attempting to reconstruct every function. It tests whether
the architecture, asset pipeline, and behavior-preservation strategy work.

## Immediate sequence for this workspace

1. Continue into the battle engine. The damage calculation `DllBattle 1086a1e0`
   now has a host implementation in [battle_damage](reconstructed/battle_damage/README.md),
   checked call by call against live battles; its attack and defense helpers now
   have host implementations in [battle_stats](reconstructed/battle_stats/README.md), and the
   type-chart lookup, combination and application in [battle_types](reconstructed/battle_types/README.md).
   The matchup routines (Roost, events, airborne Ground immunity) are in
   [battle_matchup](reconstructed/battle_matchup/README.md), and the event system in
   [battle_event](reconstructed/battle_event/README.md), and handler registration in
   [battle_handler](reconstructed/battle_handler/README.md). Thirteen ability handlers for attack and defense are in
   [battle_ability](reconstructed/battle_ability/README.md) and all nineteen move-power handlers in
   [battle_power](reconstructed/battle_power/README.md), and every final-damage handler (abilities, items and
   moves) in [battle_modifier](reconstructed/battle_modifier/README.md), and every type-change handler in
   [battle_typechange](reconstructed/battle_typechange/README.md), and every immunity handler in
   [battle_immunity](reconstructed/battle_immunity/README.md), and every stat-stage handler in
   [battle_stage](reconstructed/battle_stage/README.md), and every status-prevention handler in
   [battle_status](reconstructed/battle_status/README.md), and 23 of the 28 switch-in handlers in
   [battle_switchin](reconstructed/battle_switchin/README.md), with Trace, Download, Forewarn, Anticipation and
   Frisk in [battle_insight](reconstructed/battle_insight/README.md), and the action stack, commit, popup and message
   services in [battle_action](reconstructed/battle_action/README.md), with the processor that runs every record in
   [battle_process](reconstructed/battle_process/README.md) and three of its kind routines in
   [battle_kinds](reconstructed/battle_kinds/README.md) and [battle_effects](reconstructed/battle_effects/README.md),
   [battle_outcomes](reconstructed/battle_outcomes/README.md), [battle_changes](reconstructed/battle_changes/README.md),
   [battle_restores](reconstructed/battle_restores/README.md),
   [battle_cures](reconstructed/battle_cures/README.md) (all 27 kind routines), and the command writer in
   [battle_command](reconstructed/battle_command/README.md) with the message routines in
   [battle_message](reconstructed/battle_message/README.md), and battler services in
   [battle_services](reconstructed/battle_services/README.md); item, move and ability handler batches in
   [battle_items_1](reconstructed/battle_items_1/README.md), [battle_moves_1](reconstructed/battle_moves_1/README.md) and
   [battle_abilities_1](reconstructed/battle_abilities_1/README.md), and the status applier in
   [battle_conditions](reconstructed/battle_conditions/README.md); second move and ability batches in
   [battle_moves_2](reconstructed/battle_moves_2/README.md) and [battle_abilities_2](reconstructed/battle_abilities_2/README.md);
   third batches in [battle_items_2](reconstructed/battle_items_2/README.md), [battle_moves_3](reconstructed/battle_moves_3/README.md) and
   [battle_abilities_3](reconstructed/battle_abilities_3/README.md), then [battle_moves_4](reconstructed/battle_moves_4/README.md) and
   [battle_abilities_4](reconstructed/battle_abilities_4/README.md), then [battle_items_3](reconstructed/battle_items_3/README.md),
   [battle_moves_5](reconstructed/battle_moves_5/README.md) and [battle_abilities_5](reconstructed/battle_abilities_5/README.md), then
   [battle_items_4](reconstructed/battle_items_4/README.md), [battle_moves_6](reconstructed/battle_moves_6/README.md) and
   [battle_abilities_6](reconstructed/battle_abilities_6/README.md), then [battle_items_5](reconstructed/battle_items_5/README.md),
   [battle_moves_7](reconstructed/battle_moves_7/README.md) and [battle_abilities_7](reconstructed/battle_abilities_7/README.md), then
   [battle_items_6](reconstructed/battle_items_6/README.md), [battle_moves_8](reconstructed/battle_moves_8/README.md) and
   [battle_abilities_8](reconstructed/battle_abilities_8/README.md), then [battle_items_7](reconstructed/battle_items_7/README.md),
   [battle_moves_9](reconstructed/battle_moves_9/README.md) and [battle_abilities_9](reconstructed/battle_abilities_9/README.md), then
   [battle_items_8](reconstructed/battle_items_8/README.md), [battle_moves_10](reconstructed/battle_moves_10/README.md) and
   [battle_abilities_10](reconstructed/battle_abilities_10/README.md), then [battle_items_9](reconstructed/battle_items_9/README.md),
   [battle_moves_11](reconstructed/battle_moves_11/README.md) and [battle_abilities_11](reconstructed/battle_abilities_11/README.md), then
   [battle_items_10](reconstructed/battle_items_10/README.md), [battle_moves_12](reconstructed/battle_moves_12/README.md) and
   [battle_abilities_12](reconstructed/battle_abilities_12/README.md), then [battle_items_11](reconstructed/battle_items_11/README.md),
   [battle_moves_13](reconstructed/battle_moves_13/README.md) and [battle_abilities_13](reconstructed/battle_abilities_13/README.md), which
   completes the ability table, then [battle_items_12](reconstructed/battle_items_12/README.md),
   [battle_moves_14](reconstructed/battle_moves_14/README.md) and [battle_moves_b1](reconstructed/battle_moves_b1/README.md), and
   [battle_items_13](reconstructed/battle_items_13/README.md), which completes the item table, then
   [battle_moves_15](reconstructed/battle_moves_15/README.md), [battle_moves_b2](reconstructed/battle_moves_b2/README.md) and
   [battle_fields_1](reconstructed/battle_fields_1/README.md), which completes the side-effect table, then
   [battle_moves_b3](reconstructed/battle_moves_b3/README.md) and [battle_fields_2](reconstructed/battle_fields_2/README.md), which
   completes the position-effect table and so every non-move handler table, then
   [battle_moves_16](reconstructed/battle_moves_16/README.md), [battle_moves_b4](reconstructed/battle_moves_b4/README.md) and
   [battle_tables_1](reconstructed/battle_tables_1/README.md) (the non-move table functions and registrars), then
   [battle_moves_17](reconstructed/battle_moves_17/README.md), [battle_moves_b5](reconstructed/battle_moves_b5/README.md) and
   [battle_moves_18](reconstructed/battle_moves_18/README.md), and the move table's own table functions in
   [battle_tables_2](reconstructed/battle_tables_2/README.md), then [battle_moves_b6](reconstructed/battle_moves_b6/README.md),
   [battle_moves_19](reconstructed/battle_moves_19/README.md) and [battle_moves_b7](reconstructed/battle_moves_b7/README.md). Every handler
   of the six handler tables is now reconstructed: 963 in all (288 ability, 247 item, 386 move, 20 side-effect,
   17 position and 5 field; an earlier estimate said 926), with the tables' functions and registrars. The battle
   flow, calculation and client code outside those tables are the next targets; the first batch,
   [battle_core_1](reconstructed/battle_core_1/README.md), covers 28 helpers that committed milestones call.
   A REA procedure listing found 2,672 DllBattle functions (about 670 KB) outside every milestone before it,
   1,456 of them not yet connected to reconstructed code. The rest is split by address between parallel
   sessions (`battle_low_N` for `10802000`-`10840000`, `battle_mid_N` for `10880000`-`108a6000`, and
   `battle_core_N` for the remainder), each working outward from functions that committed code calls;
   [battle_mid_1](reconstructed/battle_mid_1/README.md) is the first of the middle band, followed by
   [battle_core_2](reconstructed/battle_core_2/README.md), [battle_low_1](reconstructed/battle_low_1/README.md) and
   [battle_mid_2](reconstructed/battle_mid_2/README.md), then [battle_core_3](reconstructed/battle_core_3/README.md),
   [battle_low_2](reconstructed/battle_low_2/README.md) and [battle_mid_3](reconstructed/battle_mid_3/README.md), then
   [battle_low_3](reconstructed/battle_low_3/README.md), [battle_low_4](reconstructed/battle_low_4/README.md),
   [battle_core_4](reconstructed/battle_core_4/README.md) and [battle_core_5](reconstructed/battle_core_5/README.md), then
   [battle_low_5](reconstructed/battle_low_5/README.md), [battle_core_6](reconstructed/battle_core_6/README.md) and
   [battle_mid_4](reconstructed/battle_mid_4/README.md), then [battle_low_6](reconstructed/battle_low_6/README.md) and
   [battle_core_7](reconstructed/battle_core_7/README.md), then [battle_low_7](reconstructed/battle_low_7/README.md),
   [battle_mid_5](reconstructed/battle_mid_5/README.md) and [battle_core_8](reconstructed/battle_core_8/README.md), then
   [battle_high_1](reconstructed/battle_high_1/README.md) and [battle_mid_6](reconstructed/battle_mid_6/README.md), then
   [battle_low_8](reconstructed/battle_low_8/README.md) and [battle_core_9](reconstructed/battle_core_9/README.md).
   A band milestone's binding record holds only facts later milestones cannot change; band progress
   figures are in its README as of the time of the batch. Reconstruct the archive object
   constructors and the boot code that fills the resource configuration table. Message construction `0x0011e264`, member opening
   `0x0012ad74`, destruction and move-resource boot `0x00112894` now have host
   implementations in [message_construction](reconstructed/message_construction/README.md).
   Resource initialization `0x00112368`, personal-table loading `0x0011e884`,
   learnset opening `0x0011e960`, the record/cache constructors and the
   non-resident member lookup now have host implementations in
   [pokemon_resources](reconstructed/pokemon_resources/README.md), booted from the
   original archives. Index building `0x00127efc`, the GARC parser (vtable
   `0x00597728`), partial reads `0x00127eb4` and the growth/move archive
   initializers `0x0011ecf8`/`0x0011ee68` now have host implementations in
   [archive_index](reconstructed/archive_index/README.md), checked by rebuilding
   all 271 original archive indexes. Archive member reads/seeks `0x00138214`/`0x001381c4`, member
   information `0x00127ccc` (resident path) and file-stream read/seek/position
   `0x00133634`/`0x001336bc`/`0x0013358c` now have host implementations in
   [archive_io](reconstructed/archive_io/README.md), checked against all 271
   original GARC archives. Platform calls and locking remain external. Growth selection `0x00167db0`, cache lookup/store
   `0x00175fec`/`0x00174cac`, loader `0x00174dd8` and copy `0x0017c5b0` now have
   host implementations in [pokemon_growth](reconstructed/pokemon_growth/README.md),
   connected to level resolution and checked against all eight original curves.
   Personal selection `0x00174c0c`, field dispatch
   `0x00175c78` and current-record wrappers `0x00167e2c`/`0x00167e18` now have
   host implementations in [pokemon_personal](reconstructed/pokemon_personal/README.md),
   connected to learnset form selection. Allocation/table initialization and
   archive I/O remain external. Message loading `0x0013a19c`, decoding `0x0013ff50` and
   token-aware length `0x0014e984` now have host implementations in
   [message_resources](reconstructed/message_resources/README.md), including
   resident, archive-cached and streamed paths connected to the name builder.
   Archive seek/read, allocation and release remain external. Move-resource service
   `0x00168bbc`, field dispatch `0x00176328`, loader `0x00174f30`, cache operations
   and payload copying now have host implementations in
   [pokemon_move_resource](reconstructed/pokemon_move_resource/README.md), reviewed
   through [live REA MCP](docs/REA_MCP.md). Archive access and resource lifecycle
   remain external. Name
   construction `0x0014f224`, copying `0x001679f4`, species/form indices
   `0x00167c38` and name writing `0x001685c0` now have host implementations in
   [pokemon_names](reconstructed/pokemon_names/README.md), with state integration.
   The native viewer stores validated UTF-16 names in saved party records.
   Learnset access,
   form selection, bounded loading and cache operations now have host
   implementations in [pokemon_learnset](reconstructed/pokemon_learnset/README.md),
   with underlying resource callbacks and initialization still external.
   Constructor move insertion `0x00150064` and
   maximum PP `0x00150220` now have reviewed host implementations in
   [pokemon_moves](reconstructed/pokemon_moves/README.md), with state
   initialization/refresh integration. Replace remaining personal-resource
   stand-ins with checked resource access as those dependencies are reviewed.
   HP/stat services `0x0013aa84`, `0x0014fb00`, `0x0014fbd4`, `0x0014fda4`,
   `0x0014fe78`, and `0x0014fa2c` now have host implementations, along with
   scalar formulas, nature adjustment, object-level/max-HP helpers, and level
   resolution `0x00168b3c`. State orchestration at
   `0x0013a8d8`, `0x0012b744`, `0x0012b808`, and `0x0013a7bc` now has host
   implementations, with 13 associated state-field accessors. Population `0x0014f6b8`, its 26
   setters, checksum `0x00174e0c`, manager codec `0x001685f0`/`0x00168660`,
   and four block selectors now have host implementations. The outer constructor `0x0039a5a8`,
   base initializer `0x0039daf4`, allocation path `0x0039a8a4`, parameter
   normalizer `0x0014f324`, and XOR primitive `0x00167fb4` now have host
   implementations through explicit service boundaries. Copy-before-cleanup
   behavior is traced. The eight-module fixture produces and checks the encrypted
   payload and auxiliary state using reconstructed HP/stat/level routines and
   synthetic resources. A complete game-valid object and behavior against a
   running reference remain unverified.
2. Reconstruct setup function `0x15c75434` and its required callees, keeping
   field names provisional until callers, consumers, or runtime behavior
   support them. Establish the table's actual record count and field meanings.
3. Replace the remaining stand-ins with checked implementations as their
   dependencies become understood. Add reference execution comparisons;
   the current tests alone do not prove equivalence to the running game.
4. Extend the [native viewer](native/README.md) beyond its verified raw,
   ETC1, and ETC1A4 standalone textures, including LZ11-compressed samples.
   Identify and decode the minimal map,
   model, texture, animation, UI, and audio paths for the playable slice.
   Embedded CGFX textures and a restricted static textured model preview now work.
   Zone/matrix/region selection and a bounded terrain/collision inspector now
   work; see [field evidence](docs/native-field.md). Palette extensions, complete
   material shaders, animation, faithful BCH field rendering and player scene bindings
   remain unsupported.
   The [CGFX inspector](docs/native-containers.md) now identifies bounded model
   and texture records; [geometry evidence](docs/native-geometry.md) records the
   supported mesh subset. The [material preview](docs/native-materials.md)
   binds checked UVs/textures and selected sampler/depth/blend states.
   The [BCH model inspector](docs/native-bch.md) now decodes the selected field's
   positions, UV0 and indices, with an independent numeric comparison and exact
   external texture-name matches through area 75. Native BCH wireframe rendering
   now works with a mandatory explicit triangle-list interpretation and exact
   per-component geometry checks. Area 75's nineteen textures decode in the native
   asset viewer, with every RGBA pixel checked independently. Original code now
   corroborates area selection and the AD section-11 BCH resource consumer.
   The native model viewer now textures the field: each material's TEV stage 0
   selects its sampled unit (unit 1 for the four projection-mapped materials),
   names resolve exactly in area 75's pack, and sampler/alpha/depth/blend state
   comes from the material's command registers. An independent parser matches
   all 12 bindings and 432 register observations; see
   [textured evidence](native/reproduction/bch-textured/README.txt).
   `--combiners` now runs all six TEV stages with decoded stored/fixed vertex
   colors, matching an independent oracle of the pinned emulator behavior on
   116,000 evaluations; see [combiner evidence](native/reproduction/bch-combiners/README.txt).
   For this field the projected term and fragment secondary cannot change the
   output under the stored constants.
   The field's lights come from the scene environment in `a/0/0/3` entry 137.
   The viewer applies each material's light set as directional diffuse and
   ambient lighting, using the light-vector sign and color products traced in
   the original code; an independent oracle matches it. See
   [lighting evidence](native/reproduction/bch-lighting/README.txt).
   `--walk` adds the same GR's terrain grid and collision in the model's frame,
   checked at all 52 walkable cells, with an inspection marker
   ([walk evidence](native/reproduction/bch-walk/README.txt)). The marker is now
   the skinned player-character model
   ([player evidence](native/reproduction/bch-player/README.txt)), animated from its
   GF1 motion pack with a walk cycle per step
   ([motion evidence](native/reproduction/bch-motion/README.txt)). `--zone` loads
   indoor zones from their own data with warps between them, NPCs and a real-time
   walking controller ([zone evidence](native/reproduction/bch-zone/README.txt)), and
   NPCs speak through the zone's Pawn script and the story text
   ([dialogue evidence](native/reproduction/bch-talk/README.txt)). The gap list to
   the first playable is in [the slice document](docs/PLAYABLE_SLICE.md#what-remains-before-the-first-playable).
   Next trace the environment's binding to the field and the day/night
   selection, then execute the vertex shader (normal quaternion, primary color),
   point lights, projected textures with a camera, fog, the original primitive
   state, culling and camera conventions, and integrate the field scene. Establish actual player entry and terrain collision consumers.
   Capture the corresponding reference scenario.
5. Connect explicit game-state/platform interfaces to the native application,
   then implement movement/collision, interaction, battle, return to the field,
   and save/load according to the
   [slice acceptance criteria](docs/PLAYABLE_SLICE.md#acceptance-criteria-for-the-first-playable).

These addresses identify the current analysis baseline. CRO addresses are
synthetic and must not be treated as observed runtime addresses.

## What “100%” needs to mean

Track at least three separate completion measures: playable content,
behavioral fidelity, and platform/feature compatibility. Finishing the
story does not establish every optional feature or edge case. A raw
function count cannot produce an honest overall completion percentage.

Multiplayer, trading, and online features need separate protocol and
compatibility work. Availability of original online services must be
verified; reproducing offline gameplay does not automatically restore
those services. A compatible replacement service, if included in scope,
is an additional project.

Original variable names, comments, and exact source organization may be
unrecoverable. They are not necessary for a functioning native port, but
functional equivalence must still be tested rather than assumed from
decompiler output. Static translation may reduce some source-recovery
work; it still requires accurate runtime and platform replacements.

## Effort and planning

This remains substantial work with uncertainty about dependency scope and
feature coverage. A defensible schedule requires the first playable slice and
measurements of actual dependency and compatibility work. The current evidence
does not support a delivery date or a reliable completion percentage.

Useful parallel workstreams are ARM/game reverse engineering, graphics and
platform integration, tools/assets, and reference-based testing. Progress
should be reported through completed playable scenarios and retired
unknown dependencies, alongside technical source milestones.
