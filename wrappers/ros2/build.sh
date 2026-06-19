#!/usr/bin/env bash
set -eo pipefail

SDK_DIR="$(cd "$(dirname "$0")/../.." && pwd)"

if [ -f /opt/ros/humble/setup.bash ]; then
  # ROS setup.bash references optional vars (e.g. AMENT_TRACE_SETUP_FILES)
  set +u
  # shellcheck disable=SC1091
  source /opt/ros/humble/setup.bash
  set -u
else
  echo "ROS2 Humble not found. Install: sudo apt install ros-humble-desktop"
  exit 1
fi

set -u

# Avoid Anaconda lib conflicts with ROS2 (spdlog/curl)
unset LD_LIBRARY_PATH
unset CONDA_PREFIX CONDA_DEFAULT_ENV

cd "$(dirname "$0")"
colcon build --cmake-args \
  -DCMAKE_PREFIX_PATH="${SDK_DIR}/_install/lib/cmake" \
  -DCMAKE_IGNORE_PATH="${HOME}/anaconda3"

echo ""
echo "Build complete. Source the workspace:"
echo "  source ${SDK_DIR}/wrappers/ros2/install/setup.bash"
echo "  export LD_LIBRARY_PATH=${SDK_DIR}/_install/lib:${SDK_DIR}/_install/lib/3rdparty:\$LD_LIBRARY_PATH"
