#!/bin/bash
# ============================================================================
# ROS Humble Installation Script for Ubuntu 22.04
# Includes: RealSense, UR RTDE, Roboflow, OpenCV, SSH, ROS Web Bridge,
#           Micro-ROS Agent (Docker), Claude Code, Google Chrome, Docker
#
# Usage:
#   chmod +x prereq/install_ros_humble_setup.sh
#   sudo ./prereq/install_ros_humble_setup.sh
#
# This script MUST be run as root (via sudo). It will refuse to run otherwise.
# ============================================================================

set -o pipefail

# ============================================================================
# CONFIGURATION
# ============================================================================
LOGFILE="/tmp/ros_humble_install_$(date +%Y%m%d_%H%M%S).log"
MIN_DISK_GB=15
REQUIRED_UBUNTU_CODENAME="jammy"
NODE_MAJOR_MIN=18

# ============================================================================
# LOGGING & COLORS
# ============================================================================
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
BOLD='\033[1m'
NC='\033[0m'

# Tee everything to the log file while still showing on terminal
exec > >(tee -a "$LOGFILE") 2>&1

log_info()    { echo -e "${GREEN}[INFO]${NC}    $1"; }
log_warn()    { echo -e "${YELLOW}[WARN]${NC}    $1"; }
log_error()   { echo -e "${RED}[ERROR]${NC}   $1"; }
log_skip()    { echo -e "${BLUE}[SKIP]${NC}    $1"; }
log_section() { echo -e "\n${CYAN}${BOLD}=== $1 ===${NC}"; }

# ============================================================================
# TRACKING
# ============================================================================
declare -A INSTALL_STATUS
declare -a FAILED_COMPONENTS=()
declare -a SKIPPED_COMPONENTS=()
declare -a INSTALLED_COMPONENTS=()

mark_installed()       { INSTALL_STATUS["$1"]="installed";       INSTALLED_COMPONENTS+=("$1"); }
mark_already()         { INSTALL_STATUS["$1"]="already installed"; SKIPPED_COMPONENTS+=("$1"); }
mark_failed()          { INSTALL_STATUS["$1"]="FAILED";          FAILED_COMPONENTS+=("$1"); }

# ============================================================================
# HELPER FUNCTIONS
# ============================================================================

command_exists() { command -v "$1" &>/dev/null; }

apt_pkg_installed() { dpkg -l "$1" 2>/dev/null | grep -q "^ii"; }

pip_pkg_installed() {
    local import_name="$1"
    sudo -u "$REAL_USER" python3 -c "import $import_name" 2>/dev/null
}

wait_for_apt_lock() {
    local waited=0
    while fuser /var/lib/dpkg/lock-frontend >/dev/null 2>&1 \
       || fuser /var/lib/apt/lists/lock >/dev/null 2>&1; do
        if [ $waited -eq 0 ]; then
            log_warn "Waiting for apt lock..."
        fi
        sleep 2
        waited=$((waited + 2))
        if [ $waited -ge 120 ]; then
            log_error "Timed out after 120s waiting for apt lock"
            return 1
        fi
    done
}

# Install an apt package with retries and verification
install_apt() {
    local pkg="$1"
    local label="${2:-$1}"
    local retries=3

    if apt_pkg_installed "$pkg"; then
        log_skip "$label already installed"
        mark_already "$label"
        return 0
    fi

    for attempt in $(seq 1 $retries); do
        wait_for_apt_lock || { mark_failed "$label"; return 1; }
        if DEBIAN_FRONTEND=noninteractive apt-get install -y "$pkg" 2>&1; then
            # Verify it actually installed
            if apt_pkg_installed "$pkg"; then
                log_info "$label installed successfully"
                mark_installed "$label"
                return 0
            fi
        fi
        log_warn "$label install attempt $attempt/$retries failed, retrying..."
        sleep 3
    done

    log_error "$label FAILED after $retries attempts"
    mark_failed "$label"
    return 1
}

# Install a pip package with retries and verification
install_pip() {
    local pkg="$1"
    local import_name="${2:-$1}"
    local retries=3

    if pip_pkg_installed "$import_name"; then
        log_skip "$pkg already installed"
        mark_already "$pkg"
        return 0
    fi

    for attempt in $(seq 1 $retries); do
        if sudo -u "$REAL_USER" python3 -m pip install --user "$pkg" 2>&1; then
            if pip_pkg_installed "$import_name"; then
                log_info "$pkg installed successfully"
                mark_installed "$pkg"
                return 0
            fi
        fi
        log_warn "$pkg pip install attempt $attempt/$retries failed, retrying..."
        sleep 3
    done

    log_error "$pkg FAILED after $retries attempts"
    mark_failed "$pkg"
    return 1
}

