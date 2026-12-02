#!/bin/sh
# Host-side checks: the rounded reading for every minute, and the layout on
# every platform, full and short. Compiles the same headers the watch uses.
set -eu
cd "$(dirname "$0")/.."

CC="${CC:-cc}"
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

build() {
  "$CC" -std=c11 -Wall -Wextra -Werror -Isrc/c "$1" -o "$2"
}

build test/test_stage.c "$TMP/test_stage"
build test/test_geometry.c "$TMP/test_geometry"

"$TMP/test_stage"
"$TMP/test_geometry"
node scripts/config-page.js --check
