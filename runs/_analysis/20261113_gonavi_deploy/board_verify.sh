#!/bin/bash
# Usage: INSIDE the ros2-humble container on the board:   bash /home/cat/ros2_ws/gonavi/tools/board_verify.sh
# Starts NOTHING and sends nothing to the dog. Checks that the board side still hangs together after files were moved
# (2026-11-09: the dependency folders now live in go2_v3/board_deps/): folders, the dog's DDS config, python imports, the
# start-up check of the launch, and the unit tests when pytest exists. Prints PASS / FAIL per line and a count at the end.
set +u
set -o pipefail
WS=/home/cat/ros2_ws/gonavi
fail=0
ok()   { echo "PASS  $1"; }
bad()  { echo "FAIL  $1"; fail=$((fail + 1)); }
chk()  { if eval "$2" > /dev/null 2>&1; then ok "$1"; else bad "$1"; fi; }

source $WS/go2_env_board.sh
cd $WS || exit 1

echo "== 1 folders"
for d in wheels debs cdds_home pylibs_arm64 dog_dds; do chk "board_deps/$d exists" "[ -d $WS/board_deps/$d ]"; done
chk "dog_dds is mode 700 (credentials)" "[ \"\$(stat -c %a $WS/board_deps/dog_dds)\" = 700 ]"
chk "dog_dds has the DDS config" "[ -f $WS/board_deps/dog_dds/cyclonedds_noshm.xml ]"
chk "cdds_home links resolve" "[ -d $WS/board_deps/cdds_home/include ] && [ -d $WS/board_deps/cdds_home/lib ]"

echo "== 2 environment"
chk "GO2_DDS_CONFIG points into board_deps/dog_dds" "[ \"\$GO2_DDS_CONFIG\" = $WS/board_deps/dog_dds/cyclonedds_noshm.xml ]"
chk "PYTHONPATH has board_deps/pylibs_arm64" "echo \$PYTHONPATH | grep -q $WS/board_deps/pylibs_arm64"
chk "ROS_DOMAIN_ID=24, rmw_fastrtps_cpp" "[ \"\$ROS_DOMAIN_ID\" = 24 ] && [ \"\$RMW_IMPLEMENTATION\" = rmw_fastrtps_cpp ]"

echo "== 3 python imports"
chk "cyclonedds" "python3 -c 'import cyclonedds'"
chk "unitree_sdk2py" "python3 -c 'import unitree_sdk2py.core.channel'"
chk "numpy" "python3 -c 'import numpy'"
chk "go2_dev (dev_bridge, lowstate_reader, lowstate_link, proc_stats)" "python3 -c 'import go2_dev.dev_bridge, go2_dev.lowstate_reader, go2_dev.lowstate_link, go2_dev.proc_stats'"
chk "go2_web.web_server, go2_bringup.run_dir" "python3 -c 'import go2_web.web_server, go2_bringup.run_dir'"
chk "dds_config builds the dog's config for eth1" "python3 -c \"from go2_dev import dds_config; dds_config.build_config('\$GO2_DDS_CONFIG', 'eth1')\""

echo "== 4 launch start-up check (no node is started)"
map=$(for d in $WS/maps/*/; do [ -f "$d/map.yaml" ] && basename "$d" && break; done)     # the default my_map_merged is not on the board
out=$(ros2 launch go2_bringup go2.launch.py mode:=check iface:=eth1 ${map:+map:=$map} 2>&1)
launch_status=$?
if [ "$launch_status" -ne 0 ]; then
  bad "launch check exited with status $launch_status"
  printf '%s\n' "$out"
fi
echo "$out" | grep -E "CHECK (OK|FAIL)" | sed -E 's/^\[INFO\] \[launch.user\]: \[run\] //' | cut -c1-200
real=0
while IFS= read -r l; do
  [ -z "$l" ] && continue
  case "$l" in
    *"CHECK FAIL failed="*) continue ;;                                          # the summary line
    *"CHECK FAIL processes"*)                                                    # the web console is the board's UI: expected
      np=$(echo "$l" | grep -o "pid [0-9]*:" | wc -l); nw=$(echo "$l" | grep -o "web_server" | wc -l)
      if [ "$np" -ge 1 ] && [ "$nw" -ge "$np" ]; then echo "NOTE  only the web console is running (expected: it is the board's UI)"; continue; fi ;;
  esac
  real=$((real + 1))
done <<< "$(echo "$out" | grep "CHECK FAIL")"
if [ $real -eq 0 ]; then ok "start-up check has no real failure (map used: ${map:-none})"; else bad "start-up check reports $real failure(s) (see above)"; fi

echo "== 5 unit tests"
if python3 -m pytest --version > /dev/null 2>&1; then
  if ROS_DOMAIN_ID=77 python3 -m pytest -q src/go2_dev/test src/go2_common/test src/go2_bringup/test src/go2_web/test 2>&1 | tail -3; then
    ok "unit tests"
  else
    bad "unit tests (see pytest output above)"
  fi
else
  echo "SKIP  pytest is not installed on the board (the desk runs the tests)"
fi

echo
if [ $fail -eq 0 ]; then echo "ALL CHECKS PASSED"; else echo "$fail CHECK(S) FAILED"; fi
exit $fail