check_disk_space() {
    local avail_kb
    avail_kb=$(df --output=avail / | tail -1 | tr -d ' ')
    local avail_gb=$((avail_kb / 1024 / 1024))
    if [ "$avail_gb" -lt "$MIN_DISK_GB" ]; then
        log_error "Only ${avail_gb}GB free on /. Need at least ${MIN_DISK_GB}GB."
        log_error "Free up space and try again."
        return 1
    fi
    log_info "Disk space OK: ${avail_gb}GB available (need ${MIN_DISK_GB}GB)"
}

check_internet() {
    log_info "Checking internet connectivity..."
    if ping -c 1 -W 5 8.8.8.8 &>/dev/null || ping -c 1 -W 5 1.1.1.1 &>/dev/null; then
        log_info "Internet connection OK"
        return 0
    fi
    # DNS might work even if ICMP blocked
    if curl -sS --max-time 10 https://packages.ros.org >/dev/null 2>&1; then
        log_info "Internet connection OK (ICMP blocked, but HTTP works)"
        return 0
    fi
    log_error "No internet connection. Cannot proceed."
    return 1
}

# ============================================================================
# PRE-FLIGHT CHECKS
# ============================================================================

echo "============================================"
echo " ROS Humble Full Setup Script"
echo " Ubuntu 22.04 (Jammy Jellyfish)"
echo " Log: $LOGFILE"
echo "============================================"
echo ""

# --- Must be root ---
if [ "$(id -u)" -ne 0 ]; then
    echo -e "${RED}ERROR: This script must be run as root.${NC}"
    echo "Usage: sudo ./prereq/install_ros_humble_setup.sh"
    exit 1
fi

# Determine the real (non-root) user who invoked sudo
REAL_USER="${SUDO_USER:-$USER}"
REAL_HOME=$(eval echo "~$REAL_USER")
if [ "$REAL_USER" = "root" ]; then
    log_warn "Running as literal root (not via sudo). Home dir = /root"
    REAL_HOME="/root"
fi

log_section "Pre-flight Checks"

# --- Ubuntu version ---
log_info "Checking Ubuntu version..."
UBUNTU_CODENAME=$(lsb_release -cs 2>/dev/null || echo "unknown")
UBUNTU_DESC=$(lsb_release -ds 2>/dev/null || echo "unknown")
if [ "$UBUNTU_CODENAME" != "$REQUIRED_UBUNTU_CODENAME" ]; then
    log_warn "Expected Ubuntu 22.04 (jammy), detected: $UBUNTU_DESC ($UBUNTU_CODENAME)"
    log_warn "ROS Humble packages may not be available. Continuing anyway..."
else
    log_info "Ubuntu version OK: $UBUNTU_DESC"
fi

# --- Disk space ---
check_disk_space || exit 1

# --- Internet ---
check_internet || exit 1

# ============================================================================
# PHASE 1: SYSTEM PREREQUISITES (least fragile)
# These are standard Ubuntu packages that almost never fail.
# Everything downstream depends on these.
# ============================================================================
log_section "Phase 1: System Prerequisites"

wait_for_apt_lock
log_info "Updating package index..."
apt-get update -y 2>&1 || { log_error "apt-get update failed"; exit 1; }

PREREQS=(
    curl
    wget
    gnupg2
    lsb-release
    software-properties-common
    ca-certificates
    apt-transport-https
    build-essential
    locales
)

for pkg in "${PREREQS[@]}"; do
    install_apt "$pkg" "$pkg (prerequisite)"
done

# --- Locale ---
log_info "Configuring locale..."
if locale -a 2>/dev/null | grep -q "en_US.utf8"; then
    log_skip "en_US.UTF-8 locale already exists"
else
    locale-gen en_US en_US.UTF-8
    update-locale LC_ALL=en_US.UTF-8 LANG=en_US.UTF-8
    log_info "Locale configured"
fi
export LANG=en_US.UTF-8

# ============================================================================
# PHASE 2: PYTHON 3 + PIP (prerequisite for pip packages later)
# ============================================================================
log_section "Phase 2: Python 3 & pip"

install_apt "python3" "Python 3"
install_apt "python3-pip" "python3-pip"
install_apt "python3-venv" "python3-venv"

