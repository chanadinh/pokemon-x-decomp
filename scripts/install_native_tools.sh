#!/usr/bin/env bash
# Copy the pinned Ghidra and JDK from tools/ onto WSL's own Linux filesystem (run inside WSL).
#
#   bash scripts/install_native_tools.sh            # into ~/rea-tools
#
# Reading Ghidra and the JDK through /mnt/d is slow enough that REA's Java start-up
# probe can time out, and whole-image analysis is slower. scripts/rea_session.sh uses
# these copies when they exist. The versions are unchanged (Ghidra 12.1.4, JDK
# 21.0.13+9), so the saved analysis snapshot still applies. The copy is verified
# against the originals file by file.
set -euo pipefail
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
dest=${REA_TOOLS:-"$HOME/rea-tools"}
mkdir -p "$dest"
for tool in ghidra_12.1.4_PUBLIC jdk-21.0.13+9; do
  if [[ -f "$dest/$tool/.copied" ]]; then echo "$tool already copied"; continue; fi
  echo "copying $tool ..."
  rm -rf "$dest/$tool.partial"
  cp -a "$root/tools/$tool" "$dest/$tool.partial"
  (cd "$root/tools/$tool" && find . -type f -print0 | sort -z | xargs -0 sha256sum) > "$dest/$tool.src.sums"
  (cd "$dest/$tool.partial" && sha256sum -c --quiet "$dest/$tool.src.sums")
  rm -rf "$dest/$tool"
  mv "$dest/$tool.partial" "$dest/$tool"
  touch "$dest/$tool/.copied"
  echo "$tool copied and verified"
done
chmod +x "$dest/jdk-21.0.13+9/bin/"* "$dest/ghidra_12.1.4_PUBLIC/support/"* \
  "$dest/ghidra_12.1.4_PUBLIC/Ghidra/Features/Decompiler/os/linux_x86_64/"* 2>/dev/null || true
echo "native tools in $dest"
