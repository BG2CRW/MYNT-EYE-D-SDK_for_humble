#!/usr/bin/env bash
# Quick check: V4L2 nodes + native get_depth sample.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export LD_LIBRARY_PATH="${ROOT}/_install/lib:${ROOT}/_install/lib/3rdparty:${LD_LIBRARY_PATH:-}"

echo "=== Kernel ==="
uname -r

echo
echo "=== V4L2 devices ==="
v4l2-ctl --list-devices 2>/dev/null || true

echo
echo "=== get_depth (10s timeout) ==="
timeout 10 "${ROOT}/samples/_output/bin/get_depth" 2>&1 | tail -20
