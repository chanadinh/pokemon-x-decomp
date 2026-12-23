#!/usr/bin/env bash
# Start a warm REA daemon session for the DllBattle carrier (run inside WSL).
#
#   bash scripts/rea_session.sh N        # session outputs/rea-battle-N, queue outputs/rea-queue-N
#
# Restart into a new N each time: the daemon numbers its calls from 001.
# The JDK sits on the Windows mount, so a cold `java -version` can exceed the
# provider's start-up probe deadline; it is warmed first. The open_binary job
# is queued before the daemon starts; the first query of a session waits for
# whole-image analysis (about ten minutes).
set -euo pipefail
n=${1:?session number}
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
# TARGET=battle (default) serves the DllBattle carrier; TARGET=main serves the main
# executable (sessions outputs/rea-main-N, queues outputs/rea-main-queue-N).
target_kind=${TARGET:-battle}
case "$target_kind" in
  battle) session="$root/outputs/rea-battle-$n"; queue="$root/outputs/rea-queue-$n" ;;
  main)   session="$root/outputs/rea-main-$n";   queue="$root/outputs/rea-main-queue-$n" ;;
  *) echo "TARGET must be battle or main" >&2; exit 2 ;;
esac
# RESUME=1 restarts a daemon into an existing session (after a crash), continuing its
# numbering so workers already pointed at it keep working; otherwise N must be new.
if [[ -e "$session" && "${RESUME:-0}" != 1 ]]; then echo "$session already exists; pick a new N or set RESUME=1" >&2; exit 2; fi
mkdir -p "$queue"
if [[ -z "${REA_NODE:-}" ]]; then
    for candidate in "$HOME"/.vscode-server/bin/*/node; do
        [[ -x "$candidate" ]] && REA_NODE=$candidate
    done
fi
export REA_NODE=${REA_NODE:?set REA_NODE to a Node.js binary}
# The analysis snapshot's profile records the seed file; without it the snapshot is
# refused as a profile mismatch and analysis restarts from scratch.
base=/mnt/d/projects/pokemon-x-decomp-local/outputs
if [[ "$target_kind" == main ]]; then
  export REA_GHIDRA_SEED_FILE=${REA_GHIDRA_SEED_FILE:-$base/rea-live/seeds.tsv}
  target="$base/rea-live/pokemon-x-main.elf"
  snapshot="$base/rea-messages-init/analysis-snapshot.json"
else
  export REA_GHIDRA_SEED_FILE=${REA_GHIDRA_SEED_FILE:-$base/rea-battle-target/seeds.tsv}
  target="$base/rea-battle-target/pokemon-x-dllbattle-dllbackground.elf"
  snapshot="$base/rea-battle/analysis-snapshot.json"
fi
# Prefer the copies on WSL's own filesystem (scripts/install_native_tools.sh): same
# versions, much faster to read than /mnt/d. run_rea_mcp.sh honours these variables.
native=${REA_TOOLS:-"$HOME/rea-tools"}
if [[ -f "$native/jdk-21.0.13+9/.copied" && -f "$native/ghidra_12.1.4_PUBLIC/.copied" ]]; then
    export JAVA_HOME=${JAVA_HOME:-"$native/jdk-21.0.13+9"}
    export GHIDRA_INSTALL_DIR=${GHIDRA_INSTALL_DIR:-"$native/ghidra_12.1.4_PUBLIC"}
    echo "using native tools in $native"
fi
java_bin=${JAVA_HOME:-"$root/tools/jdk-21.0.13+9"}/bin/java
for i in 1 2; do "$java_bin" -version >/dev/null 2>&1 || true; done
printf '{"name":"open_binary","arguments":{"path":"%s","provider_id":"ghidra","snapshot_path":"%s"}}\n' \
    "$target" "$snapshot" > "$queue/.0.tmp" && mv "$queue/.0.tmp" "$queue/0.json"
echo "REA_QUEUE=$queue"
echo "REA_SESSION=$session"
exec python3 -I "$root/scripts/rea_daemon.py" "$session" "$queue"
