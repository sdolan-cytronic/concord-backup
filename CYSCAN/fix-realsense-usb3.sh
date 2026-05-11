#!/usr/bin/env bash
set -euo pipefail

if [[ $EUID -ne 0 ]]; then
    echo "Run as root: sudo bash $0"
    exit 1
fi

UDEV_RULE="/etc/udev/rules.d/99-realsense-usb3.rules"
GRUB_FILE="/etc/default/grub"

echo "=== Installing udev rule ==="
cat > "$UDEV_RULE" <<'RULE'
# Intel RealSense D415 (8086:0ad3) - force USB 3.0
# Disable autosuspend so the device never power-cycles into USB 2.0
ACTION=="add", SUBSYSTEM=="usb", ATTR{idVendor}=="8086", ATTR{idProduct}=="0ad3", ATTR{power/autosuspend}="-1", ATTR{power/control}="on"

# If the camera enumerates on a USB 2.0 bus (speed 480), force a reset
# so it re-enumerates at SuperSpeed on the USB 3.0 companion bus
ACTION=="add", SUBSYSTEM=="usb", ATTR{idVendor}=="8086", ATTR{idProduct}=="0ad3", ATTR{speed}=="480", RUN+="/bin/bash -c 'echo 0 > /sys%p/authorized && sleep 1 && echo 1 > /sys%p/authorized'"
RULE
echo "  Written: $UDEV_RULE"

udevadm control --reload-rules
udevadm trigger
echo "  udev rules reloaded"

echo ""
echo "=== Disabling USB autosuspend (kernel parameter) ==="
if grep -q "usbcore.autosuspend=-1" "$GRUB_FILE"; then
    echo "  Already in GRUB config, skipping"
else
    sed -i 's/^GRUB_CMDLINE_LINUX_DEFAULT="\(.*\)"/GRUB_CMDLINE_LINUX_DEFAULT="\1 usbcore.autosuspend=-1"/' "$GRUB_FILE"
    update-grub
    echo "  Added to GRUB — takes effect after reboot"
fi

echo ""
echo "=== Applying runtime settings (immediate) ==="
echo -1 > /sys/module/usbcore/parameters/autosuspend
echo "  Global autosuspend disabled"

# Apply to RealSense if currently connected
for dev in /sys/bus/usb/devices/*/; do
    if [[ -f "$dev/idVendor" && -f "$dev/idProduct" ]]; then
        vendor=$(cat "$dev/idVendor")
        product=$(cat "$dev/idProduct")
        if [[ "$vendor" == "8086" && "$product" == "0ad3" ]]; then
            echo "on" > "$dev/power/control"
            echo "  Autosuspend disabled for $(basename "$dev")"
        fi
    fi
done

echo ""
echo "=== Verification ==="
echo -n "Global autosuspend: "
cat /sys/module/usbcore/parameters/autosuspend

echo ""
echo "RealSense USB status:"
lsusb -t | grep -B1 -A5 "5000M" && echo "  OK: Running at USB 3.0" || echo "  WARNING: Not detected at USB 3.0 — replug the camera"

echo ""
echo "Done. Reboot recommended for GRUB changes to take effect."