# Verify python3 works
if command_exists python3; then
    PY_VER=$(python3 -V 2>&1)
    log_info "Python verified: $PY_VER"
else
    log_error "Python 3 is not available after install. Cannot continue."
    mark_failed "Python 3 verification"
    exit 1
fi

# Verify pip works
if sudo -u "$REAL_USER" python3 -m pip --version &>/dev/null; then
    log_info "pip verified: $(sudo -u "$REAL_USER" python3 -m pip --version 2>&1)"
else
    log_error "pip is not working after install."
    mark_failed "pip verification"
fi

# Upgrade pip (best-effort)
sudo -u "$REAL_USER" python3 -m pip install --user --upgrade pip 2>&1 || log_warn "pip upgrade failed (non-fatal)"

# ============================================================================
# PHASE 3: SSH SERVER (simple, standalone, no external repos)
# ============================================================================
log_section "Phase 3: SSH Server"

install_apt "openssh-server" "SSH Server"

if systemctl is-active --quiet ssh 2>/dev/null; then
    log_skip "SSH service already running"
else
    log_info "Enabling and starting SSH service..."
    systemctl enable ssh 2>/dev/null || true
    systemctl start ssh 2>/dev/null || log_warn "Could not start SSH (may be in container)"
fi

# Firewall: only touch if ufw is active
if command_exists ufw && ufw status 2>/dev/null | grep -q "Status: active"; then
    log_info "Allowing SSH through UFW firewall..."
    ufw allow ssh 2>/dev/null || true
else
    log_skip "UFW not active, skipping firewall rule"
fi

# --- Disable MOTD IP address display (KVM / login banner) ---
log_info "Disabling IP address display on login (MOTD)..."
MOTD_CHANGED=false
for motd_script in /etc/update-motd.d/50-landscape-sysinfo /etc/update-motd.d/50-motd-news; do
    if [ -f "$motd_script" ] && [ -x "$motd_script" ]; then
        chmod -x "$motd_script"
        log_info "Disabled $motd_script"
        MOTD_CHANGED=true
    fi
done
# Also disable landscape-sysinfo from printing IP in sshd banner
if [ -f /etc/landscape/client.conf ]; then
    log_skip "landscape client.conf exists, IP may still appear via landscape"
fi
if ! $MOTD_CHANGED; then
    log_skip "MOTD IP scripts already disabled or not present"
fi

# ============================================================================
# PHASE 4: ROS 2 HUMBLE REPOSITORY SETUP (external GPG key + repo)
# ============================================================================
log_section "Phase 4: ROS 2 Repository Setup"

add-apt-repository -y universe 2>/dev/null || true

# GPG key
if [ -f /usr/share/keyrings/ros-archive-keyring.gpg ]; then
    log_skip "ROS 2 GPG key already present"
else
    log_info "Downloading ROS 2 GPG key..."
    if curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key \
         -o /usr/share/keyrings/ros-archive-keyring.gpg; then
        log_info "ROS 2 GPG key added"
    else
        log_error "Failed to download ROS 2 GPG key. ROS packages will not install."
        mark_failed "ROS 2 GPG key"
    fi
fi

# Sources list
ROS2_LIST="/etc/apt/sources.list.d/ros2.list"
if [ -f "$ROS2_LIST" ]; then
    log_skip "ROS 2 sources list already present"
else
    ARCH=$(dpkg --print-architecture)
    CODENAME=$(. /etc/os-release && echo "$UBUNTU_CODENAME")
    echo "deb [arch=$ARCH signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu $CODENAME main" \
        > "$ROS2_LIST"
    log_info "ROS 2 sources list written to $ROS2_LIST"
fi

# Refresh index with the new repo
wait_for_apt_lock
log_info "Refreshing package index with ROS 2 repo..."
apt-get update -y 2>&1 || log_warn "apt-get update had warnings (may be OK)"

# ============================================================================
# PHASE 5: ROS 2 HUMBLE CORE (large download, depends on Phase 4)
# ============================================================================
log_section "Phase 5: ROS 2 Humble Desktop"

if apt_pkg_installed ros-humble-desktop; then
    log_skip "ROS 2 Humble Desktop already installed"
    mark_already "ROS 2 Humble Desktop"
