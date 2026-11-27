#!/usr/bin/env bash
# One entry from PC or board; Ctrl+C closes only this session's processes.
set -eo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)"
local_mode=0
bag="light"
while [[ $# -gt 0 ]]; do
  case "$1" in
    local|--local) local_mode=1 ;;
    diagnostic) bag="diagnostic" ;;
    *) echo '用法：bash tools/board_up.sh [local] [diagnostic]' >&2; exit 2 ;;
  esac
  shift
done
if [[ "$root" == /home/robot/wganavi && "$(uname -m)" == aarch64 ]]; then
  local_mode=1
fi
if [[ $local_mode -eq 0 ]]; then
  command -v ssh >/dev/null || { echo '电脑缺少 ssh。' >&2; exit 1; }
  if command -v iwgetid >/dev/null; then
    robot_ap="$(iwgetid -r 2>/dev/null || true)"
    if [[ "$robot_ap" == XG2WIFI_* && "$robot_ap" != XG2WIFI_C40158 && "$robot_ap" != XG2WIFI_C60120 && "$robot_ap" != XG2WIFI_C40386 ]]; then
      echo "当前连接 $robot_ap；未登记该机器狗，拒绝连接相同 IP。" >&2
      exit 2
    fi
  fi
  ssh_options=(-tt -o ConnectTimeout=8 -o ServerAliveInterval=3 -o ServerAliveCountMax=3)
  if command -v nmcli >/dev/null && command -v socat >/dev/null &&
     nmcli -t -f DEVICE,STATE,CONNECTION device status | grep -Eq '^wlp4s0:connected:XG2WIFI_C(40158|60120|40386)$'; then
    ssh_options+=(-o 'ProxyCommand=socat - TCP:192.168.168.100:22,bindtodevice=wlp4s0,connect-timeout=5')
  fi
  ssh_options+=(-o ExitOnForwardFailure=yes -L 127.0.0.1:10086:127.0.0.1:10086)
  echo '连接板子并打开 Web 通道：http://127.0.0.1:10086；保持此终端开启，Ctrl+C 全部退出。'
  remote_args="local"
  [[ "$bag" == diagnostic ]] && remote_args="local diagnostic"
  # remote_args is restricted to literal 'local' or 'local diagnostic'.
  exec ssh "${ssh_options[@]}" robot@192.168.168.100 "exec bash /home/robot/wganavi/tools/board_up.sh $remote_args"
fi
self_width=0.0
if [[ -r /etc/machine-id && "$(</etc/machine-id)" == 5dbfb12414a3456d9014d88183e338b1 ]]; then
  self_width=0.6
fi
export WGANAVI_BAG="$bag" WGANAVI_SELF_FILTER_WIDTH="$self_width"
source "$root/tools/go2_env.sh"
[[ -r "$root/install/setup.bash" ]] || { echo '尚未构建自己的工作空间 install/setup.bash。' >&2; exit 1; }
if [[ -r "$root/runs/build_20261116/install/setup.bash" ]]; then
  source "$root/runs/build_20261116/install/setup.bash"
fi
source "$root/install/local_setup.bash"
exec /usr/bin/python3 "$root/tools/web_session.py"
