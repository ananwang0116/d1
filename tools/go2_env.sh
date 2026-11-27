#!/usr/bin/env bash
# source this on the Orin NX board. It does not connect or start a robot.
if [[ ${BASH_SOURCE[0]} == "$0" ]]; then
  echo '请使用 source tools/go2_env.sh' >&2
  exit 2
fi
_wganavi_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)"
if [[ ! -r /opt/ros/humble/setup.bash || ! -f /opt/ros/humble/lib/librmw_zenoh_cpp.so ]]; then
  echo '缺少 ROS 2 Humble 或 Zenoh RMW；环境未加载。' >&2
  unset _wganavi_root
  return 1
fi
# Isolate from inherited Python/ROS overlays (the caller should use a fresh shell).
unset PYTHONHOME PYTHONPATH CONDA_PREFIX CONDA_DEFAULT_ENV AMENT_PREFIX_PATH COLCON_PREFIX_PATH CMAKE_PREFIX_PATH
source /opt/ros/humble/setup.bash || return 1
export PATH="/usr/bin:/bin:$PATH"
export ROS_DOMAIN_ID=24 RMW_IMPLEMENTATION=rmw_zenoh_cpp ROS_LOCALHOST_ONLY=0
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 NUMEXPR_NUM_THREADS=1
export WGANAVI_WS="$_wganavi_root"
unset _wganavi_root

# C60120 has a user-site NumPy incompatible with the system SciPy.
if [[ -r /etc/machine-id && "$(</etc/machine-id)" == 5dbfb12414a3456d9014d88183e338b1 ]]; then
  export PYTHONNOUSERSITE=1
fi
