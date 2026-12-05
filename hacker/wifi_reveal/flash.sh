#!/usr/bin/env bash
# Build and flash wifi_reveal to the ESP32-C3. Boots idle (transmits nothing);
# arm over serial with 'A'/'s', stop with 'X'/'x', status with '?'.
#
#   ./flash.sh            # compile + upload to the first ESP32 port
#   PORT=/dev/cu.xxx ./flash.sh
#   ./flash.sh --compile  # compile only, no upload
set -euo pipefail
cd "$(dirname "$0")"

FQBN="esp32:esp32:esp32c3:CDCOnBoot=cdc"
# Core 4.0.0 ships ieee80211_raw_frame_sanity_check as a hard symbol; our
# override must win at link time so raw beacons are allowed out.
LINK_FLAG="compiler.c.elf.extra_flags=-Wl,--allow-multiple-definition"

arduino-cli compile --fqbn "$FQBN" --build-property "$LINK_FLAG" .

if [[ "${1:-}" == "--compile" ]]; then
  echo "compiled only."; exit 0
fi

PORT="${PORT:-$(arduino-cli board list 2>/dev/null | awk '/esp32/{print $1; exit}')}"
if [[ -z "${PORT:-}" ]]; then
  echo "No ESP32 port found. Plug it in or set PORT=/dev/cu.xxx" >&2; exit 1
fi
echo "Uploading to $PORT ..."
arduino-cli upload -p "$PORT" --fqbn "$FQBN" .
echo "Done. Firmware is idle until armed (serial 'A'/'s')."
