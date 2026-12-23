# REA MCP in this workspace

REA 6.8.0 now supplies live reverse engineering through its stdio MCP server
and the existing Ghidra 12.1.4/JDK 21 installation. The first completed review
is [move resources](../reconstructed/pokemon_move_resource/README.md), followed
by [message resources](../reconstructed/message_resources/README.md). A local
JSON-RPC client performed MCP initialization, tool discovery, `open_binary`,
function analysis, memory reads, evidence export and snapshot/close operations.
This session did not change global agent configuration.

Install the pinned [official package](https://github.com/morluto/rea) with a
supported Node.js runtime (the verified local runtime is 24.22.1):

```sh
npm install --prefix tools/rea --save-exact --no-fund --no-audit rea-agents@6.8.0
```

The package, lockfile and installed dependencies stay under ignored `tools/`.
[tools/versions.json](../tools/versions.json) records its version/integrity.
The launcher accepts `REA_NODE` for an explicit Node executable; otherwise it
uses `node` on PATH or the local `tools/rea-runtime/bin/node` link.

REA starts a fresh ephemeral Ghidra database and does not attach to the existing
combined project. Prepare an analysis carrier from the original decompressed
code and its matching ExHeader:

```sh
python3 scripts/prepare_rea_target.py \
  --code inputs/pokemon-x-0f6d3e1d66cb/code.bin \
  --exheader inputs/pokemon-x-0f6d3e1d66cb/exheader.bin \
  --output outputs/rea-target-new
```

The output directory must be new. The script verifies the pinned input hashes
and copies each original section into a synthetic ELF32 ARM container at its
ExHeader address and permissions. BSS remains uninitialized. It verifies every
file-backed section byte and writes `target.json` and `seeds.tsv`. The ELF is
analysis input; it is not an original executable format or a native game build.
CRO relocations, CRO modules and initialized game state are absent.

Configure a local stdio MCP client to run the launcher with absolute paths:

```sh
REA_GHIDRA_SEED_FILE="/absolute/workspace/outputs/rea-target-new/seeds.tsv" \
  bash /absolute/workspace/scripts/run_rea_mcp.sh
```

The launcher writes MCP protocol output to stdout. Client calls begin with:

```json
{"name":"open_binary","arguments":{"path":"/absolute/workspace/outputs/rea-target-new/pokemon-x-main.elf","provider_id":"ghidra"}}
{"name":"analyze_function","arguments":{"procedure":"0x00168bbc","detail":"complete"}}
```

The launcher selects `ARM:LE:32:v6/default`; REA's generic raw ARM import selects
v7, so the ELF carrier preserves the established language and separate memory
permissions. The first provider query waits for default whole-image analysis;
the launcher allows 900,000 ms for startup. Allow corresponding time in the
MCP client. Later queries use the open database. Export evidence and call
`close_binary` with a new `snapshot_path` when the investigation is finished.

The initial local run is `outputs/rea-live/`. Its provider doctor check passed,
MCP negotiated `2025-06-18`, and 229 tools were advertised. Its raw requests,
replies, full evidence bundle and provider-neutral snapshot are retained there.
Reviewed core evidence is tracked in the milestone directory, with an executable
verifier. Seeds supply analyst function names and entry assertions. Decompiler
types still require assembly review. This workflow performs static analysis;
it does not run the game or establish running-game equivalence.

The message review is retained separately in `outputs/rea-messages/`. It
reopened the same target/profile with the previous immutable snapshot, then
queried uncached functions and memory through live MCP. Those queries start a
fresh Ghidra Program and whole-image analysis; a provider-neutral snapshot
retains observations rather than the live Ghidra database. Its core evidence
and dependency extracts have their own tracked verifier. All twelve preceding
reconstruction directories retain their recorded hashes.

The personal-data review is in `outputs/rea-personal/`, using the same target,
language/profile and a fresh Program for uncached queries. Its four implemented
routines and original-data validation are recorded in
[pokemon_personal](../reconstructed/pokemon_personal/README.md). The preceding
thirteen reconstruction checkpoints remain unchanged.

The growth-resource review is in `outputs/rea-growth/`, using the same target,
language/profile and seeds. Its first provider query again waited for
whole-image analysis; later queries returned in under a second. Five host
routines and two reviewed helper bodies are recorded in
[pokemon_growth](../reconstructed/pokemon_growth/README.md). The preceding
fourteen reconstruction checkpoints remain unchanged.

The archive review is in `outputs/rea-archive/`. Its first analysis again
waited about 7.5 minutes for whole-image analysis; later queries took under
0.3 seconds. Nine routines and three helper bodies are recorded in
[archive_io](../reconstructed/archive_io/README.md). The preceding fifteen
reconstruction checkpoints remain unchanged.

The archive-index review is in `outputs/rea-archive-init/`. It used `xrefs`
and `procedure_callers` to find the archive initializers. Ghidra had not created
functions at the GARC parser vtable targets, so those methods were decoded with
`inspect_native_instruction` one instruction at a time and retained with live
bytes. See [archive_index](../reconstructed/archive_index/README.md).

The resource-initialization review is in `outputs/rea-resources/`. Cross
references to every resource cell led to `0x00112368`; its constructors,
caches and the non-resident member lookup are recorded in
[pokemon_resources](../reconstructed/pokemon_resources/README.md).

The message-construction review is in `outputs/rea-messages-init/`. Each REA
session starts a fresh, ephemeral Ghidra project and repeats whole-image
analysis (about seven to eight minutes here); later queries take well under a
second. See [message_construction](../reconstructed/message_construction/README.md).

CRO modules use the carrier from `scripts/prepare_rea_module_target.py`: the main
image plus relocated module blocks from `scripts/prepare_cro_analysis.py` at their
synthetic addresses. The battle review is in `outputs/rea-battle/`; its first query
took about 9.4 minutes because more code is analysed. See
[battle_damage](../reconstructed/battle_damage/README.md).

One later session (`outputs/rea-battle-2/`) stayed open across five milestones,
[battle_stats](../reconstructed/battle_stats/README.md),
[battle_types](../reconstructed/battle_types/README.md),
[battle_matchup](../reconstructed/battle_matchup/README.md),
[battle_event](../reconstructed/battle_event/README.md) and
[battle_handler](../reconstructed/battle_handler/README.md), so the whole-image analysis
ran once. Relocated literals and jump-table words are checked against the CRO
relocation records (original word and symbol plus addend).

The ability-handler review ([battle_ability](../reconstructed/battle_ability/README.md)) used a new
session, `outputs/rea-battle-3/`, after the earlier one ended; its first query again
waited for whole-image analysis.

The move-power review ([battle_power](../reconstructed/battle_power/README.md)) used
`outputs/rea-battle-4/`. Where Ghidra created no function, REA's instruction inspection
reports data, so those handlers are listed by a small decoder that the verifier checks
against every REA listing.

The damage-modifier review ([battle_modifier](../reconstructed/battle_modifier/README.md))
continued in the same `outputs/rea-battle-4/` session.

The type-change review ([battle_typechange](../reconstructed/battle_typechange/README.md))
continued in the same session.

The immunity review ([battle_immunity](../reconstructed/battle_immunity/README.md))
continued in the same session.

The stat-stage review ([battle_stage](../reconstructed/battle_stage/README.md))
continued in the same session.

The status-prevention review ([battle_status](../reconstructed/battle_status/README.md))
continued in the same session.

The switch-in review ([battle_switchin](../reconstructed/battle_switchin/README.md))
continued in the same session.

The remaining switch-in handlers ([battle_insight](../reconstructed/battle_insight/README.md))
were reviewed in the same session.

The shared action services ([battle_action](../reconstructed/battle_action/README.md))
were reviewed in the same session.

The action processor ([battle_process](../reconstructed/battle_process/README.md))
was reviewed in the same session.

Three of its kind routines ([battle_kinds](../reconstructed/battle_kinds/README.md))
were reviewed in the same session.

Six more kind routines ([battle_effects](../reconstructed/battle_effects/README.md))
were reviewed in the same session.

Five more kind routines ([battle_outcomes](../reconstructed/battle_outcomes/README.md))
were reviewed in the same session.

Four more kind routines ([battle_changes](../reconstructed/battle_changes/README.md))
were reviewed in the same session.

Four more kind routines ([battle_restores](../reconstructed/battle_restores/README.md))
were reviewed in the same session.

The last five kind routines ([battle_cures](../reconstructed/battle_cures/README.md))
were reviewed in the same session.

The command writer ([battle_command](../reconstructed/battle_command/README.md)) was reviewed in
the same session; its byte reads came from a new session (`outputs/rea-battle-6`) over the same
carrier after the first one ended.

The message routines ([battle_message](../reconstructed/battle_message/README.md)) were reviewed in
`outputs/rea-battle-6`. From this session on, several workers share one warm daemon session
through `scripts/rea_query.py`, which queues jobs and matches each response by tool and arguments.

The battler services ([battle_services](../reconstructed/battle_services/README.md)) were reviewed
through the same shared session.

The first item, move and ability handler batches (`battle_items_1`, `battle_moves_1`,
`battle_abilities_1`) were reviewed by three parallel sessions sharing that daemon session through
`scripts/rea_query.py`, and verified again by the integrating session before they were committed.

The status applier ([battle_conditions](../reconstructed/battle_conditions/README.md)) was reviewed
through the same shared session.

The second move and ability batches (`battle_moves_2`, `battle_abilities_2`) came from the parallel
sessions through the same shared session and were verified again before they were committed.

The next batches (`battle_items_2`, `battle_moves_3`, `battle_abilities_3`) came the same way and were
verified again before they were committed.

The fourth move and ability batches (`battle_moves_4`, `battle_abilities_4`) came the same way and were
verified again before they were committed. After the daemon session in `outputs/rea-battle-6` ended,
later byte reads come from a new session in `outputs/rea-battle-7` over the same carrier.

The next batches (`battle_items_3`, `battle_moves_5`, `battle_abilities_5`) read their bytes through
`outputs/rea-battle-7` (with earlier reads from `outputs/rea-battle-6`) and were verified again before
they were committed.

The next batches (`battle_items_4`, `battle_moves_6`, `battle_abilities_6`) came through
`outputs/rea-battle-7` the same way and were verified again before they were committed. The
`SHA256SUMS` of `battle_moves_2`, `battle_moves_3` and `battle_moves_5` had each listed a gitignored
`__pycache__` file, which a clean checkout lacks; those lines were removed. The `prior_manifest_sha256`
values in later `validation.json` files record those lists as they stood when each was written.

The next batches (`battle_items_5`, `battle_moves_7`, `battle_abilities_7`) came through
`outputs/rea-battle-7` the same way and were verified again before they were committed.

The next batches (`battle_items_6`, `battle_moves_8`, `battle_abilities_8`) came through
`outputs/rea-battle-7` the same way and were verified again before they were committed.

The next batches (`battle_items_7`, `battle_moves_9`, `battle_abilities_9`) came through
`outputs/rea-battle-7` the same way and were verified again before they were committed.

The next batches (`battle_items_8`, `battle_moves_10`, `battle_abilities_10`) came through
`outputs/rea-battle-7` the same way and were verified again before they were committed.

The next batches (`battle_items_9`, `battle_moves_11`, `battle_abilities_11`) came through
`outputs/rea-battle-7` the same way and were verified again before they were committed.

The next batches (`battle_items_10`, `battle_moves_12`, `battle_abilities_12`) were verified again before
they were committed. The daemon session in `outputs/rea-battle-7` ended while they were in progress;
later byte reads come from a new session in `outputs/rea-battle-8` over the same carrier.

The next batches (`battle_items_11`, `battle_moves_13`, `battle_abilities_13`) came through
`outputs/rea-battle-8` the same way and were verified again before they were committed.

The next batches (`battle_items_12`, `battle_moves_14`, `battle_moves_b1`) came through
`outputs/rea-battle-8` the same way and were verified again before they were committed. The
`battle_moves_bN` directories hold move handlers taken from the highest-numbered events downward by
the session that finished the ability table.

`battle_items_13` was verified again before it was committed. After the daemon session in
`outputs/rea-battle-8` ended, later byte reads come from a new session in `outputs/rea-battle-9`.

The next batches (`battle_moves_15`, `battle_moves_b2`, `battle_fields_1`) came through
`outputs/rea-battle-9` (with earlier reads from `outputs/rea-battle-8`) and were verified again before
they were committed.

The next batches (`battle_moves_b3`, `battle_fields_2`) read their bytes through `outputs/rea-battle-10`
(with earlier reads from `outputs/rea-battle-9`) and were verified again before they were committed.
A cold Java probe can exceed the provider's start-up deadline when the JDK on the Windows mount is
not cached; running `java -version` once in WSL before `open_binary` avoids the failure.

`battle_moves_16` came through `outputs/rea-battle-10` the same way and was verified again before it
was committed.

The next batches (`battle_moves_b4`, `battle_tables_1`) came through `outputs/rea-battle-10` the same
way and were verified again before they were committed.

`battle_moves_17` came through `outputs/rea-battle-10` the same way and was verified again before it
was committed.

The next batches (`battle_moves_b5`, `battle_moves_18`) came through `outputs/rea-battle-10` the same
way and were verified again before they were committed.

`battle_tables_2` came through `outputs/rea-battle-10` the same way and was verified again before it
was committed.

`battle_moves_b6` came through `outputs/rea-battle-10` the same way and was verified again before it
was committed.

The last move batches (`battle_moves_19`, `battle_moves_b7`) came through `outputs/rea-battle-10` the same
way and were verified again before they were committed. One word in `battle_moves_b7` (`0x108b8950`,
`ldrb r3,[r0],#0x1`) has no Ghidra listing; its decoding is REA's `inspect_native_instruction` record.

`battle_core_1` came through `outputs/rea-battle-10` the same way and was verified again before it was
committed. Its survey used REA's `list_procedures` (3,529 DllBattle procedures).

`battle_mid_1` came through `outputs/rea-battle-10` the same way and was verified again before it was
committed.

The next batches (`battle_core_2`, `battle_low_1`, `battle_mid_2`) came through `outputs/rea-battle-10`
the same way and were verified again before they were committed.

The next batches (`battle_core_3`, `battle_low_2`, `battle_mid_3`) came through `outputs/rea-battle-10`
the same way and were verified again before they were committed.

The next batches (`battle_low_3`, `battle_low_4`, `battle_core_4`, `battle_core_5`) came through
`outputs/rea-battle-10` and, after that daemon session ended, a new session in `outputs/rea-battle-11`,
and were verified again before they were committed.

`battle_low_5` and `battle_core_6` came through `outputs/rea-battle-11` and were verified again before they
were committed.

The shared-session tooling now lives in the repository, so it no longer depends on a temporary
directory: `bash scripts/rea_session.sh N` (inside WSL) warms the JDK, queues `open_binary` and starts
`scripts/rea_daemon.py` with session `outputs/rea-battle-N` and queue `outputs/rea-queue-N`, which
`scripts/rea_query.py` reads through `$REA_SESSION` and `$REA_QUEUE`. Integration uses
`scripts/check_milestones.sh`, `scripts/check_overlap.py`, `scripts/sweep_gate.sh` (which fails when any
check inside `scripts/sweep.sh` fails), `scripts/clean_export_check.sh` and `scripts/progress.py`.

`bash scripts/install_native_tools.sh` (inside WSL) copies the pinned Ghidra 12.1.4 and JDK 21.0.13+9 to
`~/rea-tools` and verifies each file against `tools/`. `scripts/rea_session.sh` then uses those copies; the
versions are unchanged, so the saved analysis snapshot still applies. Java starts in about 0.05 s there
against 0.7 s warm (and up to tens of seconds cold) through `/mnt/d`, which is what made the provider's
start-up probe time out.

`battle_mid_4` came through `outputs/rea-battle-10` and `outputs/rea-battle-11` and was verified again before
it was committed.

`battle_low_6` and `battle_core_7` were built by Sonnet subagents against `outputs/rea-battle-14` and verified
again before they were committed.

`battle_low_7`, `battle_mid_5` and `battle_core_8` were built by Sonnet subagents against
`outputs/rea-battle-14` and verified again before they were committed.

`battle_high_1` and `battle_mid_6` were verified again with `scripts/gate.sh` before being committed.

`battle_low_8` and `battle_core_9` were verified again with `scripts/gate.sh` before being committed.
