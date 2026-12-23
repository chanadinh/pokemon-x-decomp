# Pokémon X host reconstruction milestones

This source bundle contains one hundred and twenty-six connected, independently reviewed pieces:

- `call_wild_battle/`: script argument handling and helper call sequence.
- `wild_battle_setup/`: temporary-buffer initialization, 12-byte record
  decoding, preparation sequencing, and the final context state write.
- `battle_task/`: task allocation/initialization/list registration,
  request consumption, state flag updates, and submission return behavior.
- `encounter_builder/`: per-record creation parameters, weighted optional
  value selection, population-loop behavior, and configuration selection.
- `pokemon_constructor/`: creation-parameter normalization, object/data/manager
  construction, extra-buffer XOR transformation, and state acquire/restore.
- `pokemon_data/`: data population, field setters, checksum, manager encoding
  and decoding, block selection, and ability/growth lookup orchestration.
- `pokemon_state/`: base/extra initialization, derived-state sequencing,
  HP/PP refresh, and 13 storage accessors for species, form, growth, moves,
  PP, auxiliary HP/status, and the name flag.
- `pokemon_stats/`: HP and five stat updates, fixed-width scalar calculations,
  nature adjustment, growth-to-level scanning, object-level/max-HP lookup,
  IV/EV/nature/auxiliary getters, and six auxiliary stat setters.
- `pokemon_moves/`: constructor move insertion with ordered slot shifting,
  preserved PP/PP Ups, and maximum-PP calculation through move selector 5.
- `pokemon_learnset/`: count/entry accessors, form-aware loading, bounded
  terminator scanning, cache lookup/replacement and record copying.
- `pokemon_names/`: shared UTF-16/control-token copying, species/form indices,
  name construction through a text service, and name storage through the codec.
- `pokemon_move_resource/`: move-field dispatch, bounded resource selection,
  payload copying and byte-sized cache lookup/replacement, reviewed through live REA MCP.
- `message_resources/`: resident/cached/streamed text loading, language selection,
  UTF-16 decoding and token-aware length, connected to the name builder.
- `pokemon_personal/`: species/form row selection, 64-byte grouped copying,
  46 field selectors and current-record wrappers, connected to learnset loading.
- `pokemon_growth/`: growth-rate selection through personal data, curve loading,
  cache lookup/replacement and grouped 404-byte copying, connected to level resolution.
- `archive_io/`: resident member information, locked member reads/seeks and
  64-bit file-stream read/seek/position, connected through growth loading.
- `archive_index/`: GARC index parsing, resident member-table construction,
  partial reads and growth/move archive opening.
- `pokemon_resources/`: boot-time personal-table loading, archive opening,
  descriptor/record/cache construction and non-resident member lookup.
- `message_construction/`: message-resource construction, member opening and
  destruction, plus move-resource boot.
- `battle_damage/`: the DllBattle damage calculation, the first CRO-module
  reconstruction, checked call by call against live battles.
