#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
mkdir -p .work
if (( $# == 0 )); then set -- hydro neon wildwood crystal starbreaker ironworks; fi
for game; do
    cc -std=c11 -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections \
        -I"${SDK:-../wasmcart-raylib}/platform" -I"${SDK:-../wasmcart-raylib}/.deps/raylib-6.2/src" \
        -I games -DGAME="\"$game.c\"" -DCHECK="\"$game.h\"" \
        test/expedition.c -lm -o ".work/test-$game"
    ".work/test-$game"
done
