<div align="center">

# Pokémon X decompilation

**From original 3DS data to native C, one verified subsystem at a time.**

[![Host tests](https://github.com/chanadinh/pokemon-x-decomp/actions/workflows/tests.yml/badge.svg)](https://github.com/chanadinh/pokemon-x-decomp/actions/workflows/tests.yml)
[![Language: C11](https://img.shields.io/badge/language-C11-60a5fa)](reconstructed/README.md)
[![Stage: walkable field slice](https://img.shields.io/badge/stage-walkable_field_slice-38bdf8)](ROADMAP.md)

[Where it stands](#where-the-project-stands) · [Play the slice](#play-the-field-slice) · [Get started](#get-started) · [Progress](#progress-toward-the-full-game) · [Reconstructed code](#reconstructed-code) · [What's next](#the-road-to-a-playable-slice)

<a href="docs/native-bch.md#vaniville-town"><img src="docs/images/native-bch-town.png" alt="The player standing on the cobbled square of Vaniville Town, between two street lamps" width="960"></a>

*Vaniville Town, loaded entirely from the game's own data and drawn by the native viewer: four map regions, their props and the town's NPCs.*

</div>

This project is rebuilding Pokémon X's game logic and asset pipeline in portable C.
The work now reaches from Pokémon construction and stat calculations to decoding
original textures, inspecting field layouts, and drawing models in native SDL2
applications. Every milestone comes with tests, recorded evidence, and an explicit
account of what remains unknown.

**The destination is a native PC game. Today you can walk out of the player's
house into Vaniville Town, open doors and talk to the townspeople with the game's
own lines, and fight wild Pokémon in the tall grass of Route 2. It runs on a
platform layer that stands in for the 3DS (memory, files, buttons and touch
screen, clock, threads, audio), not on an emulator. Menus and story events are
not there yet, so this is not yet a playable port.**

| Game code rebuilt in C | Battle module rebuilt | Verified milestones | Zones that load | Townspeople who speak | Wild battles |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **2.83%** (2,461 functions) | **26.51%** | **126** | **328** of 360, every placement checked independently | **1,183** NPCs run their own script | **799** species, **618** moves, **53** encounter tables checked |

## Where the project stands

The project runs on two tracks that meet in the native game:

1. **A playable native slice.** A PC application that loads the game's own maps,
   models, scripts and battle data and lets you walk, talk and battle
   ([play it below](#play-the-field-slice)). It reuses original *data*; its
   engine is new host code.
2. **The game's own code, rebuilt in C.** Function by function, from the original
   machine code, each checked byte for byte against the game and covered by
   tests ([progress](#progress-toward-the-full-game) ·
   [what is done](#reconstructed-code)).

**Done so far**

- Pokémon construction, stats, moves, learnsets, names, resources and text loading.
- The battle engine's core: damage, attack and defense, type effectiveness, the event
  system, the action processor and all 27 of its kind routines.
- **Every battle handler table**: all 963 ability, item, move and field handlers, with
  their table functions.
- About a quarter of the battle module (26.51%), now continuing through the rest of
  it by address range.

**In progress**

- The rest of `DllBattle.cro`, split into three address ranges worked in parallel.
- The native slice: menus, items, story events, sound and the field's shaders.

**How work is checked.** Each milestone in [`reconstructed/`](reconstructed/README.md)
carries host tests, AddressSanitizer/UBSan runs, mutation testing, the original bytes
it was rebuilt from (checked against both a live REA/Ghidra session and the game file),
and a `SHA256SUMS` file. `scripts/sweep.sh` re-runs all of it.

## Play the field slice

<table>
  <tr>
    <td width="50%"><a href="docs/native-bch.md#vaniville-town"><img src="docs/images/native-bch-town-talk.png" alt="The player talking to a boy in Vaniville Town, with his line in a message window" width="440"></a></td>
    <td width="50%"><a href="docs/native-bch.md#the-pok%C3%A9mon-themselves"><img src="docs/images/native-bch-pokemon.png" alt="A battle screen with the 3D models of Froakie and a wild Zigzagoon" width="440"></a></td>
  </tr>
</table>

Start in the bedroom, walk downstairs, talk to the NPC there and step out of the
front door into Vaniville Town, then north up Route 1 into Aquacorde Town and
on to Route 2, where the tall grass hides wild Pokémon to battle and catch.
Every person, door, lamp and piece of furniture comes from the game files on
your machine. On Linux or WSL, with SDL2
development files installed:

```sh
make -C native
native/build/pokemon_model_viewer --romfs /path/to/romfs --zone 5
# or start outside the house: --zone 0 --arrive 1
# straight to the tall grass: --zone 259 (add --code-bin PATH for natures)
# save with F5: --save my.sav --code-bin PATH; resume: --load my.sav --code-bin PATH
# for fun: --silly giant, or --silly moonwalk
```

| Key | Action |
| --- | --- |
| W A S D | Walk (hold Shift, or X, to run: the B button) |
| Space or Enter | Talk to the person ahead; turn the page of a message; choose in battle |
| X or Backspace | Go back in the battle menu |
| F5 | Save (with `--save FILE` or `--load FILE`, and `--code-bin`) |
| Mouse on the bottom screen | Touch (with `--bottom-screen`) |
| Arrow keys, + / − | Turn and zoom the camera |
| Esc | Quit |

What works: walking and running with the game's motions, collision with the
terrain and NPCs, doors and stairs between zones, walking from one zone into
the next (Vaniville, Route 1, Aquacorde, Route 2), NPC dialogue from each
zone's compiled script, region props, and wild battles in tall grass with the
game's species, moves and type chart, with experience, level-ups and Poké Balls
that add the catch to your party, and the Pokémon's own animated 3D models.
Your whole party fights: switch with POKéMON, and send in the next one when
one faints. You can save and come back later.
Add `--bottom-screen` for the 3DS touch screen with the battle commands on it.
The Pokémon are lit by their own GPU programs, as on the 3DS
(`--no-vertex-shader` for the earlier lighting).
What is missing: battle effects, items, menus, story events, the game's own
sound (the mixer is ready; the sound files have not been tried) and the field's
shaders. See the
[town record](native/reproduction/bch-town/README.txt) for exactly what was
checked.

## Watch the showcase

This capture shows the native viewer loading Pokémon X's zone 5 from the game's
own data: walk around the bedroom, run downstairs, talk to the NPC, and orbit
the camera around the scene.

<p align="center">
  <video controls muted loop width="960" poster="docs/images/native-bch-zone-walk.png">
    <source src="docs/images/pokemon-x-zone5-showcase.mp4" type="video/mp4">
    <a href="docs/images/pokemon-x-zone5-showcase.mp4">Watch the Pokémon X zone 5 showcase video</a>
  </video>
</p>

Use **W A S D** to walk, **Shift** to run, **Space** to talk, the **arrow keys**
to orbit the camera, and **Esc** to exit. The [capture provenance](docs/images/README.md)
records the local environment and controls.

## See it running

These are actual captures from this workspace's native applications, in the order
the work was done. They show original assets and resource data, with the limits
described below.

<table>
  <tr>
    <td width="50%" valign="top">
      <a href="docs/native-materials.md"><img src="docs/images/native-textured-model.png" alt="Native textured model preview showing blue clouds, stars and a rainbow" width="480"></a>
      <p><strong>Textures become geometry.</strong><br>
      Six CGFX material bindings connect UVs, vertex colors and textures in an unlit software preview. Orbit and zoom around 767 vertices and 936 triangles.</p>
      <p><a href="docs/native-materials.md">Explore the material renderer →</a></p>
    </td>
    <td width="50%" valign="top">
      <a href="docs/native-field.md"><img src="docs/images/native-field-inspector.png" alt="Field inspector displaying colored terrain cells, collision edges and the zone-to-region resource chain" width="480"></a>
      <p><strong>A field becomes inspectable.</strong><br>
      Follow zone 5 → matrix 12 → region 165. Inspect terrain words, collision edges and an inspection marker with a deliberately restricted movement policy.</p>
      <p><a href="docs/native-field.md">Follow the field resource chain →</a></p>
    </td>
  </tr>
</table>

<p align="center">
  <a href="docs/native-bch.md#native-textured-preview"><img src="docs/images/native-bch-textured.png" alt="The original field 165 room drawn with its area 75 textures in the native model viewer" width="720"></a>
</p>

**The field gets its textures.** The same room now draws with area 75's
textures. Each of its twelve materials picks its texture through its own first
combiner stage, and an independent check re-derives all 432 register values the
preview reads. With `--combiners` the viewer runs all six combiner stages and the
model's baked vertex colors, checked against an independent oracle on 116,000
evaluations. [See the textured field preview →](docs/native-bch.md#native-textured-preview)

<table>
  <tr>
    <td width="50%"><a href="docs/native-bch.md#directional-fragment-lighting"><img src="docs/images/native-bch-lighting-day.png" alt="Field 165 lit by the game's daytime sun light" width="440"></a></td>
    <td width="50%"><a href="docs/native-bch.md#directional-fragment-lighting"><img src="docs/images/native-bch-lighting-night.png" alt="Field 165 lit by the game's night light" width="440"></a></td>
  </tr>
</table>

**The room is lit by its own lights.** The field's sun and night lights live in a
separate scene environment, which the viewer now decodes and applies. Two
conventions come from the original executable: the sign of the light direction,
and how light and material colors combine. The lighting matches an independent
oracle on 20,970 evaluations.
[See day and night lighting →](docs/native-bch.md#directional-fragment-lighting)
With `--walk`, the game's player-character model walks the lit room on its terrain
grid and collision floor; all 52 walkable cells line up with the model's floor.
The player is skinned and animated from the game's own motion pack. With
`--zone 5` the scene comes entirely from game data: the player walks the house in
real time, takes the stairs between floors and talks to the NPC downstairs, who
answers with her line from the game's own script and text.


**The house opens onto the town.** A town spans several map regions. The viewer
finds the zone's cells in the map's table of zones, joins their terrain into one
grid and places the town's NPCs and doors from their world tiles. Each region's
props, from doors and lamps to the tables inside the houses, come from the area's
prop registry. Frames are drawn in bands on several CPU cores with the same
pixels as one pass. [See Vaniville Town →](docs/native-bch.md#vaniville-town)

[What remains before the first playable →](docs/PLAYABLE_SLICE.md#what-remains-before-the-first-playable)

The previews do not reproduce the game's complete shaders: the field models'
vertex shaders, point lights, fog and projected textures are still missing.
The terrain image records an earlier milestone; its footer predates the separate
BCH wireframe viewer shown above. The marker is an inspection tool, not a player
character. [Capture provenance and validation](docs/images/README.md) identify the
source of each image.

An earlier native checkpoint textured the selected BCH field model. Every bound
texture matches an image already verified pixel by pixel, and 99.85% of the
covered pixels in a software capture are exact texels. Earlier checkpoints match
every position, UV and rebased index, and follow the zone's area ID into the
texture archive and its BCH section consumer in the original executable.
[Read the geometry evidence](native/reproduction/bch-native/README.txt) or
[inspect the texture comparison](native/reproduction/bch-textures/README.txt).

## Get started

### Run the reconstructed logic

You need Git, Make, a C11 compiler and Python 3. On Linux or WSL:

```sh
git clone https://github.com/chanadinh/pokemon-x-decomp.git
cd pokemon-x-decomp
make -C reconstructed test
python3 -m unittest discover -s tests -v
```

These tests use synthetic data and need no game files or Ghidra. Optional
extraction integration tests skip when PowerShell or 3dstool is unavailable.

### Open a native demo

With SDL2 development files and pkg-config installed:

```sh
make -C native all
native/build/pokemon_asset_viewer --demo
native/build/pokemon_model_viewer --demo --textured
native/build/pokemon_field_viewer --demo
```

All three demos run without game files. The texture viewer provides pan/zoom and
image export; the model viewer provides orbit/zoom and frame capture; the field
viewer provides terrain and collision inspection. See the
[build instructions and controls](native/README.md).

### Inspect your local game assets

Replace `/path/to/romfs` with your locally extracted RomFS directory:

```sh
# Original textured CGFX sample
native/build/pokemon_model_viewer --romfs /path/to/romfs \
  --archive a/1/0/2 --entry 0 --textured

# BCH field wireframe pictured above; topology interpretation is explicit
native/build/pokemon_model_viewer --romfs /path/to/romfs \
  --archive a/0/4/1 --entry 165 --section 1 --triangle-list

# The same field with its area textures (unlit, first combiner stage only)
native/build/pokemon_model_viewer --romfs /path/to/romfs \
  --archive a/0/4/1 --entry 165 --section 1 --triangle-list --textured \
  --texture-archive a/0/1/3 --texture-entry 75 --texture-section 11
# Add --combiners for all six combiner stages with baked vertex colors, then
# --environment-archive a/0/0/3 --environment-entry 137 --environment-section 0
# for directional lighting (--lighting day|night)

# List the selected area's 19 BCH textures
native/build/pokemon_asset_viewer --romfs /path/to/romfs \
  --archive a/0/1/3 --entry 75 --section 11 --list-textures

# Terrain and collision inspector
native/build/pokemon_field_viewer --romfs /path/to/romfs --zone 5
```

## Progress toward the full game

How much of the game's own code has been rebuilt in C, measured in machine-code
bytes of reconstructed functions that are checked against the original:

| Code | Reconstructed | Total | Share |
| --- | --- | --- | --- |
| Main executable (`code.bin` text) | 219 functions, 26,024 bytes | 4,439,772 bytes | 0.59% |
| Battle module (`DllBattle.cro` text) | 2,242 functions, 222,696 bytes | 840,188 bytes | 26.51% |
| **All game code** (main + 133 CRO modules) | **2,461 functions, 248,720 bytes** | **8,782,284 bytes** | **2.83%** |

So roughly **2.83%** of the original program has been reconstructed so far
(126 milestones).

- `python3 scripts/progress.py` recomputes these figures from the evidence files.
- Each implemented function counts once, by its body size; helpers that were only
  compared, not rebuilt, do not count.
- All 963 handlers of the six battle handler tables are rebuilt, with the tables'
  functions and registrars. 630 of those table functions are identical
  four-instruction stubs that differ only in their constants
  ([battle_tables_1](reconstructed/battle_tables_1/README.md),
  [battle_tables_2](reconstructed/battle_tables_2/README.md)); one shared routine
  models them, and every stub's bytes are checked. This is why the function count
  jumped around milestone 95.
- The figure measures code, not effort or playability. The native viewer, decoders
  and renderer ([Play the field slice](#play-the-field-slice)) reuse original data,
  not original code, and are not counted. Code size is also uneven in difficulty;
  the battle and Pokémon systems done so far are among the denser parts.

## Reconstructed code

The visual tools sit alongside 126 connected C reconstruction milestones, grouped here
by area. Each links to its own README with the functions, evidence and tests.

| Area | Milestones | What is rebuilt |
| --- | :---: | --- |
| Wild battles and Pokémon data | 19 | Wild-battle setup, Pokémon construction, data, state, stats, moves, learnsets, names, personal and growth data, archives, resource boot and text loading ([wild-battle setup](reconstructed/wild_battle_setup/README.md), [Pokémon data](reconstructed/pokemon_data/README.md), [archive I/O](reconstructed/archive_io/README.md), [message resources](reconstructed/message_resources/README.md)) |
| Battle engine core | 18 | Damage, attack/defense, type effectiveness, the event system, handler registration, the action processor and all 27 kind routines, command and message writers, battler services ([damage](reconstructed/battle_damage/README.md), [event system](reconstructed/battle_event/README.md), [action processor](reconstructed/battle_process/README.md)) |
| Battle handler tables | 65 | **Complete:** all 288 ability, 247 item, 386 move, 20 side-effect, 17 position and 5 field handlers, plus every table function ([handler registration](reconstructed/battle_handler/README.md), [table functions](reconstructed/battle_tables_1/README.md)) |
| Rest of the battle module, by address | 24 | In progress: `battle_low_N` (`10802000`-`10840000`), `battle_mid_N` (`10880000`-`108a6000`) `battle_core_N` (`10840000`-`10880000`) and `battle_high_N` (`108a6000` and up), each working out from functions that rebuilt code already calls |

<details>
<summary><strong>Full milestone list (126)</strong></summary>

| Subsystem | Reconstructed behavior |
| --- | --- |
| [Wild-battle script wrapper](reconstructed/call_wild_battle/README.md) | Argument handling and helper call order |
| [Wild-battle setup](reconstructed/wild_battle_setup/README.md) | Buffer initialization, packed records and context updates |
| [Battle task](reconstructed/battle_task/README.md) | Task creation, request consumption and state handling |
| [Encounter builder](reconstructed/encounter_builder/README.md) | Creation parameters, population loop and configuration selection |
| [Pokémon constructor](reconstructed/pokemon_constructor/README.md) | Parameter normalization, allocation, manager setup and XOR transform |
| [Pokémon data](reconstructed/pokemon_data/README.md) | Population, 26 field setters, checksum and storage codec |
| [Pokémon state](reconstructed/pokemon_state/README.md) | Initialization, HP/PP refresh and 13 field accessors |
| [Pokémon stats](reconstructed/pokemon_stats/README.md) | HP/stat updates, nature adjustment and growth-to-level lookup |
| [Pokémon moves](reconstructed/pokemon_moves/README.md) | Constructor move insertion, ordered slots and maximum PP |
| [Pokémon learnsets](reconstructed/pokemon_learnset/README.md) | Entry access, form selection, loading orchestration and caching |
| [Pokémon names](reconstructed/pokemon_names/README.md) | UTF-16/control-token copy, form indices, name building and storage |
| [Move resources](reconstructed/pokemon_move_resource/README.md) | Field dispatch, ID fallback, payload copying and cache lookup/replacement, reviewed through live REA MCP |
| [Message resources](reconstructed/message_resources/README.md) | Resident/cached/streamed text loading, language selection, UTF-16 decoding and token-aware length |
| [Personal data](reconstructed/pokemon_personal/README.md) | Species/form record selection, 46 field selectors and current-record wrappers |
| [Growth resources](reconstructed/pokemon_growth/README.md) | Growth-rate selection, curve loading, cache lookup/replacement and 404-byte copying |
| [Archive I/O](reconstructed/archive_io/README.md) | Member lookup, locked member reads/seeks and 64-bit file-stream read/seek/position |
| [Archive index](reconstructed/archive_index/README.md) | GARC index parsing, resident member-table construction and resource-archive opening |
| [Resource initialization](reconstructed/pokemon_resources/README.md) | Boot-time personal-table load, archives, descriptors, records and caches |
| [Message construction](reconstructed/message_construction/README.md) | Message-resource construction/opening/destruction and move-resource boot |
| [Battle damage](reconstructed/battle_damage/README.md) | The battle engine's damage calculation from `DllBattle.cro`, checked call by call in live battles |
| [Battle attack/defense](reconstructed/battle_stats/README.md) | Attack and defense values: substitution, critical-hit stages, stat swap, sandstorm, final multipliers |
| [Battle type effectiveness](reconstructed/battle_types/README.md) | Type-chart lookup with Inverse Battle, dual-type combination and damage scaling, checked against the original chart |
| [Battle type matchup](reconstructed/battle_matchup/README.md) | A move against all defending types: Roost, ability events, airborne Ground immunity and the immunity message |
| [Battle event system](reconstructed/battle_event/README.md) | The event variable stack, dispatch and handler walk that every battle routine uses |
| [Battle handler registration](reconstructed/battle_handler/README.md) | Handler pool, sorted registration and removal, and ability, item, move and field handler lookup, checked over every original table row |
| [Battle ability handlers](reconstructed/battle_ability/README.md) | Thirteen ability handlers that change attack and defense (Huge Power, Blaze, Guts, Thick Fat, Fur Coat and others) |
| [Battle move-power abilities](reconstructed/battle_power/README.md) | All nineteen move-power ability handlers (Technician, Iron Fist, Sheer Force, Strong Jaw, the Auras and others) |
| [Battle damage modifiers](reconstructed/battle_modifier/README.md) | Every final-damage handler: type-resist berries, Expert Belt, Life Orb, Metronome, Multiscale, Filter, Sniper and the moves that double against Dig, Dive or Minimize |
| [Battle type changes](reconstructed/battle_typechange/README.md) | Every move-type handler: Normalize, Aerilate, Pixilate, Refrigerate, Weather Ball, Hidden Power, Judgment, Natural Gift, Techno Blast, Curse, Struggle |
| [Battle immunities](reconstructed/battle_immunity/README.md) | Every move-blocking handler: the absorbing abilities, Flash Fire, Wonder Guard, Soundproof, Overcoat, Magic Bounce, Safety Goggles, Magic Coat, Telekinesis and others |
| [Battle stat stages](reconstructed/battle_stage/README.md) | Every stat-stage handler: Simple, Contrary, Clear Body, Hyper Cutter, Keen Eye, Big Pecks, Flower Veil, Defiant and Competitive |
| [Battle status prevention](reconstructed/battle_status/README.md) | Every status-blocking handler: Limber, Insomnia, Immunity, Water Veil, Magma Armor, Own Tempo, Oblivious, Leaf Guard, the Veils and Uproar |
| [Battle switch-in](reconstructed/battle_switchin/README.md) | 23 of 28 switch-in handlers: the weather setters, Intimidate, entry cures, Forecast, Flower Gift, Unnerve, Mold Breaker and the other announcements |
| [Battle insight](reconstructed/battle_insight/README.md) | The last five switch-in handlers: Trace, Download, Forewarn, Anticipation and Frisk |
| [Battle actions](reconstructed/battle_action/README.md) | The action stack, commit, ability popup, message builders and temporary buffer every handler uses |
| [Battle action processor](reconstructed/battle_process/README.md) | `10819600`, which runs every committed record: gating, 63 kinds and the outcome bits |
| [Battle kind routines](reconstructed/battle_kinds/README.md) | The processor's stat-stage, weather and ability-change routines, completing the path from handler to effect |
| [Battle effect routines](reconstructed/battle_effects/README.md) | Six more kind routines: values, stage setting and clearing, field flags, side entries, transfer |
| [Battle outcome routines](reconstructed/battle_outcomes/README.md) | Five more kind routines: stat values, fainting, leaving, healing, swapping |
| [Battle change routines](reconstructed/battle_changes/README.md) | Four more kind routines: conditions, HP changes, status, types |
| [Battle restore routines](reconstructed/battle_restores/README.md) | Four more kind routines: HP and PP restoring, held items, transforming |
| [Battle cure routines](reconstructed/battle_cures/README.md) | The last five kind routines (cures, items, moves, side cures): all 27 now reconstructed |
| [Battle command writer](reconstructed/battle_command/README.md) | `1086c22c` and its queue encoder: every command the battle routines send becomes the original's queued bytes |
| [Battle message routines](reconstructed/battle_message/README.md) | `1086b5e0`, `1086bbe8` and `10867bbc`: battle messages queued as the original does |
| [Battle battler services](reconstructed/battle_services/README.md) | Stat stages and values, HP loss and restore, cures, the status check and the stat-stage applier |
| [Battle item handlers 1](reconstructed/battle_items_1/README.md) | 19 cure and HP berry handlers with their shared routines |
| [Battle move handlers 1](reconstructed/battle_moves_1/README.md) | 33 of the 34 base-power move handlers (event 0x3c) |
| [Battle ability handlers 1](reconstructed/battle_abilities_1/README.md) | 14 contact-ability handlers (event 0x53) with their shared helpers |
| [Battle status applier](reconstructed/battle_conditions/README.md) | `108629b8`: applying a status with its animation, message, events and item reaction |
| [Battle move handlers 2](reconstructed/battle_moves_2/README.md) | The last 15 move handlers of events 0x3c-0x40 (damage-calculation inputs), with Eruption/Water Spout |
| [Battle ability handlers 2](reconstructed/battle_abilities_2/README.md) | 17 weather-ability handlers |
| [Battle item handlers 2](reconstructed/battle_items_2/README.md) | 23 pinch-berry handlers and the Figy body |
| [Battle move handlers 3](reconstructed/battle_moves_3/README.md) | 20 fixed-damage and type-matchup move handlers with 3 shared routines |
| [Battle ability handlers 3](reconstructed/battle_abilities_3/README.md) | 9 end-of-turn ability handlers (events 0x7f/0x80) |
| [Battle move handlers 4](reconstructed/battle_moves_4/README.md) | 23 move handlers for accuracy, semi-invulnerable targets, added effects and end-of-turn cleanup |
| [Battle ability handlers 4](reconstructed/battle_abilities_4/README.md) | 27 move-calculation ability handlers |
| [Battle item handlers 3](reconstructed/battle_items_3/README.md) | 29 power-boosting held-item handlers (event 0x3d) |
| [Battle move handlers 5](reconstructed/battle_moves_5/README.md) | 27 field- and side-condition move handlers (events 0xaa/0xad) with 2 shared routines |
| [Battle ability handlers 5](reconstructed/battle_abilities_5/README.md) | 15 redirect, absorb and blocking ability handlers |
| [Battle item handlers 4](reconstructed/battle_items_4/README.md) | 37 gem handlers with 3 shared helpers |
| [Battle move handlers 6](reconstructed/battle_moves_6/README.md) | 16 two-turn move handlers |
| [Battle ability handlers 6](reconstructed/battle_abilities_6/README.md) | 21 status-cure and secondary-effect ability handlers with 4 helpers |
| [Battle item handlers 5](reconstructed/battle_items_5/README.md) | 23 stat and critical-hit item handlers |
| [Battle move handlers 7](reconstructed/battle_moves_7/README.md) | 11 after-hit move handlers (event 0x8c) with the shared Smack Down routine |
| [Battle ability handlers 7](reconstructed/battle_abilities_7/README.md) | 14 trapping, escape, priority and endurance ability handlers |
| [Battle item handlers 6](reconstructed/battle_items_6/README.md) | 11 accuracy and duration item handlers |
| [Battle move handlers 8](reconstructed/battle_moves_8/README.md) | All 11 move-failure handlers of event 0x2e, including Sky Drop |
| [Battle ability handlers 8](reconstructed/battle_abilities_8/README.md) | 9 item and after-move ability handlers |
| [Battle item handlers 7](reconstructed/battle_items_7/README.md) | 12 residual held-item handlers |
| [Battle move handlers 9](reconstructed/battle_moves_9/README.md) | All 13 after-move handlers of event 0x24, with Secret Power and its environment routine |
| [Battle ability handlers 9](reconstructed/battle_abilities_9/README.md) | 20 hook ability handlers |
| [Battle item handlers 8](reconstructed/battle_items_8/README.md) | 19 handlers for items set off by a hit |
| [Battle move handlers 10](reconstructed/battle_moves_10/README.md) | All 20 handlers of event 0x1f, the check before a move runs |
| [Battle ability handlers 10](reconstructed/battle_abilities_10/README.md) | 14 form ability handlers |
| [Battle item handlers 9](reconstructed/battle_items_9/README.md) | 12 turn-order, survival and flinch item handlers |
| [Battle move handlers 11](reconstructed/battle_moves_11/README.md) | All 10 handlers of events 0x18/0x19, for moves that call other moves |
| [Battle field handlers](reconstructed/battle_abilities_11/README.md) | The five field (position) table handlers |
| [Battle item handlers 10](reconstructed/battle_items_10/README.md) | 12 herb handlers with the lowered-stat helper |
| [Battle move handlers 12](reconstructed/battle_moves_12/README.md) | 11 handlers: Sky Drop's remaining four and the lock releases of events 0x21/0x23/0x26 |
| [Battle ability handlers 12](reconstructed/battle_abilities_12/README.md) | 12 transformation, status and move-reaction ability handlers |
| [Battle item handlers 11](reconstructed/battle_items_11/README.md) | 7 item handlers of event 0x8c with 2 switch-flag helpers |
| [Battle move handlers 13](reconstructed/battle_moves_13/README.md) | 10 handlers: protection breakers and the rest of event 0x4d |
| [Battle ability handlers 13](reconstructed/battle_abilities_13/README.md) | The last three ability-table handlers and a helper; all 288 ability-table handlers are now reconstructed |
| [Battle item handlers 12](reconstructed/battle_items_12/README.md) | 13 Leppa and Micle Berry handlers with 3 helpers |
| [Battle move handlers 14](reconstructed/battle_moves_14/README.md) | All 16 move handlers of events 0x01-0x0e |
| [Battle move handlers B1](reconstructed/battle_moves_b1/README.md) | The 5 move handlers of events 0xae-0xb4 |
| [Battle item handlers 13](reconstructed/battle_items_13/README.md) | The last 8 item-table handlers; all 247 item-table handlers are now reconstructed |
| [Battle move handlers 15](reconstructed/battle_moves_15/README.md) | All 11 move handlers of events 0x15-0x27 |
| [Battle move handlers B2](reconstructed/battle_moves_b2/README.md) | 17 move handlers of event 0xac |
| [Battle side-effect handlers](reconstructed/battle_fields_1/README.md) | The 20 side-effect table handlers with 4 helpers |
| [Battle move handlers B3](reconstructed/battle_moves_b3/README.md) | 12 more move handlers of event 0xac |
| [Battle position-effect handlers](reconstructed/battle_fields_2/README.md) | The 17 position-effect table handlers (terrains, Water Sport, Mud Sport, Ion Deluge); every non-move handler table is now reconstructed |
| [Battle move handlers 16](reconstructed/battle_moves_16/README.md) | 19 move handlers of events 0x2a-0x53 |
| [Battle move handlers B4](reconstructed/battle_moves_b4/README.md) | 10 more move handlers of event 0xac |
| [Battle handler-table functions](reconstructed/battle_tables_1/README.md) | The 383 table functions of the five non-move tables (382 four-instruction stubs and the terrain selector) and four registrars |
| [Battle move handlers 17](reconstructed/battle_moves_17/README.md) | 13 move handlers of events 0x54-0x6d |
| [Battle move handlers B5](reconstructed/battle_moves_b5/README.md) | 14 more move handlers of event 0xac |
| [Battle move handlers 18](reconstructed/battle_moves_18/README.md) | 13 move handlers of events 0x7d-0x9f |
| [Battle move-table functions](reconstructed/battle_tables_2/README.md) | The 248 distinct table functions of the move table's 296 rows (one more is shared with a table in battle_tables_1) |
| [Battle move handlers B6](reconstructed/battle_moves_b6/README.md) | 8 more move handlers of event 0xac (Defog, Stockpile, Ally Switch, Acupressure, Power Swap, Baton Pass, Psycho Shift, Spiky Shield) |
| [Battle move handlers 19](reconstructed/battle_moves_19/README.md) | The lower half (11) of the last event-0xac move handlers |
| [Battle move handlers B7](reconstructed/battle_moves_b7/README.md) | Heal Bell and Aromatherapy with their shared body; all 386 move-table handlers are now reconstructed |
| [Battle core helpers 1](reconstructed/battle_core_1/README.md) | 28 helpers (battler status, type queries and others) that earlier milestones call |
| [Battle mid-band helpers 1](reconstructed/battle_mid_1/README.md) | 18 functions in `10880000`-`108a6000` that earlier milestones call |
| [Battle core helpers 2](reconstructed/battle_core_2/README.md) | 21 more helpers in `10840000`-`10880000` and above `108a6000` |
| [Battle low-address helpers 1](reconstructed/battle_low_1/README.md) | 15 functions in `10802000`-`10840000` that earlier milestones call |
| [Battle mid-band page objects 2](reconstructed/battle_mid_2/README.md) | 22 init, teardown and per-frame update functions of five page-object families |
| [Battle core helpers 3](reconstructed/battle_core_3/README.md) | 19 more helpers in `10840000`-`10880000` and above `108a6000` |
| [Battle low-address state hooks 2](reconstructed/battle_low_2/README.md) | 24 state hooks of a menu/page state machine in `108395d8`-`1083f270` |
| [Battle mid-band teardowns 3](reconstructed/battle_mid_3/README.md) | 19 teardowns and accessors of the page-object families |
| [Battle low-address state hooks 3](reconstructed/battle_low_3/README.md) | 15 more hooks of the page state machine |
| [Battle low-address functions 4](reconstructed/battle_low_4/README.md) | 7 functions: a release helper, three state hooks, a jump-table mapper, a message writer and an event 0xa5 walk |
| [Battle core helpers 4](reconstructed/battle_core_4/README.md) | 15 more helpers in `10840000`-`10880000` and above `108a6000` |
| [Battle core helpers 5](reconstructed/battle_core_5/README.md) | 22 more helpers in the same ranges |
| [Battle low-address command handlers 5](reconstructed/battle_low_5/README.md) | 22 small handlers of a command table in `10807814`-`10839ba4` |
| [Battle client-side screen methods 6](reconstructed/battle_core_6/README.md) | 28 methods of the battle screen objects |
| [Battle mid-band condition cases 4](reconstructed/battle_mid_4/README.md) | The 15 condition cases of the switch jump table at `108a0fbc` |
| [Battle low-address command handlers 6](reconstructed/battle_low_6/README.md) | 23 more command-table handlers and 2 frontier helpers |
| [Battle frontier helpers 7](reconstructed/battle_core_7/README.md) | 24 small helpers that earlier milestones call |
| [Battle low-address command handlers 7](reconstructed/battle_low_7/README.md) | 24 more command-table handlers and a frontier helper |
| [Battle mid-band script-command handlers 5](reconstructed/battle_mid_5/README.md) | 16 script-command handlers, two callees and a sibling case of battle_mid_4's switch, and a list walk |
| [Battle frontier helpers 8](reconstructed/battle_core_8/README.md) | 18 more helpers that earlier milestones call |
| [Battle high-address functions, batch 1 (108a6000 and up)](reconstructed/battle_high_1/README.md) | 35 object methods above `108a6000`: set-up and tear-down, virtual queries, forwarders, a ring-buffer search and a slot-table update |
| [Battle mid-band script-command handlers, batch 6](reconstructed/battle_mid_6/README.md) | 21 more script-command handlers of the family battle_mid_5 started |
| [Battle low-address command handlers, batch 8 (10802000-10840000)](reconstructed/battle_low_8/README.md) | 26 more command-table handlers: battler, context and stepped message commands |
| [Battle frontier helpers, batch 9](reconstructed/battle_core_9/README.md) | 20 jump-table dispatchers and record helpers that earlier milestones call |

</details>

The archive object constructors, platform file calls and OS services
still use synthetic resources or callbacks where their
dependencies remain unresolved. These are analyst-authored reconstructions, not
recovered original source or builds that match the original machine code.
The [REA MCP workflow](docs/REA_MCP.md) now supplies live analysis; the
move-resource suite connects the new service to reconstructed maximum PP. The
message suite connects loading/decoding to the name builder and checks 105,636
loads against the original English game/story text. The personal-data suite
checks all 799 records and connects form selection to reconstructed learnsets.
The growth suite replaces the stats callback with the reconstructed selector and
checks 482,100 level resolutions against all eight original growth curves.
The archive suite reads all 44,512 members of the 271 original GARC archives
through the reconstructed member/stream path, and the index suite rebuilds
every archive's member table from its original bytes. The resource suite boots
the Pokémon data system from the original archives and runs the personal,
growth and learnset services from that state alone. The message-construction
suite builds every original text resource and loads all 70,424 lines through it.

<details>
<summary><strong>What the validation establishes</strong></summary>

- The latest native milestone passes **21 C suites and 110 Python tests**, plus AddressSanitizer, UndefinedBehaviorSanitizer and LeakSanitizer checks on the viewer's zone, town and dialogue runs.
- For all **360 zones**, an independent reader re-derives each scene from the map matrix and agrees with the viewer on every region placement, **2,864** props, **2,217** NPC tiles and **593** warp tiles in the **328** zones that load; an independent walk predicts the zone crossings from Vaniville to Aquacorde. **1,459** prop records and **3,063** prop-registry entries match the native decoders.
- Battle data: all **799** personal entries, **618** moves, **799** learnsets, **53** encounter tables and the type chart match an independent parser; the reconstructed HP and stat routines agree with the published formulas on **9,576** cases, **20,000** damage cases agree, and an independent model predicts every message of a recorded Route 2 battle. All eight growth tables match the published formulas, and **266,514** level, experience and catch cases agree with an independent implementation. All **977** non-empty Pokémon battle models and all **972** battle motion packs decode identically in independent parsers. Saved party records, written through the reconstructed Pokémon data codec, decode and re-encode byte for byte with an independent PK6 reader.
- All **2,524** NPC script runs and all **7,607** story-text lines match a separately written Pawn interpreter and text decoder.
- The field's **16 environment lights, 12 light sets and 7,068 normal components** match an independent parser. The lighting evaluator matches an independent float32 oracle of the pinned emulator behavior on **20,970** evaluations, and **44** original-code words back its sign and color conventions.
- The six-stage combiner evaluator matches an independent oracle of the pinned emulator behavior on **116,000** evaluations, and **2,356** decoded vertex colors match bit for bit.
- The selected field's **12 material bindings and 432 register observations** match an independent parser that follows pinned CTRMap register layouts.
- The selected area's **100,608 texture pixels** match an independent decoder and separately implemented alpha/tile reconstruction.
- The selected field's **positions, UVs and indices** match an independent geometry reference at the native renderer's documented precision.
- The area-consumer trace checks **1,348 instructions** against original executable bytes across thirteen functions.
- All **901 earlier reconstruction checkpoint files** retain their recorded hashes.

A read-only [running-game check](docs/RUNNING_GAME_CHECKS.md) against Azahar
matches the reconstructed boot-time resource state in 20 of 20 checks,
including every archive member table and the loaded personal table. Breakpoint
captures of 220 live calls, including 100 level-up stat recalculations on real
Pokémon objects, replay through the reconstruction byte for byte.

These results validate specific boundaries. Beyond that state check, they do not establish running-game
behavior or visual equivalence. The analysis baseline's 133 CRO modules, 44,279
candidate functions and 230 exported pseudocode functions are inventory counts;
the completion share is in [Progress toward the full game](#progress-toward-the-full-game).

</details>

## The road to a playable slice

The next step is to connect these tested pieces into a game scene:

- **Open the world:** stream map regions instead of reloading on each zone crossing, run zone-entry scripts, and honor the story flags that decide which NPCs appear.
- **Complete the field renderer:** add the vertex shader's outputs, bump maps, point lights and the day/night selection, fog and projected textures; establish original culling and the game camera.
- **Ground the player in the game's code:** reconstruct the game's own controller (spawn, speeds, terrain flags, collision response) and the remaining script natives.
- **Finish the gameplay loop:** trace the damage, experience, catch and move effects in the game's battle module, add items and evolution.
- **Compare against the original:** capture a repeatable reference scenario and check behavior at each boundary.

The [roadmap](ROADMAP.md) tracks dependencies. The
[first playable slice](docs/PLAYABLE_SLICE.md) defines acceptance criteria.

Contributions in C, ARM reverse engineering, tooling, documentation and testing
are welcome. Start with [CONTRIBUTING.md](CONTRIBUTING.md),
[report a reproducible bug](https://github.com/chanadinh/pokemon-x-decomp/issues/new?template=bug_report.yml),
or [propose a research task](https://github.com/chanadinh/pokemon-x-decomp/issues/new?template=research_task.yml).
Star the repository to follow its progress, or use **Watch → Custom → Releases**
for release notifications.

## CI/CD package

The GitHub Actions pipeline validates pull requests and pushes, then publishes
the development environment as a GitHub Container Registry package on pushes to
`main` and version tags. After the first successful workflow run, pull the
package with:

```sh
docker pull ghcr.io/chanadinh/pokemon-x-decomp:latest
docker run --rm -it ghcr.io/chanadinh/pokemon-x-decomp:latest
```

The image contains the portable-C source and its Ubuntu build dependencies. It
does not contain Nintendo game files or other copyrighted game assets.

## Project notebook

[Native viewers](native/README.md) · [Source milestones](reconstructed/README.md) ·
[Analysis workflow](docs/ANALYSIS_WORKSPACE.md) · [Tool versions](tools/versions.json) ·
[Screenshot provenance](docs/images/README.md)

ROMs, executables, extracted model/texture payloads, generated analysis and saved
Ghidra projects remain local and excluded from Git. Selected native-viewer
screenshots are included for documentation. Pokémon is owned by its respective
rights holders; this project is unofficial and unaffiliated. No project license
has been declared yet.
