#!/bin/bash
# ============================================================================
# ROS Humble Installation Checker
# Generates a status dashboard webpage with Cytronic branding
#   chmod +x prereq/check_ros_install.sh
#   ./prereq/check_ros_install.sh
# ============================================================================

REPORT_FILE="/tmp/cytronic_install_status.html"

# ---- Clean up stale root-owned report if present ----
if [ -f "$REPORT_FILE" ] && [ ! -w "$REPORT_FILE" ]; then
    sudo rm -f "$REPORT_FILE" 2>/dev/null || rm -f "$REPORT_FILE" 2>/dev/null
fi

# ---- Gather system info ----
HOSTNAME=$(hostname 2>/dev/null || echo "unknown")
IP_ADDR=$(hostname -I 2>/dev/null | awk '{print $1}')
[ -z "$IP_ADDR" ] && IP_ADDR="No network"
UBUNTU_VER=$(lsb_release -ds 2>/dev/null || echo "Unknown OS")
KERNEL=$(uname -r 2>/dev/null || echo "unknown")
UPTIME=$(uptime -p 2>/dev/null | sed 's/^up //' || echo "unknown")
CPU_MODEL=$(grep -m1 'model name' /proc/cpuinfo 2>/dev/null | cut -d: -f2 | xargs || echo "unknown")
RAM_TOTAL=$(free -h 2>/dev/null | awk '/Mem:/{print $2}' || echo "unknown")
DISK_AVAIL=$(df -h / 2>/dev/null | awk 'NR==2{print $4}' || echo "unknown")
DISK_TOTAL=$(df -h / 2>/dev/null | awk 'NR==2{print $2}' || echo "unknown")
MAC_ADDR=$(ip link show 2>/dev/null | awk '/ether/{print $2; exit}' || echo "unknown")
ROS_DOMAIN_ID="${ROS_DOMAIN_ID:-0}"
CURRENT_USER=$(whoami)
TIMESTAMP=$(date '+%Y-%m-%d %H:%M:%S')

# ---- Check functions ----
cmd_exists()  { command -v "$1" &>/dev/null; }
dpkg_check()  { dpkg -l "$1" 2>/dev/null | grep -q "^ii"; }
pip_check()   { python3 -c "import $1" 2>/dev/null; }
docker_img()  { docker image inspect "$1" &>/dev/null 2>&1; }
svc_active()  { systemctl is-active --quiet "$1" 2>/dev/null; }
group_check()  { id -nG "$CURRENT_USER" 2>/dev/null | grep -qw "$1"; }
locale_check() { locale -a 2>/dev/null | grep -q "$1"; }

# ---- Run all checks (component|status) ----
declare -a RESULTS=()

check() {
    local name="$1"
    local category="$2"
    shift 2
    if "$@"; then
        RESULTS+=("${category}|${name}|pass")
    else
        RESULTS+=("${category}|${name}|fail")
    fi
}

# Core ROS
check "ROS 2 Humble Desktop"      "ROS 2 Core"     dpkg_check ros-humble-desktop
check "ROS 2 Dev Tools"            "ROS 2 Core"     dpkg_check ros-dev-tools
check "ROS Bridge Server"          "ROS 2 Core"     dpkg_check ros-humble-rosbridge-server
check "RealSense ROS 2"            "ROS 2 Core"     dpkg_check ros-humble-realsense2-camera
check "ROS setup.bash"             "ROS 2 Core"     test -f /opt/ros/humble/setup.bash

# Docker & Containers
check "Docker Engine"              "Containers"     cmd_exists docker
check "Micro-ROS Agent Image"      "Containers"     docker_img microros/micro-ros-agent:humble
check "Micro-ROS Agent Service"    "Containers"     test -f /etc/systemd/system/micro-ros-agent.service

# Languages & Runtimes
check "Python 3"                   "Runtimes"       cmd_exists python3
check "pip"                        "Runtimes"       python3 -m pip --version
check "python3-venv"               "Runtimes"       python3 -m venv --help
check "Node.js"                    "Runtimes"       cmd_exists node

# Python Packages
check "ur_rtde"                    "Pip Packages"   pip_check rtde_control
check "inference-sdk"              "Pip Packages"   pip_check inference_sdk
check "opencv-python"              "Pip Packages"   pip_check cv2

# Tools
check "Claude Code"               "Tools"          cmd_exists claude
check "Google Chrome"              "Tools"          cmd_exists google-chrome-stable
check "SSH Server"                 "Tools"          dpkg_check openssh-server
check "Git"                        "Tools"          cmd_exists git

# System
check "dialout Group"              "System"         group_check dialout
check "docker Group"               "System"         group_check docker
check "Arduino Opta udev Rule"    "System"         test -f /etc/udev/rules.d/99-arduino-opta.rules
check "Locale en_US.UTF-8"        "System"         locale_check en_US.utf8
check "ROS 2 in bashrc"           "System"         grep -q "source /opt/ros/humble/setup.bash" "$HOME/.bashrc" 2>/dev/null
check "~/.local/bin on PATH"      "System"         grep -q 'HOME/.local/bin' "$HOME/.bashrc" 2>/dev/null
check "Passwordless sudo"          "System"         test -f /etc/sudoers.d/ros2-nopasswd

