#!/bin/bash
# Capture the store screenshots for the four styles, exact display size.
#
# The store wants native resolution, unframed: aplite/basalt/diorite/flint
# 144x168, chalk 180x180, emery 200x228, gabbro 260x260. No --scale here;
# images/ holds the 2x files the READMEs use.
#
# 10:10 is the concept-sheet pose. The date is pinned to 2027-11-16, a Tuesday,
# so the date-below style reads "TUE 16" exactly as the sheet does. Red is the
# default style and leads the colour set; on the 1-bit screens it renders black,
# so those platforms get the red-fallback, inverted and below shots.
#
# The style is sent after the install: the app is already running and the
# message persists the choice and redraws. The id is read from
# build/js/message_keys.json rather than hardcoded.
#
#   scripts/capture-screenshots.sh
set -uo pipefail
cd "$(dirname "$0")/.." || exit 1

export PATH="$HOME/.local/share/uv/tools/pebble-tool/bin:$PATH"

OUT=screenshots
VERSION=$(python3 -c 'import json;print(json.load(open("package.json"))["version"])')
PBW=build/bauhaus.pbw
KEYS=build/js/message_keys.json
DATE=2027-11-16

mkdir -p "$OUT"
[ -f "$PBW" ] || { echo "build first: $PBW is missing" >&2; exit 1; }
[ -f "$KEYS" ] || { echo "build first: $KEYS is missing" >&2; exit 1; }
STYLE_ID=$(python3 -c 'import json;print(json.load(open("build/js/message_keys.json"))["Style"])')

say() { echo "[$(date +%H:%M:%S)] $*"; }

shot() { # platform style name
  local p=$1 style=$2 name=$3
  local file="$OUT/${p}_${VERSION}_${name}.png"
  local ts
  ts=$(date -u -d "$DATE 10:10:00" +%s)

  pebble install --emulator "$p" "$PBW" >/dev/null 2>&1 \
    || { say "install failed: $p"; return 1; }
  sleep 2
  pebble emu-set-time --emulator "$p" "$ts" >/dev/null 2>&1 \
    || { say "set-time failed: $p"; return 1; }
  pebble send-app-message --emulator "$p" --int "$STYLE_ID=$style" >/dev/null 2>&1
  sleep 1
  pebble screenshot --no-open --emulator "$p" "$file" >/dev/null 2>&1 \
    || { say "screenshot failed: $file"; return 1; }
  say "ok $file"
}

for p in aplite basalt flint chalk diorite emery gabbro; do
  case "$p" in
    aplite|diorite)
      # Red is the default but has no colour here; the red style renders black.
      shot "$p" 1 "1-red-fallback" || continue
      shot "$p" 2 "2-inverted" || continue
      shot "$p" 3 "3-below"
      ;;
    *)
      shot "$p" 1 "1-red" || continue
      shot "$p" 0 "2-black" || continue
      shot "$p" 2 "3-inverted" || continue
      shot "$p" 3 "4-below"
      ;;
  esac
done
say done