else
    log_info "Installing ROS 2 Humble Desktop (this is a large download)..."
    wait_for_apt_lock
    if DEBIAN_FRONTEND=noninteractive apt-get install -y ros-humble-desktop 2>&1; then
        if apt_pkg_installed ros-humble-desktop; then
            log_info "ROS 2 Humble Desktop installed"
            mark_installed "ROS 2 Humble Desktop"
        else
            log_error "ROS 2 Humble Desktop package not found after install"
            mark_failed "ROS 2 Humble Desktop"
        fi
    else
        log_error "ROS 2 Humble Desktop install FAILED"
        mark_failed "ROS 2 Humble Desktop"
    fi
fi

install_apt "ros-dev-tools" "ROS 2 Dev Tools"

# Source ROS setup only if it exists
ROS_SETUP="/opt/ros/humble/setup.bash"
if [ -f "$ROS_SETUP" ]; then
    # shellcheck disable=SC1090
    source "$ROS_SETUP"
    log_info "Sourced $ROS_SETUP for current session"
else
    log_warn "$ROS_SETUP not found -- ROS-dependent packages may fail below"
fi

# ============================================================================
# PHASE 6: ROS 2 ADDITIONAL PACKAGES (depend on Phase 5)
# ============================================================================
log_section "Phase 6: ROS 2 Additional Packages"

install_apt "ros-humble-rosbridge-server" "ROS Bridge Server"

# Docker Engine (required for Micro-ROS Agent)
log_info "Installing Docker Engine..."
if command_exists docker; then
    log_skip "Docker already installed"
    mark_already "Docker"
else
    log_info "Adding Docker repository..."
    install -m 0755 -d /etc/apt/keyrings
    if curl -fsSL https://download.docker.com/linux/ubuntu/gpg -o /etc/apt/keyrings/docker.asc 2>&1; then
        chmod a+r /etc/apt/keyrings/docker.asc
        echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.asc] https://download.docker.com/linux/ubuntu $(. /etc/os-release && echo "$VERSION_CODENAME") stable" \
            > /etc/apt/sources.list.d/docker.list
        wait_for_apt_lock
        apt-get update -y 2>&1 || log_warn "apt-get update had warnings"
        if DEBIAN_FRONTEND=noninteractive apt-get install -y docker-ce docker-ce-cli containerd.io docker-buildx-plugin docker-compose-plugin 2>&1; then
            if command_exists docker; then
                log_info "Docker installed successfully"
                mark_installed "Docker"
                usermod -aG docker "$REAL_USER" 2>/dev/null || log_warn "Could not add $REAL_USER to docker group"
            else
                mark_failed "Docker"
            fi
        else
            log_error "Docker install FAILED"
            mark_failed "Docker"
        fi
    else
        log_error "Failed to download Docker GPG key"
        mark_failed "Docker"
    fi
fi

# Micro-ROS Agent via Docker
log_info "Installing Micro-ROS Agent (Docker)..."
if command_exists docker; then
    if docker image inspect microros/micro-ros-agent:humble &>/dev/null; then
        log_skip "Micro-ROS Agent Docker image already pulled"
        mark_already "Micro-ROS Agent"
    else
        log_info "Pulling microros/micro-ros-agent:humble Docker image..."
        if docker pull microros/micro-ros-agent:humble 2>&1; then
            log_info "Micro-ROS Agent Docker image pulled"
            mark_installed "Micro-ROS Agent"
        else
            log_error "Failed to pull Micro-ROS Agent Docker image"
            mark_failed "Micro-ROS Agent"
        fi
    fi
else
    log_error "Docker not available -- cannot install Micro-ROS Agent"
    mark_failed "Micro-ROS Agent"
fi

# RealSense -- try the wildcard first, fall back to core package
log_info "Installing RealSense ROS 2 packages..."
if apt_pkg_installed ros-humble-realsense2-camera; then
    log_skip "RealSense ROS 2 already installed"
    mark_already "RealSense ROS 2"
else
    wait_for_apt_lock
    if DEBIAN_FRONTEND=noninteractive apt-get install -y ros-humble-realsense2-camera ros-humble-realsense2-description 2>&1; then
        if apt_pkg_installed ros-humble-realsense2-camera; then
            log_info "RealSense ROS 2 packages installed"
            mark_installed "RealSense ROS 2"
        else
            mark_failed "RealSense ROS 2"
        fi
    else
        log_error "RealSense ROS 2 install FAILED"
        mark_failed "RealSense ROS 2"
    fi
fi

# ============================================================================
# PHASE 7: NODE.JS + CLAUDE CODE (external repo, npm)
# ============================================================================
log_section "Phase 7: Node.js & Claude Code"