- `battle_stats/`: the attack and defense values the damage calculation uses.
- `battle_types/`: type-chart lookup, dual-type combination and damage scaling.
- `battle_matchup/`: a move against a battler's types, with Roost and Ground immunity.
- `battle_event/`: the event variable stack, dispatch and handler walk.
- `battle_handler/`: handler pool, registration and the ability/item/move/field tables.
- `battle_ability/`: thirteen attack and defense ability handlers.
- `battle_power/`: the nineteen move-power ability handlers.
- `battle_modifier/`: every final-damage handler (abilities, items, moves).
- `battle_typechange/`: every move-type handler (abilities, moves).
- `battle_immunity/`: every move-blocking handler (abilities, item, moves).
- `battle_stage/`: every stat-stage handler (twelve abilities).
- `battle_status/`: every status-prevention handler (twelve abilities, Uproar).
- `battle_switchin/`: 23 of the 28 switch-in handlers.
- `battle_insight/`: the other five (Trace, Download, Forewarn, Anticipation, Frisk).
- `battle_action/`: the action stack, commit, popup, message and temporary-buffer services.
- `battle_process/`: the action processor that runs every committed record.
- `battle_kinds/`: its stat-stage, weather and ability-change routines.
- `battle_effects/`: six more of its kind routines.
- `battle_outcomes/`: five more of its kind routines.
- `battle_changes/`: four more of its kind routines.
- `battle_restores/`: four more of its kind routines.
- `battle_cures/`: the last five of its kind routines.
- `battle_command/`: the command writer and its queue encoder.
- `battle_message/`: the message routines.
- `battle_services/`: battler services the kind routines call.
- `battle_items_1/`: cure and HP berry handlers.
- `battle_moves_1/`: base-power move handlers.
- `battle_abilities_1/`: contact-ability handlers.
- `battle_conditions/`: the status applier.
- `battle_moves_2/`: damage-calculation move handlers.
- `battle_abilities_2/`: weather-ability handlers.
- `battle_items_2/`: pinch-berry handlers.
- `battle_moves_3/`: fixed-damage and type-matchup move handlers.
- `battle_abilities_3/`: end-of-turn ability handlers.
- `battle_moves_4/`: accuracy, added-effect and cleanup move handlers.
- `battle_abilities_4/`: move-calculation ability handlers.
- `battle_items_3/`: power-boosting held-item handlers.
- `battle_moves_5/`: field- and side-condition move handlers.
- `battle_abilities_5/`: redirect, absorb and blocking ability handlers.
- `battle_items_4/`: gem handlers.
- `battle_moves_6/`: two-turn move handlers.
- `battle_abilities_6/`: status-cure and secondary-effect ability handlers.
- `battle_items_5/`: stat and critical-hit item handlers.
- `battle_moves_7/`: after-hit move handlers.
- `battle_abilities_7/`: trapping, escape, priority and endurance ability handlers.
- `battle_items_6/`: accuracy and duration item handlers.
- `battle_moves_8/`: move-failure handlers.
- `battle_abilities_8/`: item and after-move ability handlers.
- `battle_items_7/`: residual held-item handlers.
- `battle_moves_9/`: after-move handlers and Secret Power.
- `battle_abilities_9/`: hook ability handlers.
- `battle_items_8/`: handlers for items set off by a hit.
- `battle_moves_10/`: pre-move check handlers.
- `battle_abilities_10/`: form ability handlers.
- `battle_items_9/`: turn-order, survival and flinch item handlers.
- `battle_moves_11/`: handlers for moves that call other moves.
- `battle_abilities_11/`: field (position) handlers.
- `battle_items_10/`: herb handlers.
- `battle_moves_12/`: Sky Drop and lock-release move handlers.
- `battle_abilities_12/`: transformation, status and move-reaction ability handlers.
- `battle_items_11/`: item handlers of event 0x8c.
- `battle_moves_13/`: protection-breaker and event 0x4d move handlers.
- `battle_abilities_13/`: the last three ability handlers.
- `battle_items_12/`: Leppa and Micle Berry handlers.
- `battle_moves_14/`: move handlers of events 0x01-0x0e.
- `battle_moves_b1/`: move handlers of events 0xae-0xb4.
- `battle_items_13/`: the last item-table handlers.
- `battle_moves_15/`: move handlers of events 0x15-0x27.
- `battle_moves_b2/`: move handlers of event 0xac (first group).
- `battle_fields_1/`: side-effect table handlers.
- `battle_moves_b3/`: move handlers of event 0xac (second group).
- `battle_fields_2/`: position-effect table handlers.
- `battle_moves_16/`: move handlers of events 0x2a-0x53.
- `battle_moves_b4/`: move handlers of event 0xac (third group).
- `battle_tables_1/`: non-move handler-table functions and registrars.
- `battle_moves_17/`: move handlers of events 0x54-0x6d.
- `battle_moves_b5/`: move handlers of event 0xac (fourth group).
- `battle_moves_18/`: move handlers of events 0x7d-0x9f.
- `battle_tables_2/`: the move table's table functions.
- `battle_moves_b6/`: move handlers of event 0xac (fifth group).
- `battle_moves_19/`: the lower half of the last event-0xac move handlers.
- `battle_moves_b7/`: Heal Bell and Aromatherapy, the last move handlers.
- `battle_core_1/`: core helpers that earlier milestones call.
- `battle_mid_1/`: helpers of the `10880000`-`108a6000` band.
- `battle_core_2/`: more core helpers.
- `battle_low_1/`: helpers of the `10802000`-`10840000` band.
- `battle_mid_2/`: page objects of the `10880000`-`108a6000` band.
- `battle_core_3/`: more core helpers.
- `battle_low_2/`: state hooks of a menu/page state machine.
- `battle_mid_3/`: page-object teardowns and accessors.
- `battle_low_3/`: more page-state-machine hooks.
- `battle_low_4/`: more low-address functions.
- `battle_core_4/`: more core helpers.
- `battle_core_5/`: more core helpers.
- `battle_low_5/`: command-table handlers.
- `battle_core_6/`: battle screen object methods.
- `battle_mid_4/`: condition cases of a switch in the `10880000`-`108a6000` band.
- `battle_low_6/`: more command-table handlers.
- `battle_core_7/`: more frontier helpers.
- `battle_low_7/`: more command-table handlers.
- `battle_mid_5/`: script-command handlers.
- `battle_core_8/`: more frontier helpers.
- `battle_high_1/`: 35 object methods above `108a6000`: set-up and tear-down, virtual queries, forwarders, a ring-buffer search and a slot-table update
- `battle_mid_6/`: 21 more script-command handlers of the family battle_mid_5 started
- `battle_low_8/`: 26 more command-table handlers: battler, context and stepped message commands
- `battle_core_9/`: 20 jump-table dispatchers and record helpers that earlier milestones call

