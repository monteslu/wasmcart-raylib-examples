#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
export SDK=${SDK:-../wasmcart-raylib}
export VERSION=1.1.0
if (( $# == 0 )); then set -- road rainbow rink keyout brine moth sunskip court doubles race reef circuit; fi
for NAME; do
  case "$NAME" in road|rainbow|rink|keyout) VERSION=1.0.0;; *) VERSION=1.1.0;; esac
  export NAME WIDTH=800 HEIGHT=450 PLAYERS=1 AUTHOR=monteslu TITLE DESCRIPTION ASSETS=games/$NAME
  export CPPFLAGS=-fno-exceptions
  controls=dpad,a,b,start
  files=(games/$NAME.c)
  case "$NAME" in
    road) TITLE='What the Road Brings'; AUTHOR=Captain4LK; DESCRIPTION='Race the clock through the hills. Hit the boost strips and stay on the asphalt.'
      WIDTH=640 HEIGHT=480 ASSETS=ports/road/assets
      files=(ports/road/src/*.c);;
    rainbow) TITLE='Rainbow Bullet'; AUTHOR=Bigfoot71; DESCRIPTION='Weave between waves and hold fire to chase a new high score.'
      controls=dpad,a,start ASSETS=ports/rainbow/assets; files=(ports/rainbow/src/*.c);;
    rink) TITLE='Rink Slider'; AUTHOR='Douglas Elias'; DESCRIPTION='Slide a platform onto the center square before your rivals do. Play hotseat or challenge the computer.'
      controls=dpad,a,start WIDTH=1280 HEIGHT=720 ASSETS=ports/rink/assets; files=(ports/rink/main.cpp);;
    keyout) TITLE=Keyout; AUTHOR=svn; DESCRIPTION='Connect pairs of letters to bounce a ball through an ever changing wall.'
      controls=dpad,a,b WIDTH=490 HEIGHT=500 ASSETS=''; files=(ports/keyout/src/*.cpp);;
    brine) TITLE='Brine & Brass'; DESCRIPTION='Salvage pearls from a glowing reef and surface before your air runs out.';;
    moth) TITLE='Mothlight'; DESCRIPTION='Rotate the branches and awaken every lantern in a twilight garden.';;
    sunskip) TITLE=Sunskip; DESCRIPTION='Fly a low altitude slalom through a floating archipelago.';;
    court) TITLE='Comet Court'; DESCRIPTION='Jump and dash to return a blazing comet against a friend or the computer.'; PLAYERS=2;;
    doubles) TITLE='Comet Court Doubles'; DESCRIPTION='Team up in pairs for a first-to-seven volley with charged team returns.'; PLAYERS=4;;
    race) TITLE='Sunskip Racing'; DESCRIPTION='Race four gliders through a split-screen island course. Catch boost rings to outrun the pack.'; PLAYERS=4;;
    reef) TITLE='Reef Raiders'; DESCRIPTION='Grab pearls, disrupt rival divers and bank the richest haul before sunset.'; PLAYERS=4;;
    circuit) TITLE='Circuit Panic'; DESCRIPTION='Dodge live circuits, jump the current and survive a shrinking electrical arena.'; PLAYERS=4;;
    *) echo "Unknown game $NAME" >&2; exit 1;;
  esac
  if [[ "$ASSETS" == games/* ]]; then
    mkdir -p ".work/assets/$NAME"
    cp games/light.fs "$ASSETS/theme.ogg" ports/rink/assets/fonts/russo* ".work/assets/$NAME/"
    if [[ "$NAME" == race || "$NAME" == sunskip ]]; then cp games/horizon.fs ".work/assets/$NAME/"; fi
    ASSETS=.work/assets/$NAME
  fi
  "$SDK/scripts/cart.sh" "${files[@]}"
  args=()
  if [[ -n "$ASSETS" ]]; then args+=(--assets "$ASSETS"); fi
  if [[ -d art/$NAME ]]; then args+=(--art "art/$NAME"); fi
  "$SDK/node_modules/.bin/wasmcart-pack" --wasm "dist/$NAME.wasm" -o "dist/$NAME.wasc" \
    --title "$TITLE" --description "$DESCRIPTION" --author "$AUTHOR" --players "$PLAYERS" \
    --version "$VERSION" --width "$WIDTH" --height "$HEIGHT" --controls "$controls" "${args[@]}"
done
