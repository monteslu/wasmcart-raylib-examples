#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
export EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1
scripts/rules.sh
scripts/expedition.sh
for game in brine sunskip moth court road rink rainbow keyout race circuit reef doubles hydro neon wildwood crystal starbreaker ironworks; do
    node scripts/test.mjs "$game"
done
node scripts/browser.mjs
node test/flight.mjs
node test/gardens.mjs
node test/dive.mjs
node test/missions.mjs
node test/ink.mjs
node test/starfall.mjs
