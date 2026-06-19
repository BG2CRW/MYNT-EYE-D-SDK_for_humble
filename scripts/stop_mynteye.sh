#!/usr/bin/env bash
# Stop all MYNT-EYE ROS2 nodes and release /dev/video*.
set -euo pipefail

pkill -f mynteye_wrapper_d_node 2>/dev/null || true
pkill -f "ros2 launch mynteye_wrapper_d" 2>/dev/null || true
sleep 1

if fuser /dev/video0 >/dev/null 2>&1; then
  echo "Warning: /dev/video0 still in use:" >&2
  fuser -v /dev/video0 2>&1 || true
  exit 1
fi

echo "MYNT-EYE nodes stopped. Camera released."
