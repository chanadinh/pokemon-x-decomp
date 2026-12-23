#!/usr/bin/env bash
# Verify every milestone's SHA256SUMS against a clean export of HEAD (run inside
# WSL). Catches files whose working copy differs from what git stores, such as
# CRLF endings hashed before git normalised them. Use after committing, before
# pushing.
set -euo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
cd "$root"
tmp=$(mktemp -d)
git archive HEAD reconstructed | tar -x -C "$tmp"
ok=0; bad=0
for d in "$tmp"/reconstructed/*/; do
  [ -f "$d/SHA256SUMS" ] || continue
  if (cd "$d" && sha256sum -c --quiet SHA256SUMS >/dev/null 2>&1); then ok=$((ok+1)); else
    bad=$((bad+1)); echo "BAD $(basename "$d")"; (cd "$d" && sha256sum -c SHA256SUMS 2>&1 | grep -v ': OK$' | head -3); fi
done
echo "clean export: $ok dirs ok, $bad bad"
rm -rf "$tmp"
[ "$bad" -eq 0 ]
