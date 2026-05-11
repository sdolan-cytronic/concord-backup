#!/usr/bin/env python3
"""
Build-time and runtime version information for the cypick autobag package.

Version is the single source of truth.
Every node imports this module to log a startup banner and expose version as a
read-only ROS parameter and diagnostics field.
"""

import subprocess
import datetime

# -- Semantic version (bump here on release) -----------------------------------
MAJOR = 1
MINOR = 0
PATCH = 0
VERSION = f'{MAJOR}.{MINOR}.{PATCH}'

# -- Build metadata (populated at import time) ---------------------------------
def _git_sha() -> str:
    try:
        return subprocess.check_output(
            ['git', 'rev-parse', '--short=8', 'HEAD'],
            stderr=subprocess.DEVNULL,
        ).decode().strip()
    except Exception:
        return 'unknown'

GIT_SHA = _git_sha()
BUILD_TIME = datetime.datetime.now(datetime.timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')
BUILD_STRING = f'{VERSION}+{GIT_SHA}.{BUILD_TIME}'

# -- Banner helper -------------------------------------------------------------
BANNER = (
    f'\n'
    f'  +----------------------------------------------+\n'
    f'  |  cypick-autobag  v{VERSION:<24s}  |\n'
    f'  |  sha     {GIT_SHA:<34s}  |\n'
    f'  |  built   {BUILD_TIME:<34s}  |\n'
    f'  +----------------------------------------------+'
)


def log_version_banner(node):
    """Log the version banner and declare read-only version params on a ROS2 Node."""
    for line in BANNER.split('\n'):
        if line.strip():
            node.get_logger().info(line)

    # Read-only ROS parameters (declare once)
    from rcl_interfaces.msg import ParameterDescriptor
    ro = ParameterDescriptor(read_only=True)
    node.declare_parameter('version', VERSION, ro)
    node.declare_parameter('build_string', BUILD_STRING, ro)
    node.declare_parameter('git_sha', GIT_SHA, ro)
    node.declare_parameter('build_time', BUILD_TIME, ro)


def log_version_banner_plain(logger_func):
    """Log the version banner using a plain logger function (for non-Node contexts like api_node)."""
    for line in BANNER.split('\n'):
        if line.strip():
            logger_func(line)