NEED_NODE=true
if command_exists node; then
    NODE_VER=$(node -v 2>/dev/null | sed 's/v//' | cut -d. -f1)
    if [ "${NODE_VER:-0}" -ge "$NODE_MAJOR_MIN" ] 2>/dev/null; then
        log_skip "Node.js $(node -v) already meets requirement (>= $NODE_MAJOR_MIN)"
        mark_already "Node.js"
        NEED_NODE=false
    else
        log_warn "Node.js $(node -v) is too old, need >= $NODE_MAJOR_MIN"
        # Remove old Ubuntu-packaged Node.js and libnode to prevent dpkg conflicts
        log_info "Removing old Node.js packages to prevent conflicts..."
        DEBIAN_FRONTEND=noninteractive apt-get remove -y nodejs libnode-dev 2>/dev/null || true
        DEBIAN_FRONTEND=noninteractive apt-get autoremove -y 2>/dev/null || true
        # Force-remove libnode72 if it lingers (common conflict source)
        dpkg --remove --force-remove-reinstreq libnode72 2>/dev/null || true
    fi
fi

if $NEED_NODE; then
    log_info "Installing Node.js $NODE_MAJOR_MIN from NodeSource..."
    if curl -fsSL "https://deb.nodesource.com/setup_${NODE_MAJOR_MIN}.x" | bash - 2>&1; then
        wait_for_apt_lock
        if DEBIAN_FRONTEND=noninteractive apt-get install -y nodejs 2>&1; then
            if command_exists node; then
                log_info "Node.js $(node -v) installed"
                mark_installed "Node.js"
            else
                mark_failed "Node.js"
            fi
        else
            log_error "Node.js apt install FAILED"
            mark_failed "Node.js"
        fi
    else
        log_error "NodeSource setup script FAILED"
        mark_failed "Node.js"
    fi
fi

# Claude Code
if command_exists claude; then
    log_skip "Claude Code already installed"
    mark_already "Claude Code"
else
    if command_exists npm; then
        log_info "Installing Claude Code via npm..."
        if npm install -g @anthropic-ai/claude-code 2>&1; then
            if command_exists claude; then
                log_info "Claude Code installed"
                mark_installed "Claude Code"
            else
                log_warn "npm succeeded but 'claude' command not found in PATH"
                mark_failed "Claude Code"
            fi
        else
            log_error "Claude Code npm install FAILED"
            mark_failed "Claude Code"
        fi
    else
        log_error "npm not available -- cannot install Claude Code"
        mark_failed "Claude Code"
    fi
fi

# --- Google Chrome ---
log_info "Installing Google Chrome..."
if command_exists google-chrome-stable; then
    log_skip "Google Chrome already installed"
    mark_already "Google Chrome"
else
    log_info "Downloading Google Chrome..."
    if wget -q -O /tmp/google-chrome.deb https://dl.google.com/linux/direct/google-chrome-stable_current_amd64.deb 2>&1; then
        wait_for_apt_lock
        if DEBIAN_FRONTEND=noninteractive apt-get install -y /tmp/google-chrome.deb 2>&1; then
            if command_exists google-chrome-stable; then
                log_info "Google Chrome installed"
                mark_installed "Google Chrome"
            else
                mark_failed "Google Chrome"
            fi
        else
            log_error "Google Chrome install FAILED"
            mark_failed "Google Chrome"
        fi
        rm -f /tmp/google-chrome.deb
    else
        log_error "Failed to download Google Chrome .deb"
        mark_failed "Google Chrome"
    fi
fi

# ============================================================================
# PHASE 8: PYTHON PIP PACKAGES (external PyPI, may need build deps)
# ============================================================================
log_section "Phase 8: Python pip packages"

# opencv build dependencies (best-effort, prevents common failures)
OPENCV_DEPS=(libgl1-mesa-glx libglib2.0-0)
for dep in "${OPENCV_DEPS[@]}"; do
    install_apt "$dep" "$dep (opencv dep)"
done

install_pip "ur_rtde" "rtde_control"
install_pip "inference-sdk" "inference_sdk"
install_pip "opencv-python" "cv2"

# ============================================================================
# PHASE 9: USER ENVIRONMENT (bashrc, groups -- trivial, do last)
# ============================================================================
log_section "Phase 9: User Environment"

