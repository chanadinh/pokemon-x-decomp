#!/usr/bin/env bash
# Run scripts/sweep.sh and fail if any check in it failed (run inside WSL).
# sweep.sh itself keeps going after a failure, so its exit status alone is not
# enough; this also scans its output for failure markers. Use before a push.
set -uo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
cd "$root"
log=$(mktemp)
bash scripts/sweep.sh > "$log" 2>&1
status=$?
grep -E "checksums ok" "$log" | tail -1
pattern='Traceback|AssertionError|Error:|error:|FAIL|BAD |not ok|Expecting value'
bad=$(grep -cE "$pattern" "$log")
echo "sweep exit $status, failure lines: $bad"
if [ "$status" -ne 0 ] || [ "$bad" -ne 0 ]; then
  grep -nE -B3 "$pattern" "$log" | head -40
  rm -f "$log"; exit 1
fi
rm -f "$log"
