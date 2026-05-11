#!/usr/bin/env python3
"""
Resource monitor node — tracks CPU and memory usage of all cypick processes.

Publishes:
  /diagnostics                DiagnosticArray   (standard ROS2 diagnostics)
  /resource_monitor/snapshot  String            (JSON blob for dashboard/API)

Alerts via logger.warn when:
  - Any node RSS exceeds rss_warn_mb
  - Any node CPU exceeds cpu_warn_pct
  - Total workspace RSS exceeds total_rss_warn_mb

Config section in system_config.yaml (optional — sane defaults built in):

  resource_monitor:
    poll_rate_hz: 1.0
    rss_warn_mb: 500
    cpu_warn_pct: 90.0
    total_rss_warn_mb: 2000
    leak_window_samples: 60
    leak_growth_mb: 50
"""

import json
import os

import psutil
import rclpy
import yaml
from diagnostic_msgs.msg import DiagnosticArray, DiagnosticStatus, KeyValue
from rclpy.node import Node
from std_msgs.msg import String

from cypick.version import log_version_banner


# Process names we care about (matched against cmdline or process name)
_KNOWN_NODES = [
    'system_monitor',
    'robot_server',
    'detection_server',
    'best_pick_server',
    'line_item',
    'api_node',
    'light_button_plc_controller',
    'ur_rtde_bridge',
    'resource_monitor',
]


def _match_node_name(proc):
    """Return the cypick node name if this process is one, else None."""
    try:
        cmdline = ' '.join(proc.cmdline())
    except (psutil.NoSuchProcess, psutil.AccessDenied):
        return None
    for name in _KNOWN_NODES:
        if name in cmdline:
            return name
    return None


class ResourceMonitor(Node):

    def __init__(self):
        super().__init__('resource_monitor')
        log_version_banner(self)

        # Load optional config
        cfg = self._load_config()
        self.poll_rate_hz = cfg.get('poll_rate_hz', 1.0)
        self.rss_warn_mb = cfg.get('rss_warn_mb', 500)
        self.cpu_warn_pct = cfg.get('cpu_warn_pct', 90.0)
        self.total_rss_warn_mb = cfg.get('total_rss_warn_mb', 2000)
        self.leak_window = cfg.get('leak_window_samples', 60)
        self.leak_growth_mb = cfg.get('leak_growth_mb', 50)

        # Publishers
        self.diag_pub = self.create_publisher(DiagnosticArray, '/diagnostics', 10)
        self.snapshot_pub = self.create_publisher(String, '~/snapshot', 10)

        # State: pid -> psutil.Process cache, rss history per node
        self._proc_cache = {}       # pid -> psutil.Process
        self._rss_history = {}      # node_name -> [rss_mb, ...]

        # Timer
        self.create_timer(1.0 / self.poll_rate_hz, self._poll)
        self.get_logger().info(
            f'Resource monitor started at {self.poll_rate_hz} Hz '
            f'(warn: RSS>{self.rss_warn_mb} MB, CPU>{self.cpu_warn_pct}%)'
        )

    def _load_config(self):
        try:
            from ament_index_python.packages import get_package_share_directory
            path = os.path.join(
                get_package_share_directory('cypick'), 'config', 'system_config.yaml'
            )
            with open(path, 'r') as f:
                return yaml.safe_load(f).get('resource_monitor', {})
        except Exception:
            return {}

    # ------------------------------------------------------------------
    def _poll(self):
        """Periodic callback: scan processes, publish diagnostics."""
        snapshots = {}
        diag_statuses = []
        total_rss_mb = 0.0

        # Refresh process list
        for proc in psutil.process_iter(['pid', 'name', 'cmdline']):
            node_name = _match_node_name(proc)
            if node_name is None:
                continue

            pid = proc.pid
            # Cache Process object for cpu_percent continuity
            if pid not in self._proc_cache:
                self._proc_cache[pid] = proc

            try:
                mem = proc.memory_info()
                rss_mb = mem.rss / (1024 * 1024)
                cpu_pct = proc.cpu_percent(interval=None)  # non-blocking (needs prior call)
            except (psutil.NoSuchProcess, psutil.AccessDenied):
                continue

            total_rss_mb += rss_mb

            # Track RSS history for leak detection
            hist = self._rss_history.setdefault(node_name, [])
            hist.append(rss_mb)
            if len(hist) > self.leak_window:
                hist.pop(0)

            # Determine health level
            level = DiagnosticStatus.OK
            warnings = []

            if rss_mb > self.rss_warn_mb:
                level = DiagnosticStatus.WARN
                warnings.append(f'RSS {rss_mb:.0f} MB > {self.rss_warn_mb} MB')

            if cpu_pct > self.cpu_warn_pct:
                level = max(level, DiagnosticStatus.WARN)
                warnings.append(f'CPU {cpu_pct:.1f}% > {self.cpu_warn_pct}%')

            # Leak detection: if window is full, compare first vs last quarter
            if len(hist) >= self.leak_window:
                quarter = self.leak_window // 4
                early_avg = sum(hist[:quarter]) / quarter
                late_avg = sum(hist[-quarter:]) / quarter
                growth = late_avg - early_avg
                if growth > self.leak_growth_mb:
                    level = max(level, DiagnosticStatus.WARN)
                    warnings.append(
                        f'Possible leak: RSS grew {growth:.0f} MB over {self.leak_window} samples'
                    )

            if warnings:
                self.get_logger().warn(f'[{node_name}] ' + '; '.join(warnings))

            # Build diagnostic status
            diag_statuses.append(DiagnosticStatus(
                level=level,
                name=f'cypick/{node_name}',
                message='OK' if not warnings else '; '.join(warnings),
                values=[
                    KeyValue(key='pid', value=str(pid)),
                    KeyValue(key='rss_mb', value=f'{rss_mb:.1f}'),
                    KeyValue(key='cpu_pct', value=f'{cpu_pct:.1f}'),
                ],
            ))

            snapshots[node_name] = {
                'pid': pid,
                'rss_mb': round(rss_mb, 1),
                'cpu_pct': round(cpu_pct, 1),
                'status': 'OK' if not warnings else '; '.join(warnings),
            }

        # Total workspace check
        if total_rss_mb > self.total_rss_warn_mb:
            self.get_logger().warn(
                f'Total cypick RSS {total_rss_mb:.0f} MB > {self.total_rss_warn_mb} MB'
            )

        # Publish diagnostics
        diag_msg = DiagnosticArray()
        diag_msg.header.stamp = self.get_clock().now().to_msg()
        diag_msg.status = diag_statuses
        self.diag_pub.publish(diag_msg)

        # Publish JSON snapshot
        snapshot_data = {
            'total_rss_mb': round(total_rss_mb, 1),
            'nodes': snapshots,
        }
        self.snapshot_pub.publish(String(data=json.dumps(snapshot_data)))

        # Prune dead processes from cache
        alive_pids = {s['pid'] for s in snapshots.values()}
        dead = [pid for pid in self._proc_cache if pid not in alive_pids]
        for pid in dead:
            del self._proc_cache[pid]


def main(args=None):
    rclpy.init(args=args)
    node = ResourceMonitor()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
