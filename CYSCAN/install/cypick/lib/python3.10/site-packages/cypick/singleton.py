"""Ensure only one instance of a node runs at a time using file locks."""

import fcntl
import sys
import os
import rclpy.logging

_lock_fp = None

def acquire_lock(name=None):
    """Acquire a lock file for the calling script. Exits if another instance is running."""
    global _lock_fp
    if name is None:
        name = os.path.splitext(os.path.basename(sys.argv[0]))[0]
    lock_path = f"/tmp/cypick_{name}.lock"
    _lock_fp = open(lock_path, 'w')
    try:
        fcntl.flock(_lock_fp, fcntl.LOCK_EX | fcntl.LOCK_NB)
        _lock_fp.write(str(os.getpid()))
        _lock_fp.flush()
    except BlockingIOError:
        rclpy.logging.get_logger(name).error("Another instance is already running. Exiting.")
        sys.exit(1)
