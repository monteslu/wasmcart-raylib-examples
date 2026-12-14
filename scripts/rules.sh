#!/usr/bin/env bash
set -eu
mkdir -p .work
for game in court sunskip moth brine reef circuit race doubles; do
 source=$game
 case "$game" in race) source=sunskip;; doubles) source=court;; esac
 cc -std=c11 -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections \
   -I"${SDK:-../wasmcart-raylib}/platform" -I"${SDK:-../wasmcart-raylib}/.deps/raylib-6.2/src" -I games -D"${game^^}" -DGAME="\"$source.c\"" \
   test/rules.c -lm -o ".work/test-$game"
 ".work/test-$game"
done
