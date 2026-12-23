#!/usr/bin/env bash
# Re-verify milestone directories before integrating them (run inside WSL).
#
#   bash scripts/check_milestones.sh battle_low_5 battle_core_6 ...
#
# For each: a clean build and test, an ASan/UBSan build and test, the live-REA
# byte verifier, the binding check against its record, line endings, no
# build/ or __pycache__ in SHA256SUMS, and sha256sum -c. Exits non-zero if
# any check fails.
set -uo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
cd "$root"
fail=0
for d in "$@"; do
  m="reconstructed/$d"
  echo "== $d"
  make -s -C "$m" clean >/dev/null 2>&1
  make -s -C "$m" test 2>&1 | tail -1 || fail=1
  src=$(sed -n 's/^SOURCES = //p' "$m/Makefile")
  if (cd "$m" && cc -std=c11 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all $src "test_$d.c" -o "/tmp/san_$d" 2>&1 | head -3 && "/tmp/san_$d" | tail -1); then :; else echo "sanitizer build or run FAILED"; fail=1; fi
  python3 -I "$m/reproduction/verify_rea.py" || { echo "verify_rea FAILED"; fail=1; }
  if python3 -I "$m/reproduction/check_bindings.py" | python3 -c "import json,sys;assert json.load(sys.stdin)==json.load(open('$m/reproduction/record-comparison.json'))"; then echo "bindings match record"; else echo "bindings FAILED"; fail=1; fi
  rm -rf "$m/build"
  if grep -qE '(^| )(build/|.*__pycache__)' "$m/SHA256SUMS"; then echo "SHA256SUMS lists build/ or __pycache__"; fail=1; fi
  if grep -rlI $'\r' "$m" >/dev/null 2>&1; then echo "CR line endings in: $(grep -rlI $'\r' "$m" | head -3)"; fail=1; fi
  bad=$(cd "$m" && sha256sum -c SHA256SUMS 2>&1 | grep -vc ': OK$')
  echo "checksum failures: $bad"; [ "$bad" -eq 0 ] || fail=1
done
[ "$fail" -eq 0 ] && echo "ALL CHECKS PASSED" || { echo "SOME CHECKS FAILED"; exit 1; }
