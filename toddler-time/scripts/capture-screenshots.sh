#!/bin/sh
# Capture the Basalt store set at exact display size (144x168, no --scale).
# The emulator keeps its flash, so the stage is sent explicitly before each
# pose. Run from anywhere.
set -eu
cd "$(dirname "$0")/.."

export PATH="$HOME/.local/share/uv/tools/pebble-tool/bin:$PATH"

mkdir -p screenshots
pebble install --emulator basalt >/dev/null

send_stage() {
  pebble send-app-message --emulator basalt --int 10000="$1" >/dev/null 2>&1
  sleep 0.5
}

shot() { # stage, utc time, file name
  send_stage "$1"
  pebble emu-set-time --emulator basalt --utc "$2" >/dev/null 2>&1
  sleep 0.8
  pebble screenshot --no-open --emulator basalt "screenshots/$3" >/dev/null 2>&1
  echo "screenshots/$3"
}

shot 0 15:00:00 basalt_0.1.0_three-o-clock.png
shot 1 15:15:00 basalt_0.1.0_quarter-past-pie.png
shot 2 15:30:00 basalt_0.1.0_half-past.png
shot 2 15:45:00 basalt_0.1.0_quarter-to.png
shot 3 15:50:00 basalt_0.1.0_ten-to.png
shot 4 15:05:00 basalt_0.1.0_five-past.png

send_stage 0
