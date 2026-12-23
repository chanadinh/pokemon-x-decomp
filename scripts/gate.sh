#!/usr/bin/env bash
# Pre-push gate (run inside WSL).
#
#   bash scripts/gate.sh battle_low_8 battle_mid_6 ...   # incremental: new milestones only
#   FULL=1 bash scripts/gate.sh                          # the full sweep (scripts/sweep_gate.sh)
#
# Incremental mode is enough when the only tracked changes are the shared docs,
# reconstructed/Makefile and scripts/sweep.sh: committed milestones cannot then have
# changed, and their checksums are still verified. It fully re-checks each new
# milestone (build, sanitizers, live-REA bytes, bindings, line endings, sums), checks
# for overlap, verifies every milestone's SHA256SUMS, and dry-runs the aggregate
# Makefile. If any committed milestone file is modified, it falls back to FULL.
# Run FULL periodically (scripts/integrate.py says when) and before releases.
set -uo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
cd "$root"
if [[ "${FULL:-0}" == 1 ]]; then
  bash scripts/sweep_gate.sh || exit 1
  echo 0 > outputs/integrate-state.txt   # integrate.py counts incremental gates from here
  echo "GATE PASSED (full)"; exit 0
fi
[[ $# -gt 0 ]] || { echo "name the new milestone directories, or set FULL=1" >&2; exit 2; }

allowed='^(README\.md|ROADMAP\.md|docs/[^/]+\.md|reconstructed/README\.md|reconstructed/Makefile|scripts/[^/]+)$'
changed=$(git diff --name-only HEAD; git diff --name-only --cached HEAD)
other=$(printf '%s\n' "$changed" | sed '/^$/d' | sort -u | grep -vE "$allowed" || true)
if [[ -n "$other" ]]; then
  echo "tracked files outside the docs/scripts set changed; running the full sweep:"
  printf '  %s\n' $other
  exec bash scripts/sweep_gate.sh
fi

fail=0
bash scripts/check_milestones.sh "$@" || fail=1
python3 -I scripts/check_overlap.py "$@" || fail=1
ok=0; bad=0
for d in reconstructed/*/; do
  [ -f "$d/SHA256SUMS" ] || continue
  if (cd "$d" && sha256sum -c --quiet SHA256SUMS >/dev/null 2>&1); then ok=$((ok+1)); else bad=$((bad+1)); echo "BAD checksums: $d"; fi
done
echo "checksums: $ok milestone dirs ok, $bad bad"; [ "$bad" -eq 0 ] || fail=1
make -n -C reconstructed test >/dev/null 2>&1 || { echo "aggregate Makefile does not parse"; fail=1; }
for d in "$@"; do grep -q "reconstructed/$d/reproduction/verify_rea.py" scripts/sweep.sh || { echo "$d missing from scripts/sweep.sh"; fail=1; }; done
[ "$fail" -eq 0 ] && echo "GATE PASSED (incremental)" || { echo "GATE FAILED"; exit 1; }
