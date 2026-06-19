#!/usr/bin/env bash
# Source this before any `ros2` CLI command when Isaac Sim / Conda pollute LD_LIBRARY_PATH.
#
# Usage:
#   source /path/to/MYNT-EYE-D-SDK/wrappers/ros2/ros2_env.sh

_sdk_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"

_ros2_clean_ld_library_path() {
  local cleaned=()
  local entry
  IFS=':' read -r -a _ld_parts <<< "${LD_LIBRARY_PATH:-}"
  for entry in "${_ld_parts[@]}"; do
    [[ -z "${entry}" ]] && continue
    case "${entry}" in
      *isaacsim.ros2.bridge*|*isaacsim*|*anaconda*|*miniconda*|*/conda/*)
        continue
        ;;
    esac
    cleaned+=("${entry}")
  done

  local merged=()
  local sub
  for sub in \
      "/opt/ros/humble/lib" \
      "${_sdk_root}/_install/lib" \
      "${_sdk_root}/_install/lib/3rdparty"; do
    [[ -d "${sub}" ]] && merged+=("${sub}")
  done
  for entry in "${cleaned[@]}"; do
    [[ " ${merged[*]} " == *" ${entry} "* ]] && continue
    merged+=("${entry}")
  done

  export LD_LIBRARY_PATH
  LD_LIBRARY_PATH="$(IFS=':'; echo "${merged[*]}")"
}

_ros2_clean_ld_library_path

if [[ -f /opt/ros/humble/setup.bash ]]; then
  # setup.bash uses unset -u; avoid failures from optional ROS vars.
  set +u
  # shellcheck disable=SC1091
  source /opt/ros/humble/setup.bash
  set -u 2>/dev/null || true
fi

if [[ -f "${_sdk_root}/wrappers/ros2/install/setup.bash" ]]; then
  set +u
  # shellcheck disable=SC1091
  source "${_sdk_root}/wrappers/ros2/install/setup.bash"
  set -u 2>/dev/null || true
fi

export MYNTEYE_SDK_ROOT="${_sdk_root}"
