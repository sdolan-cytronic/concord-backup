#!/bin/bash
# ============================================================
# setup-claude.sh — Configure Claude Code on a new machine
# to match the autobag development environment.
#
# Usage:
#   curl -fsSL <url>/setup-claude.sh | bash
#   # or
#   bash setup-claude.sh
#
# Prerequisites:
#   - Ubuntu 22.04 with ROS2 Humble installed
#   - Claude Code CLI installed (npm install -g @anthropic-ai/claude-code)
#   - gh CLI installed and authenticated (gh auth login)
# ============================================================
set -euo pipefail

CLAUDE_DIR="$HOME/.claude"
PROJECT_DIR="$CLAUDE_DIR/projects/-home-$(echo $HOME | tr '/' '-' | sed 's/^-//')"
MEMORY_DIR="$PROJECT_DIR/memory"

echo "=== Claude Code Environment Setup ==="
echo "Home:        $HOME"
echo "Claude dir:  $CLAUDE_DIR"
echo "Project dir: $PROJECT_DIR"
echo ""

# ---- 1. Create directory structure ----
echo "[1/4] Creating directories..."
mkdir -p "$CLAUDE_DIR"
mkdir -p "$PROJECT_DIR"
mkdir -p "$MEMORY_DIR"

# ---- 2. Global settings ----
echo "[2/4] Writing settings..."

cat > "$CLAUDE_DIR/settings.json" << 'SETTINGS_JSON'
{
  "permissions": {
    "defaultMode": "acceptEdits"
  },
  "attribution": {
    "commit": "",
    "pr": ""
  }
}
SETTINGS_JSON

cat > "$CLAUDE_DIR/settings.local.json" << 'SETTINGS_LOCAL_JSON'
{
  "permissions": {
    "allow": [
      "Bash(*)",
      "Read(*)",
      "Write(*)",
      "Edit(*)",
      "Glob(*)",
      "Grep(*)",
      "WebFetch(*)",
      "WebSearch(*)"
    ]
  }
}
SETTINGS_LOCAL_JSON

# ---- 3. Project memory ----
echo "[3/4] Writing project memory..."

cat > "$MEMORY_DIR/MEMORY.md" << 'MEMORY_MD'
# Memory Index

- [reference_remote_machines.md](reference_remote_machines.md) - SSH credentials and IPs for remote machines on VPN
MEMORY_MD

cat > "$MEMORY_DIR/reference_remote_machines.md" << 'REMOTE_MACHINES_MD'
---
name: remote machine credentials
description: SSH credentials and IPs for remote machines on the VPN network (user ros2, password duhast)
type: reference
---

All remote machines use user `ros2` with password `duhast`.

| IP | Notes |
|---|---|
| 10.64.22.139 | |
| 10.64.17.105 | cypick-02-addison |
| 10.64.20.73 | has autobag directory |
| 10.64.20.72 | |
| 10.64.23.5 | |
| 10.64.17.184 | |
| 10.64.18.42 | |
| 10.64.22.187 | |
| 10.64.22.245 | |
| 10.64.7.39 | has robot on 192.168.203.105 (UR10e via second NIC) |

VPN connection "ashley" required to reach these (OpenVPN, split tunnel configured for 10.64.0.0/16).
REMOTE_MACHINES_MD

# ---- 4. System dependencies check ----
echo "[4/4] Checking dependencies..."

MISSING=""

if ! command -v claude &>/dev/null; then
  MISSING="$MISSING\n  - claude (npm install -g @anthropic-ai/claude-code)"
fi

if ! command -v gh &>/dev/null; then
  MISSING="$MISSING\n  - gh (sudo apt install gh)"
fi

if ! command -v sshpass &>/dev/null; then
  MISSING="$MISSING\n  - sshpass (sudo apt install sshpass)"
fi

if ! command -v ros2 &>/dev/null; then
  MISSING="$MISSING\n  - ros2 (ROS2 Humble not found — source /opt/ros/humble/setup.bash)"
fi

if ! python3 -c "import flask" &>/dev/null; then
  MISSING="$MISSING\n  - flask (pip3 install flask)"
fi

if ! python3 -c "import cv2" &>/dev/null; then
  MISSING="$MISSING\n  - opencv (pip3 install opencv-python-headless)"
fi

if ! python3 -c "import requests" &>/dev/null; then
  MISSING="$MISSING\n  - requests (pip3 install requests)"
fi

if ! python3 -c "import psutil" &>/dev/null; then
  MISSING="$MISSING\n  - psutil (pip3 install psutil)"
fi

echo ""
echo "=== Setup Complete ==="
echo ""
echo "Claude Code configuration written to $CLAUDE_DIR"
echo "  - settings.json          (defaultMode: acceptEdits)"
echo "  - settings.local.json    (all tools allowed)"
echo "  - project memory         (remote machine credentials)"
echo ""

if [ -n "$MISSING" ]; then
  echo "WARNING: Missing dependencies:"
  echo -e "$MISSING"
  echo ""
  echo "Install them, then run: claude"
else
  echo "All dependencies found. Run: claude"
fi