Run all host tests with a C11 compiler and Make:

```sh
make test
```

Each subdirectory documents its behavior and build instructions. Tests use
synthetic memory and records. The eight-module integration fixture uses the
reconstructed HP/stat and level routines. A new state-initialization/refresh
fixture also runs the reconstructed move-insertion and maximum-PP services.
The learnset fixture adds reconstructed selection, access and caching to that
state path. The name fixture adds reconstructed name building and storage,
using a text-resource callback. Wider game-state setup, real personal
resources and underlying archive I/O/resource initialization remain stand-ins in those
fixtures. The move-resource fixture connects its reconstructed selector/cache
to maximum PP. The message-resource fixture connects reconstructed loading and
decoding to the name builder. The personal-data fixture connects record/field
services to learnset form selection. The growth fixture connects the
reconstructed selector/cache to level resolution, and the archive fixture runs
it through reconstructed member reads; older state fixtures retain their callbacks.
This bundle does not run a Pokémon battle
or provide a playable PC game. These are analyst-authored reconstructions,
not recovered original source or builds that match the original machine code.

The next targets are the archive object constructors and the configuration
table. Details, assembly evidence, and limitations
are in [Battle frontier helpers, batch 9](battle_core_9/README.md),
[Battle low-address command handlers, batch 8 (10802000-10840000)](battle_low_8/README.md),
[Battle mid-band script-command handlers, batch 6](battle_mid_6/README.md),
[Battle high-address functions, batch 1 (108a6000 and up)](battle_high_1/README.md),
[the eighth core milestone](battle_core_8/README.md),
[the fifth mid-band milestone](battle_mid_5/README.md),
[the seventh low-band milestone](battle_low_7/README.md),
[the seventh core milestone](battle_core_7/README.md),
[the sixth low-band milestone](battle_low_6/README.md),
[the fourth mid-band milestone](battle_mid_4/README.md),
[the sixth core milestone](battle_core_6/README.md),
[the fifth low-band milestone](battle_low_5/README.md),
[the fifth core-helper milestone](battle_core_5/README.md),
[the fourth core-helper milestone](battle_core_4/README.md),
[the fourth low-band milestone](battle_low_4/README.md),
[the third low-band milestone](battle_low_3/README.md),
[the third core-helper milestone](battle_core_3/README.md),
[the second low-band milestone](battle_low_2/README.md),
[the third mid-band milestone](battle_mid_3/README.md),
[the second core-helper milestone](battle_core_2/README.md),
[the first low-band milestone](battle_low_1/README.md),
[the second mid-band milestone](battle_mid_2/README.md),
[the first mid-band milestone](battle_mid_1/README.md),
[the first core-helper milestone](battle_core_1/README.md),
[the nineteenth move-handler milestone](battle_moves_19/README.md),
[the last move-handler milestone](battle_moves_b7/README.md),
[the sixth high-event move-handler milestone](battle_moves_b6/README.md),
[the move-table function milestone](battle_tables_2/README.md),
[the eighteenth move-handler milestone](battle_moves_18/README.md),
[the fifth high-event move-handler milestone](battle_moves_b5/README.md),
[the seventeenth move-handler milestone](battle_moves_17/README.md),
[the table-function milestone](battle_tables_1/README.md),
[the fourth high-event move-handler milestone](battle_moves_b4/README.md),
[the sixteenth move-handler milestone](battle_moves_16/README.md),
[the third high-event move-handler milestone](battle_moves_b3/README.md),
[the position-effect handler milestone](battle_fields_2/README.md),
[the fifteenth move-handler milestone](battle_moves_15/README.md),
[the second high-event move-handler milestone](battle_moves_b2/README.md),
[the side-effect handler milestone](battle_fields_1/README.md),
[the last item-handler milestone](battle_items_13/README.md),
[the twelfth item-handler milestone](battle_items_12/README.md),
[the fourteenth move-handler milestone](battle_moves_14/README.md),
[the first high-event move-handler milestone](battle_moves_b1/README.md),
[the eleventh item-handler milestone](battle_items_11/README.md),
[the thirteenth move-handler milestone](battle_moves_13/README.md),
[the thirteenth ability-handler milestone](battle_abilities_13/README.md),
[the tenth item-handler milestone](battle_items_10/README.md),
[the twelfth move-handler milestone](battle_moves_12/README.md),
[the twelfth ability-handler milestone](battle_abilities_12/README.md),
[the ninth item-handler milestone](battle_items_9/README.md),
[the eleventh move-handler milestone](battle_moves_11/README.md),
[the field-handler milestone](battle_abilities_11/README.md),
[the eighth item-handler milestone](battle_items_8/README.md),
[the tenth move-handler milestone](battle_moves_10/README.md),
[the tenth ability-handler milestone](battle_abilities_10/README.md),
[the seventh item-handler milestone](battle_items_7/README.md),
[the ninth move-handler milestone](battle_moves_9/README.md),
[the ninth ability-handler milestone](battle_abilities_9/README.md),
[the sixth item-handler milestone](battle_items_6/README.md),
[the eighth move-handler milestone](battle_moves_8/README.md),
[the eighth ability-handler milestone](battle_abilities_8/README.md),
[the fifth item-handler milestone](battle_items_5/README.md),
[the seventh move-handler milestone](battle_moves_7/README.md),
[the seventh ability-handler milestone](battle_abilities_7/README.md),
[the fourth item-handler milestone](battle_items_4/README.md),
[the sixth move-handler milestone](battle_moves_6/README.md),
[the sixth ability-handler milestone](battle_abilities_6/README.md),
[the third item-handler milestone](battle_items_3/README.md),
[the fifth move-handler milestone](battle_moves_5/README.md),
[the fifth ability-handler milestone](battle_abilities_5/README.md),
[the fourth move-handler milestone](battle_moves_4/README.md),
[the fourth ability-handler milestone](battle_abilities_4/README.md),
[the second item-handler milestone](battle_items_2/README.md),
[the third move-handler milestone](battle_moves_3/README.md),
[the third ability-handler milestone](battle_abilities_3/README.md),
[the second move-handler milestone](battle_moves_2/README.md),
[the second ability-handler milestone](battle_abilities_2/README.md),
[the battle status-applier milestone](battle_conditions/README.md),
[the battle item-handler milestone](battle_items_1/README.md),
[the battle move-handler milestone](battle_moves_1/README.md),
[the battle ability-handler milestone](battle_abilities_1/README.md),
[the battle battler-service milestone](battle_services/README.md),
[the battle message-routine milestone](battle_message/README.md),
[the battle command-writer milestone](battle_command/README.md),
[the battle cure-routine milestone](battle_cures/README.md),
[the battle restore-routine milestone](battle_restores/README.md),
[the battle change-routine milestone](battle_changes/README.md),
[the battle outcome-routine milestone](battle_outcomes/README.md),
[the battle effect-routine milestone](battle_effects/README.md),
[the battle kind-routine milestone](battle_kinds/README.md),
[the battle action-processor milestone](battle_process/README.md),
[the battle action-service milestone](battle_action/README.md),
[the battle insight milestone](battle_insight/README.md),
[the battle switch-in milestone](battle_switchin/README.md),
[the battle status-prevention milestone](battle_status/README.md),
[the battle stat-stage milestone](battle_stage/README.md),
[the battle immunity milestone](battle_immunity/README.md),
[the battle type-change milestone](battle_typechange/README.md),
[the battle damage-modifier milestone](battle_modifier/README.md),
[the battle move-power milestone](battle_power/README.md),
[the battle ability-handler milestone](battle_ability/README.md),
[the battle handler-registration milestone](battle_handler/README.md),
[the battle event-system milestone](battle_event/README.md),
[the battle type-matchup milestone](battle_matchup/README.md),
[the battle type-effectiveness milestone](battle_types/README.md),
[the battle attack/defense milestone](battle_stats/README.md),
[the battle-damage milestone](battle_damage/README.md),
[the message-construction milestone](message_construction/README.md),
[the resource milestone](pokemon_resources/README.md),
[the archive-index milestone](archive_index/README.md),
[the archive milestone](archive_io/README.md),
[the growth-resource milestone](pokemon_growth/README.md),
[the personal-data milestone](pokemon_personal/README.md),
[the message-resource milestone](message_resources/README.md),
[the move-resource milestone](pokemon_move_resource/README.md),
[the name milestone](pokemon_names/README.md),
[the learnset milestone](pokemon_learnset/README.md),
[the move milestone](pokemon_moves/README.md),
[the stats milestone](pokemon_stats/README.md),
[the state milestone](pokemon_state/README.md), and the earlier directories.
A separate [native viewer](../native/README.md) now runs a walkable field and
wild battles, using reconstructed stats, level, learnset access, move insertion,
maximum-PP, name-copy/writing and storage routines.
Game runtime, map/collision, interactive battle, and save/load work is
tracked in the
[first playable slice](../docs/PLAYABLE_SLICE.md).