# --- ~/.local/bin on PATH (pip installs scripts here) ---
BASHRC="$REAL_HOME/.bashrc"
if grep -q 'HOME/.local/bin' "$BASHRC" 2>/dev/null; then
    log_skip "~/.local/bin PATH already in $BASHRC"
else
    {
        echo ""
        echo '# User-local bin (pip scripts) (added by install script)'
        echo 'export PATH="$HOME/.local/bin:$PATH"'
    } >> "$BASHRC"
    chown "$REAL_USER":"$REAL_USER" "$BASHRC"
    log_info "Added ~/.local/bin to PATH in $BASHRC"
fi

# --- ROS 2 source ---
if grep -q "source /opt/ros/humble/setup.bash" "$BASHRC" 2>/dev/null; then
    log_skip "ROS 2 source already in $BASHRC"
else
    if [ -f "$ROS_SETUP" ]; then
        {
            echo ""
            echo "# ROS 2 Humble (added by install script)"
            echo "source /opt/ros/humble/setup.bash"
        } >> "$BASHRC"
        chown "$REAL_USER":"$REAL_USER" "$BASHRC"
        log_info "Added ROS 2 source to $BASHRC"
    else
        log_warn "Skipping bashrc edit -- ROS setup file doesn't exist"
    fi
fi

# --- dialout group ---
if id -nG "$REAL_USER" 2>/dev/null | grep -qw dialout; then
    log_skip "$REAL_USER already in dialout group"
    mark_already "dialout group"
else
    if usermod -a -G dialout "$REAL_USER" 2>/dev/null; then
        log_info "Added $REAL_USER to dialout group (re-login required)"
        mark_installed "dialout group"
    else
        log_error "Failed to add $REAL_USER to dialout group"
        mark_failed "dialout group"
    fi
fi

# --- Wake on LAN ---
log_info "Configuring Wake on LAN..."
install_apt "ethtool" "ethtool (Wake on LAN)"

