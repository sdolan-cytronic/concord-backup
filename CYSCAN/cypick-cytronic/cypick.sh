#!/usr/bin/env bash
# cypick.sh — start the cypick C++ stack from this repo.
#
# Usage:  ./cypick.sh           # start (kills previous run first)
#         ./cypick.sh stop      # stop a running stack
#         ./cypick.sh status    # show PID + alive state for each node
#
# Logs:   /tmp/cypick_<node>.log
# PIDs:   /tmp/cypick_pids.txt

# Note: no `set -u` — ROS setup.bash uses unset vars internally.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PIDFILE=/tmp/cypick_pids.txt
CFG="$HERE/config/system_config.yaml"
OPERATOR_HTML="$HERE/web/operator.html"

# --- ROS env ---
source /opt/ros/humble/setup.bash
if [ -f "$HERE/install/setup.bash" ]; then
  source "$HERE/install/setup.bash"
else
  echo "ERROR: $HERE/install/setup.bash not found — run 'colcon build' first." >&2
  exit 1
fi
export ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-1}"
export ROS_LOCALHOST_ONLY="${ROS_LOCALHOST_ONLY:-1}"

stop_all() {
  # Each `launch` entry below uses `setsid`, so the recorded PID is also a
  # process-group leader. Killing -PGID reaps every grandchild (the actual
  # realsense2_camera_node, static_transform_publisher, etc. that ros2-launch
  # / ros2-run fork off). Without this we orphan binaries that go on fighting
  # for the same USB device, causing AE oscillation and other weirdness.
  if [ -f "$PIDFILE" ]; then
    while read -r pid; do
      [ -n "$pid" ] && kill -TERM -- "-$pid" 2>/dev/null
    done < "$PIDFILE"
    sleep 2
    while read -r pid; do
      [ -n "$pid" ] && kill -KILL -- "-$pid" 2>/dev/null
    done < "$PIDFILE"
    rm -f "$PIDFILE"
  fi
  # Belt-and-suspenders: catch any survivors that don't trace back to a
  # recorded PID (older runs from before this change, manual launches, etc.).
  pkill -f "$HERE/install/"          2>/dev/null
  pkill -f "realsense2_camera_node"  2>/dev/null
  pkill -f "static_transform_publisher --frame-id base_link --child-frame-id camera_link" 2>/dev/null
  sleep 1
  pkill -9 -f "$HERE/install/"          2>/dev/null
  pkill -9 -f "realsense2_camera_node"  2>/dev/null
  pkill -9 -f "static_transform_publisher --frame-id base_link --child-frame-id camera_link" 2>/dev/null
  return 0
}

case "${1:-start}" in
  stop)
    stop_all
    echo "stopped."
    exit 0
    ;;
  status)
    if [ ! -f "$PIDFILE" ]; then echo "no $PIDFILE — nothing started here."; exit 0; fi
    while read -r pid; do
      cmd=$(ps -p "$pid" -o cmd= 2>/dev/null)
      if [ -n "$cmd" ]; then echo "  alive  $pid  $cmd"
      else                   echo "  dead   $pid"; fi
    done < "$PIDFILE"
    exit 0
    ;;
  start) ;;
  *) echo "usage: $0 [start|stop|status]"; exit 2 ;;
esac

echo "=== stopping any previous run ==="
stop_all

echo ""
echo "=== starting cypick stack ==="
echo "  repo:    $HERE"
echo "  params:  $CFG"
echo "  domain:  $ROS_DOMAIN_ID"
PIDS=()

launch() {
  local name=$1; shift
  # `setsid` puts the process in its own session/group so stop_all can group-kill
  # all descendants. Without this, killing the recorded PID (typically the
  # python `ros2 launch` / `ros2 run` wrapper) leaves the C++ child binary
  # orphaned and still bound to whatever resource it grabbed (USB camera, port).
  setsid bash -c "exec \"\$@\" >/tmp/cypick_$name.log 2>&1" -- "$@" &
  local pid=$!
  PIDS+=("$pid")
  sleep 1
  if kill -0 "$pid" 2>/dev/null; then
    printf "  %-22s PID=%-7d alive\n" "$name" "$pid"
  else
    printf "  %-22s PID=%-7d DEAD — see /tmp/cypick_%s.log\n" "$name" "$pid" "$name"
  fi
}

# Order matters: start dependencies first so /pick clients see services up.
# 848x480x30 (not 1280x720x30): D415 saturates USB 3.0 effective bandwidth when
# both color and aligned depth run at 720p, leading to silent topics with no
# visible error in the realsense log. 480p is well within budget.
launch realsense           ros2 launch realsense2_camera     rs_launch.py           align_depth.enable:=true depth_module.depth_profile:=848x480x30 rgb_camera.color_profile:=848x480x30

# Static base_link -> camera_link transform (values track config/system_config.yaml :: camera_transform).
launch static_tf           ros2 run tf2_ros static_transform_publisher \
                              --x 0.016016473743142804 --y -0.6211789889726205 --z 1.095774 \
                              --yaw -1.2421284944974211 --pitch 1.5565794828144424 --roll -2.8084756142621186 \
                              --frame-id base_link --child-frame-id camera_link
launch system_monitor      ros2 run cypick_system_monitor    system_monitor_node    --ros-args --params-file "$CFG"
launch robot_server        ros2 run cypick_robot_server      robot_server_node      --ros-args --params-file "$CFG"
launch detection_server    ros2 run cypick_detection_server  detection_server_node  --ros-args --params-file "$CFG"
launch picker              ros2 run cypick_picker            picker_node            --ros-args --params-file "$CFG"
launch bin_present_node    ros2 run opta_bridge              bin_present_node
launch api_node            ros2 run cypick_api_node          api_node               --ros-args --params-file "$CFG" -p api_node.operator_html_path:="$OPERATOR_HTML"

printf "%s\n" "${PIDS[@]}" > "$PIDFILE"
echo ""
echo "${#PIDS[@]} nodes launched. Logs in /tmp/cypick_*.log"
echo "Operator UI:  http://localhost:5000/operator"
echo "Stop:         $0 stop"
