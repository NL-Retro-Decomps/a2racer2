#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The a2racer2 contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Stand-in "race" for testing a2menu's loop headless: a2view on autopilot,
# saving its results to Game.ini as a real race does.
#   a2menu <datadir> --race tools/race-autopilot.sh
ROOT=$(cd "$(dirname "$0")/.." && pwd)
exec "$ROOT/port/build/a2view" "$1" "$2" --drive-test --autopilot --no-cops --no-clock --save --no-sound