# Wake on LAN
check "ethtool"                    "Wake on LAN"    cmd_exists ethtool
check "WoL Service File"          "Wake on LAN"    test -f /etc/systemd/system/wol-enable.service
check "WoL Service Enabled"       "Wake on LAN"    systemctl is-enabled --quiet wol-enable.service 2>/dev/null

# Services
check "SSH Running"                "Services"       svc_active ssh
check "Docker Running"             "Services"       svc_active docker
check "Startup Service"            "Services"       test -f /etc/systemd/system/ros-humble-setup.service

# ---- Count pass/fail ----
PASS_COUNT=0
FAIL_COUNT=0
for r in "${RESULTS[@]}"; do
    status="${r##*|}"
    if [ "$status" = "pass" ]; then
        ((PASS_COUNT++)) || true
    else
        ((FAIL_COUNT++)) || true
    fi
done
TOTAL=$((PASS_COUNT + FAIL_COUNT))

# ---- Build HTML ----
cat > "$REPORT_FILE" <<'HTMLHEAD'
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<meta http-equiv="refresh" content="300">
<title>Cytronic — Install Status</title>
<style>
  @import url('https://fonts.googleapis.com/css2?family=Inter:wght@400;600;700;900&display=swap');
  * { margin:0; padding:0; box-sizing:border-box; }
  html, body {
    background: #0A0A0A;
    color: #FFFFFF;
    font-family: 'Inter', Arial, sans-serif;
    height: 100vh;
    overflow: hidden;
  }
  body {
    display: flex;
    flex-direction: column;
  }
  .topbar {
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding: 10px 40px;
    border-bottom: 3px solid #FF5500;
    background: #111111;
    flex-shrink: 0;
  }
  .topbar img { height: 38px; }
  .topbar .meta { font-size: 15px; color: #888; letter-spacing: 0.5px; }

  .banner {
    display: flex;
    align-items: center;
    justify-content: center;
    gap: 64px;
    padding: 18px 40px 10px;
    flex-shrink: 0;
    flex-wrap: wrap;
  }
  .hero-card { text-align: center; }
  .hero-card .label {
    font-size: 14px;
    text-transform: uppercase;
    letter-spacing: 3px;
    color: #FF5500;
    font-weight: 700;
  }
  .hero-card .value {
    font-size: 44px;
    font-weight: 900;
    letter-spacing: -1px;
    line-height: 1.15;
  }
  .hero-card .value.ip { font-variant-numeric: tabular-nums; }

  .divider { width: 2px; height: 56px; background: #222; flex-shrink: 0; }

  .summary-item { text-align: center; }
  .summary-item .num { font-size: 42px; font-weight: 900; line-height: 1; }
  .summary-item .num.green { color: #22C55E; }
  .summary-item .num.red   { color: #EF4444; }
  .summary-item .num.total { color: #FF5500; }
  .summary-item .stxt {
    font-size: 12px;
    text-transform: uppercase;
    letter-spacing: 2px;
    color: #888;
  }

  .progress-track {
    margin: 8px 40px 10px;
    height: 10px;
    background: #222;
    border-radius: 5px;
    overflow: hidden;
    flex-shrink: 0;
  }
  .progress-fill { height: 100%; border-radius: 5px; }

  .grid-wrapper {
    flex: 1;
    padding: 4px 40px 0;
    overflow: hidden;
    display: flex;
    flex-direction: column;
    gap: 8px;
  }
  .cat-row {
    display: flex;
    align-items: center;
    gap: 10px;
  }
  .cat-label {
    font-size: 13px;
    font-weight: 700;
    text-transform: uppercase;
    letter-spacing: 2px;
    color: #FF5500;
    white-space: nowrap;
    min-width: 120px;
  }
  .cat-chips {
    display: flex;
    flex-wrap: wrap;
    gap: 6px;
  }
  .chip {
    display: flex;
    align-items: center;
    gap: 8px;
    padding: 7px 14px;
    border-radius: 10px;
    font-size: 18px;
    font-weight: 600;
    white-space: nowrap;
  }
  .chip.pass {
    background: rgba(34,197,94,0.12);
    border: 2px solid #22C55E;
  }
  .chip.fail {
    background: rgba(239,68,68,0.12);
    border: 2px solid #EF4444;
  }
  .chip .icon { font-size: 22px; flex-shrink: 0; }

  .sys-strip {
    display: flex;
    justify-content: center;
    flex-wrap: wrap;
    gap: 28px;
    padding: 10px 40px 14px;
    border-top: 1px solid #1A1A1A;
    flex-shrink: 0;
  }
  .sys-item { text-align: center; }
  .sys-item .sl {
    font-size: 10px;
    text-transform: uppercase;
    letter-spacing: 2px;
    color: #555;
  }
  .sys-item .sv {
    font-size: 14px;
    color: #999;
    font-weight: 600;
  }
</style>
</head>
<body>
HTMLHEAD

# ---- Top bar with logo ----
cat >> "$REPORT_FILE" <<TOPBAR
<div class="topbar">
  <img src="https://cdn.prod.website-files.com/68a5580b51d82b8cf2365bfa/691a55dd8e5306c0fed512f8_Full_Logo_Orange_Black.svg"
       alt="Cytronic" onerror="this.outerHTML='<span style=&quot;font-size:28px;font-weight:900;color:#FF5500;letter-spacing:2px&quot;>CYTRONIC</span>'">
  <div class="meta">${TIMESTAMP}</div>
</div>
TOPBAR

# ---- Banner: hostname + IP + summary in one row ----
PCT=$((PASS_COUNT * 100 / TOTAL))
if [ "$FAIL_COUNT" -eq 0 ]; then
    BAR_COLOR="#22C55E"
else
    BAR_COLOR="#FF5500"
fi

cat >> "$REPORT_FILE" <<BANNER
<div class="banner">
  <div class="hero-card">
    <div class="label">Hostname</div>
    <div class="value">${HOSTNAME}</div>
  </div>
  <div class="hero-card">
    <div class="label">IP Address</div>
    <div class="value ip">${IP_ADDR}</div>
  </div>
  <div class="divider"></div>
  <div class="summary-item"><div class="num green">${PASS_COUNT}</div><div class="stxt">Installed</div></div>
  <div class="summary-item"><div class="num red">${FAIL_COUNT}</div><div class="stxt">Missing</div></div>
  <div class="summary-item"><div class="num total">${TOTAL}</div><div class="stxt">Total</div></div>
</div>
<div class="progress-track">
  <div class="progress-fill" style="width:${PCT}%; background:${BAR_COLOR};"></div>
</div>
BANNER

# ---- Component grid: one row per category ----
echo '<div class="grid-wrapper">' >> "$REPORT_FILE"

CURRENT_CAT=""
for r in "${RESULTS[@]}"; do
    IFS='|' read -r cat name status <<< "$r"
    if [ "$cat" != "$CURRENT_CAT" ]; then
        if [ -n "$CURRENT_CAT" ]; then
            echo '</div></div>' >> "$REPORT_FILE"
        fi
        echo "<div class=\"cat-row\"><div class=\"cat-label\">${cat}</div><div class=\"cat-chips\">" >> "$REPORT_FILE"
        CURRENT_CAT="$cat"
    fi
    if [ "$status" = "pass" ]; then
        ICON="&#10003;"
        CLASS="pass"
    else
        ICON="&#10007;"
        CLASS="fail"
    fi
    echo "<div class=\"chip ${CLASS}\"><span class=\"icon\">${ICON}</span>${name}</div>" >> "$REPORT_FILE"
done
[ -n "$CURRENT_CAT" ] && echo '</div></div>' >> "$REPORT_FILE"
echo '</div>' >> "$REPORT_FILE"

# ---- System info footer ----
cat >> "$REPORT_FILE" <<FOOTER
<div class="sys-strip">
  <div class="sys-item"><div class="sl">OS</div><div class="sv">${UBUNTU_VER}</div></div>
  <div class="sys-item"><div class="sl">Kernel</div><div class="sv">${KERNEL}</div></div>
  <div class="sys-item"><div class="sl">CPU</div><div class="sv">${CPU_MODEL}</div></div>
  <div class="sys-item"><div class="sl">RAM</div><div class="sv">${RAM_TOTAL}</div></div>
  <div class="sys-item"><div class="sl">Disk Free</div><div class="sv">${DISK_AVAIL} / ${DISK_TOTAL}</div></div>
  <div class="sys-item"><div class="sl">MAC</div><div class="sv">${MAC_ADDR}</div></div>
  <div class="sys-item"><div class="sl">Uptime</div><div class="sv">${UPTIME}</div></div>
  <div class="sys-item"><div class="sl">ROS Domain</div><div class="sv">${ROS_DOMAIN_ID}</div></div>
  <div class="sys-item"><div class="sl">User</div><div class="sv">${CURRENT_USER}</div></div>
</div>
</body>
</html>
FOOTER

echo ""
echo "=== Cytronic Install Check ==="
echo " Passed: ${PASS_COUNT}/${TOTAL}"
echo " Failed: ${FAIL_COUNT}/${TOTAL}"
echo " Report: ${REPORT_FILE}"
echo "=============================="

# ---- Open in browser ----
if command -v google-chrome-stable &>/dev/null; then
    google-chrome-stable "$REPORT_FILE" &>/dev/null &
elif command -v google-chrome &>/dev/null; then
    google-chrome "$REPORT_FILE" &>/dev/null &
elif command -v firefox &>/dev/null; then
    firefox "$REPORT_FILE" &>/dev/null &
elif command -v xdg-open &>/dev/null; then
    xdg-open "$REPORT_FILE" &>/dev/null &
else
    echo "No browser found. Open manually: ${REPORT_FILE}"
fi
