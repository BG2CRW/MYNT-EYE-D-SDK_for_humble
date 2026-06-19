#!/usr/bin/env bash
# Patch libeSPDI to scan /dev/video0..120 instead of /dev/video0..5.
# Required on Linux >= 4.16 when MYNT EYE nodes are not at low indices.
# See: https://github.com/slightech/MYNT-EYE-D-SDK/issues/13
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
LIB="${1:-${ROOT}/_install/lib/3rdparty/libeSPDI.so.3.1.4.1}"

if [[ ! -f "${LIB}" ]]; then
  echo "libeSPDI not found: ${LIB}" >&2
  echo "Build SDK first: make init && make install_local" >&2
  exit 1
fi

backup="${LIB}.bak.$(date +%Y%m%d%H%M%S)"
cp "${LIB}" "${backup}"
echo "Backup: ${backup}"

# 0x05 -> 0x79 (scan up to /dev/video120)
printf '\x79' | dd of="${LIB}" bs=1 seek=71282 count=1 conv=notrunc status=none
printf '\x79' | dd of="${LIB}" bs=1 seek=72000 count=1 conv=notrunc status=none

echo "Patched ${LIB}"
echo "Re-test depth:"
echo "  export LD_LIBRARY_PATH=${ROOT}/_install/lib:${ROOT}/_install/lib/3rdparty:\$LD_LIBRARY_PATH"
echo "  ${ROOT}/samples/_output/bin/get_depth"
