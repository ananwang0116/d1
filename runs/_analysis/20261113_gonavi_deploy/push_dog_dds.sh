#!/bin/bash
# 从狗主控读取 DDS 配置和凭据；电脑模式经直连板子的 SSH 发送，local 模式直接写板端。
# 凭据只供本机管道临时中转，退出即删除，不在日志中输出内容。
set -euo pipefail
LOCAL=0
case "${1:-}" in '' ) ;; local|loacl|--local|--loacl) LOCAL=1 ;; *) echo '用法：bash tools/push_dog_dds.sh [local]'; exit 2 ;; esac
DOG=${GO2_DOG_HOST:-root@192.168.12.1}
if [ "$LOCAL" = 1 ]; then DOG=${GO2_DOG_HOST:-root@192.168.123.161}; fi
D=/home/cat/ros2_ws/gonavi/board_deps/dog_dds
if [ "$LOCAL" = 1 ] && [ ! -d /home/cat/ros2_ws/gonavi ]; then echo 'local 必须在板子宿主机运行。'; exit 2; fi
d=$(mktemp -d); chmod 700 "$d"
cleanup() {
  timeout 5s ssh -o ControlPath="$d/cm" -O exit "$DOG" > /dev/null 2>&1 || true
  rm -rf "$d"
}
trap cleanup EXIT
S=(ssh -o ConnectTimeout=10 -o ServerAliveInterval=10 -o ServerAliveCountMax=3 -o ControlMaster=auto -o ControlPath="$d/cm" -o ControlPersist=120 "$DOG")
echo '  正在连接狗主控读取 DDS 配置（这是读取凭据，不是经狗主控跳转到板子）'
"${S[@]}" 'cat /unitree/etc/cyclonedds_noshm.xml' > "$d/cyclonedds_noshm.xml"
grep -q '<Security>' "$d/cyclonedds_noshm.xml" || { echo '狗的 DDS 配置缺少 Security 段，停止复制。'; exit 1; }
python3 - "$d/cyclonedds_noshm.xml" > "$d/files.txt" <<'PY'
import re, sys, xml.etree.ElementTree as ET
for e in ET.parse(sys.argv[1]).getroot().iter():
    t = (e.text or '').strip()
    if t.startswith('file:'):
        p = '/' + t[5:].lstrip('/')
        if not re.fullmatch(r'/(unitree|root)/[A-Za-z0-9_./-]+', p) or '..' in p:
            sys.exit('凭据路径不符合安全规则，停止复制。')
        print(p)
PY
while read -r p; do
  "${S[@]}" "cat '$p'" < /dev/null > "$d/$(basename "$p")"
  [ -s "$d/$(basename "$p")" ] || { echo '所需凭据文件缺失或为空，停止复制。'; exit 1; }
done < "$d/files.txt"
rm -f "$d/files.txt"
if [ "$LOCAL" = 1 ]; then
  umask 077
  mkdir -p "$D"
  chmod 700 "$D"
  cp "$d"/cyclonedds_noshm.xml "$D/"
  # 只复制普通文件，排除 SSH 控制连接的 socket。
  for f in "$d"/*; do [ -f "$f" ] && cp "$f" "$D/"; done
  chmod 600 "$D"/*
else
  TO_BOARD=(ssh -o ProxyJump=none -o ProxyCommand=none -o ConnectTimeout=10 -o ServerAliveInterval=10 -o ServerAliveCountMax=3)
  if [ -n "${GO2_BOARD_SOCK:-}" ]; then TO_BOARD+=(-o ControlPath="$GO2_BOARD_SOCK"); fi
  TO_BOARD+=(cat@192.168.123.18)
  (cd "$d" && tar czf - --exclude=cm .) | "${TO_BOARD[@]}" \
    'DOG=${GO2_DOG_HOST:-root@192.168.12.1}
if [ "$LOCAL" = 1 ]; then DOG=${GO2_DOG_HOST:-root@192.168.123.161}; fi
D=/home/cat/ros2_ws/gonavi/board_deps/dog_dds; umask 077; mkdir -p "$D" && chmod 700 "$D" && tar xzf - -C "$D" && chmod 600 "$D"/*'
fi
echo '  狗的 DDS 配置和凭据已更新到板端受限目录。'