if command_exists ethtool; then
    # Detect primary network interface (first non-lo, non-docker, non-veth interface that is UP)
    WOL_IFACE=""
    for iface in /sys/class/net/*; do
        iface_name=$(basename "$iface")
        case "$iface_name" in
            lo|docker*|veth*|br-*) continue ;;
        esac
        if [ "$(cat "$iface/operstate" 2>/dev/null)" = "up" ] || \
           ip link show "$iface_name" 2>/dev/null | grep -q "state UP"; then
            WOL_IFACE="$iface_name"
            break
        fi
    done

    # Fallback: pick first non-lo ethernet interface even if down
    if [ -z "$WOL_IFACE" ]; then
        for iface in /sys/class/net/*; do
            iface_name=$(basename "$iface")
            case "$iface_name" in
                lo|docker*|veth*|br-*) continue ;;
            esac
            WOL_IFACE="$iface_name"
            break
        done
    fi

    if [ -n "$WOL_IFACE" ]; then
        # Enable WoL now
        ethtool -s "$WOL_IFACE" wol g 2>/dev/null && \
            log_info "Wake on LAN enabled on $WOL_IFACE" || \
            log_warn "ethtool wol command failed on $WOL_IFACE (NIC may not support WoL)"

        # Make persistent via systemd service
        WOL_SERVICE="/etc/systemd/system/wol-enable.service"
        if [ -f "$WOL_SERVICE" ]; then
            log_skip "Wake on LAN systemd service already exists"
            mark_already "Wake on LAN"
        else
            cat > "$WOL_SERVICE" <<EOF
[Unit]
Description=Enable Wake on LAN on $WOL_IFACE
After=network-online.target
Wants=network-online.target

[Service]
Type=oneshot
ExecStart=/usr/sbin/ethtool -s $WOL_IFACE wol g
RemainAfterExit=yes

[Install]
WantedBy=multi-user.target
EOF
            systemctl daemon-reload
            systemctl enable wol-enable.service 2>/dev/null || log_warn "Could not enable wol-enable service"
            log_info "Wake on LAN persistent service created for $WOL_IFACE"
            mark_installed "Wake on LAN"
        fi
    else
        log_warn "No network interface found for Wake on LAN"
        mark_failed "Wake on LAN"
    fi
else
    log_warn "ethtool not available -- cannot configure Wake on LAN"
    mark_failed "Wake on LAN"
fi

# --- Arduino Opta udev rule (stable /dev/arduino_opta symlink) ---
UDEV_RULE="/etc/udev/rules.d/99-arduino-opta.rules"
log_info "Creating udev rule for Arduino Opta..."
if [ -f "$UDEV_RULE" ]; then
    log_skip "Arduino Opta udev rule already present"
else
    cat > "$UDEV_RULE" <<'UDEV'
SUBSYSTEM=="tty", ATTRS{idVendor}=="2341", ATTRS{idProduct}=="0264", SYMLINK+="arduino_opta", MODE="0666"
UDEV
    udevadm control --reload-rules 2>/dev/null || true
    udevadm trigger 2>/dev/null || true
    log_info "Arduino Opta udev rule created (/dev/arduino_opta)"
fi

# --- Micro-ROS Agent systemd service (auto-start via Docker) ---
MICROROS_SERVICE="/etc/systemd/system/micro-ros-agent.service"
if [ -f "$MICROROS_SERVICE" ]; then
    log_skip "Micro-ROS Agent systemd service already exists"
else
    log_info "Configuring Micro-ROS Agent to start on boot..."
    cat > "$MICROROS_SERVICE" <<'UNIT'
[Unit]
Description=Micro-ROS Agent (Docker, serial /dev/arduino_opta)
After=docker.service
Requires=docker.service

[Service]
Restart=on-failure
RestartSec=5
ExecStartPre=-/usr/bin/docker rm -f micro-ros-agent
ExecStart=/usr/bin/docker run --rm --name micro-ros-agent --privileged --net=host -v /dev:/dev microros/micro-ros-agent:humble serial --dev /dev/arduino_opta -v6
ExecStop=/usr/bin/docker stop micro-ros-agent

[Install]
WantedBy=multi-user.target
UNIT
    systemctl daemon-reload
    systemctl enable micro-ros-agent 2>/dev/null || log_warn "Could not enable micro-ros-agent service"
    log_info "Micro-ROS Agent systemd service created and enabled"
fi

# --- Register this script to run on startup via systemd ---
STARTUP_SERVICE="/etc/systemd/system/ros-humble-setup.service"
SCRIPT_PATH="$(cd "$(dirname "$0")" && pwd)/$(basename "$0")"
if [ -f "$STARTUP_SERVICE" ]; then
    log_skip "Startup service already registered"
else
    log_info "Registering startup service for $SCRIPT_PATH..."
    cat > "$STARTUP_SERVICE" <<EOF
[Unit]
Description=ROS Humble installation/setup (idempotent)
After=network-online.target docker.service
Wants=network-online.target

[Service]
Type=oneshot
ExecStart=/bin/bash $SCRIPT_PATH
StandardOutput=journal
StandardError=journal
Environment=DEBIAN_FRONTEND=noninteractive

[Install]
WantedBy=multi-user.target
EOF
    systemctl daemon-reload
    systemctl enable ros-humble-setup.service 2>/dev/null || log_warn "Could not enable ros-humble-setup service"
    log_info "ros-humble-setup.service enabled (runs on boot)"
fi

# --- Passwordless sudo for user ---
SUDOERS_FILE="/etc/sudoers.d/ros2-nopasswd"
if [ -f "$SUDOERS_FILE" ] && grep -q "$REAL_USER" "$SUDOERS_FILE" 2>/dev/null; then
    log_skip "Passwordless sudo already configured for $REAL_USER"
else
    log_info "Configuring passwordless sudo for $REAL_USER..."
    cat > "$SUDOERS_FILE" <<EOF
$REAL_USER ALL=(ALL) NOPASSWD: ALL
EOF
    chmod 0440 "$SUDOERS_FILE"
    if visudo -cf "$SUDOERS_FILE" &>/dev/null; then
        log_info "Passwordless sudo configured for $REAL_USER"
    else
        log_error "Sudoers file syntax error -- removing to be safe"
        rm -f "$SUDOERS_FILE"
        mark_failed "passwordless sudo"
    fi
fi
# Clean up old narrow sudoers file if present
rm -f /etc/sudoers.d/micro-ros-agent 2>/dev/null

# ============================================================================
# FINAL REPORT
# ============================================================================
log_section "Installation Report"

echo ""
echo "============================================"
echo " COMPONENT STATUS"
echo "============================================"

ALL_COMPONENTS=(
    "curl (prerequisite)"
    "wget (prerequisite)"
    "gnupg2 (prerequisite)"
    "lsb-release (prerequisite)"
    "software-properties-common (prerequisite)"
    "ca-certificates (prerequisite)"
    "apt-transport-https (prerequisite)"
    "build-essential (prerequisite)"
    "locales (prerequisite)"
    "Python 3"
    "python3-pip"
    "python3-venv"
    "SSH Server"
    "ROS 2 Humble Desktop"
    "ROS 2 Dev Tools"
    "ROS Bridge Server"
    "Docker"
    "Micro-ROS Agent"
    "RealSense ROS 2"
    "Node.js"
    "Claude Code"
    "Google Chrome"
    "libgl1-mesa-glx (opencv dep)"
    "libglib2.0-0 (opencv dep)"
    "ur_rtde"
    "inference-sdk"
    "opencv-python"
    "ethtool (Wake on LAN)"
    "Wake on LAN"
    "dialout group"
)

TOTAL_COUNT=${#ALL_COMPONENTS[@]}
OK_COUNT=0
FAIL_COUNT=0
UNKNOWN_COUNT=0

for comp in "${ALL_COMPONENTS[@]}"; do
    status="${INSTALL_STATUS[$comp]:-not attempted}"
    case "$status" in
        installed)
            echo -e "  ${GREEN}[OK]${NC}     $comp  (newly installed)"
            ((OK_COUNT++)) ;;
        "already installed"|"already configured")
            echo -e "  ${BLUE}[OK]${NC}     $comp  (already present)"
            ((OK_COUNT++)) ;;
        FAILED)
            echo -e "  ${RED}[FAIL]${NC}   $comp"
            ((FAIL_COUNT++)) ;;
        *)
            echo -e "  ${YELLOW}[????]${NC}   $comp  ($status)"
            ((UNKNOWN_COUNT++)) ;;
    esac
done

echo ""
echo "============================================"
echo -e "  ${GREEN}Installed: $OK_COUNT${NC}  |  ${RED}Failed: $FAIL_COUNT${NC}  |  ${YELLOW}Unknown: $UNKNOWN_COUNT${NC}  |  Total: $TOTAL_COUNT"
echo "============================================"

# --- Failures ---
if [ ${#FAILED_COMPONENTS[@]} -gt 0 ]; then
    echo ""
    echo -e "${RED}${BOLD}FAILED COMPONENTS (${#FAILED_COMPONENTS[@]}):${NC}"
    echo "----------------------------------------"
    for comp in "${FAILED_COMPONENTS[@]}"; do
        echo -e "  ${RED}*${NC} $comp"
    done
    echo ""
    echo "To debug, check the log file:"
    echo "  less $LOGFILE"
    echo ""
    echo "Common fixes:"
    echo "  - Re-run the script (transient network issues)"
    echo "  - Check 'apt-get update' output for repo errors"
    echo "  - For pip failures: python3 -m pip install <package> --verbose"
    echo "  - For ROS packages: verify /etc/apt/sources.list.d/ros2.list is correct"
    echo "----------------------------------------"
elif [ $UNKNOWN_COUNT -gt 0 ]; then
    echo ""
    echo -e "${YELLOW}${BOLD}WARNING: $UNKNOWN_COUNT component(s) have unknown status.${NC}"
    echo "These may not have been attempted. Re-run the script to retry."
else
    echo -e "\n${GREEN}${BOLD}All $TOTAL_COUNT components installed successfully!${NC}"
fi

echo ""
echo "============================================"
echo " NEXT STEPS"
echo "============================================"
echo ""
echo " 1. Restart your terminal or run:"
echo "      source ~/.bashrc"
echo ""
echo " 2. Verify ROS 2:"
echo "      ros2 --help"
echo ""
echo " 3. Micro-ROS agent (starts automatically on boot, or manually):"
echo "      sudo systemctl start micro-ros-agent"
echo "      sudo systemctl status micro-ros-agent"
echo ""
echo " 4. ROS Bridge Server:"
echo "      ros2 launch rosbridge_server rosbridge_websocket_launch.xml"
echo ""
echo " 5. RealSense camera:"
echo "      ros2 launch realsense2_camera rs_launch.py"
echo ""
echo " 6. Claude Code:"
echo "      claude"
echo ""
echo " 7. Google Chrome:"
echo "      google-chrome-stable"
echo ""
if [[ " ${INSTALLED_COMPONENTS[*]} " == *"dialout group"* ]]; then
    echo -e " ${YELLOW}NOTE: Log out and back in for USB/serial permissions.${NC}"
    echo ""
fi
echo " Full log: $LOGFILE"
echo "============================================"

exit ${#FAILED_COMPONENTS[@]}
