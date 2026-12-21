#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
export SDK=${SDK:-../wasmcart-raylib}
export VERSION=1.5.0
if (( $# == 0 )); then set -- road rainbow rink keyout brine moth sunskip court reef circuit hydro neon wildwood crystal starbreaker ironworks; fi
for NAME; do
  case "$NAME" in road|rainbow|rink|keyout) VERSION=1.0.0;; *) VERSION=1.5.0;; esac
  export NAME WIDTH=1920 HEIGHT=1080 PLAYERS=1 AUTHOR=monteslu TITLE DESCRIPTION ASSETS=games/$NAME
  export CPPFLAGS=-fno-exceptions
  controls=dpad,a,b,start
  files=(games/$NAME.c)
  case "$NAME" in
    road) TITLE='What the Road Brings'; AUTHOR=Captain4LK; DESCRIPTION='Race the clock through the hills. Hit the boost strips and stay on the asphalt.'
      WIDTH=640 HEIGHT=480 ASSETS=ports/road/assets
      files=(ports/road/src/*.c);;
    rainbow) WIDTH=800 HEIGHT=450 TITLE='Rainbow Bullet'; AUTHOR=Bigfoot71; DESCRIPTION='Weave between waves and hold fire to chase a new high score.'
      controls=dpad,a,start ASSETS=ports/rainbow/assets; files=(ports/rainbow/src/*.c);;
    rink) TITLE='Rink Slider'; AUTHOR='Douglas Elias'; DESCRIPTION='Slide a platform onto the center square before your rivals do. Play hotseat or challenge the computer.'
      controls=dpad,a,start WIDTH=1280 HEIGHT=720 ASSETS=ports/rink/assets; files=(ports/rink/main.cpp);;
    keyout) TITLE=Keyout; AUTHOR=svn; DESCRIPTION='Connect pairs of letters to bounce a ball through an ever changing wall.'
      controls=dpad,a,b WIDTH=490 HEIGHT=500 ASSETS=''; files=(ports/keyout/src/*.cpp);;
    brine) TITLE='Brine & Brass'; DESCRIPTION='Evade a leviathan, leave the sub and recover six lost divers from a sunken garden.';;
    moth) TITLE='Mothlight'; DESCRIPTION='Link flowers across twelve gardens or fly silk loops around lilies on four moonlit ponds.';;
    sunskip) TITLE=Sunskip; DESCRIPTION='Fight fires and winch survivors aboard, fly a slalom or race four gliders in split screen.'; PLAYERS=4;;
    court) TITLE='Comet Court'; DESCRIPTION='Drop a Starfall mid-flight or set up a teammate for a smash. First to seven wins.'; PLAYERS=4;;
    reef) TITLE='Reef Raiders'; DESCRIPTION='Paint the reef with four ink powers or steal a crown from your rivals.'; PLAYERS=4;;
    circuit) TITLE='Circuit Panic'; DESCRIPTION='Bring down Mantis together or reverse live rails in a hovercraft showdown.'; PLAYERS=4;;
    hydro) TITLE='Hydro Rush'; DESCRIPTION='Draft Vega, roll a twin-jet hydroplane over six ramps and race for gold.';;
    neon) TITLE='Neon Pursuit'; DESCRIPTION='Rob vaults, intercept a drone or steal evidence and decide who gets it in Port Coral.';;
    wildwood) TITLE='Wildwood'; DESCRIPTION='Play as a fox, hare, badger, owl and fawn to break the curse on Alder.';;
    crystal) TITLE='Crystal Depths'; DESCRIPTION='Wade through drowned ruins, solve shrines and face the vault hydra.';;
    starbreaker) TITLE='Starbreaker'; DESCRIPTION='Fly freely between towers, hunt three squadrons and board the flagship to destroy its reactor.';;
    ironworks) TITLE='Ironworks'; DESCRIPTION='Demolish the foundry with a magnetic cannon and break the rotor core.';;
    *) echo "Unknown game $NAME" >&2; exit 1;;
  esac
  if [[ "$ASSETS" == games/* ]]; then
    if [[ ${CAPTURE_ART:-0} == 1 ]]; then
      CPPFLAGS+=" -DCAPTURE_ART -DPHOTO_GAME=\"$NAME.c\""
      files=(games/print.c)
      ASSET_DIR=".work/print/$NAME"
    else
      ASSET_DIR=".work/assets/$NAME"
    fi
    mkdir -p "$ASSET_DIR"
    if [[ ${CAPTURE_ART:-0} == 1 ]]; then
      cp ports/rink/assets/fonts/rowdies* "$ASSET_DIR/"
    fi
    cp games/light.fs games/bloom.fs "$ASSETS/theme.ogg" ports/rink/assets/fonts/russo* "$ASSET_DIR/"
    case "$NAME" in
      hydro|neon|wildwood|crystal|starbreaker|ironworks)
        controls=dpad,left_stick,a,b,start
        VERSION=1.0.0
        for shader in "$ASSETS"/*.vs "$ASSETS"/*.fs; do
          if [[ -f "$shader" ]]; then cp "$shader" "$ASSET_DIR/"; fi
        done;;
    esac
    if [[ $NAME == ironworks ]]; then controls=dpad,left_stick,a,b,x,start; fi
    if [[ $NAME == hydro ]]; then controls=dpad,left_stick,a,b,x,y,start; fi
    if [[ $NAME == wildwood ]]; then controls=dpad,left_stick,right_stick,a,b,x,y,l,start; fi
    if [[ $NAME == starbreaker ]]; then controls=dpad,left_stick,right_stick,a,b,x,y,l,r,start; fi
    if [[ $NAME == neon ]]; then
      controls=dpad,left_stick,right_stick,a,b,x,y,l,r,start
      cp "$ASSETS/palm.ogg" "$ASSETS/breaks.ogg" "$ASSET_DIR/"
    fi
    if [[ $NAME == crystal ]]; then controls=dpad,left_stick,a,b,x,y,r,start; cp "$ASSETS/hydra.ogg" "$ASSET_DIR/"; fi
    if [[ $NAME == circuit ]]; then controls=dpad,left_stick,a,b,x,start; cp "$ASSETS/arc.fs" "$ASSET_DIR/"; fi
    if [[ $NAME == moth ]]; then controls=dpad,left_stick,a,b,x,start; cp "$ASSETS/pond.fs" "$ASSET_DIR/"; fi
    if [[ $NAME == court ]]; then controls=dpad,left_stick,a,b,x,start; cp "$ASSETS/cosmos.fs" "$ASSET_DIR/"; fi
    scene=$ASSETS/scene.jpg
    if [[ $NAME == reef ]]; then controls=dpad,left_stick,a,b,x,start; cp "$ASSETS/ink.fs" "$ASSET_DIR/"; rm -f "$ASSET_DIR/scene.jpg"; fi
    if [[ $NAME == moth || $NAME == court ]]; then
      rm -f "$ASSET_DIR/scene.jpg"
    elif [[ -f $scene ]]; then cp "$scene" "$ASSET_DIR/"; fi
    if [[ -f "$ASSETS/match.ogg" ]]; then cp "$ASSETS/match.ogg" "$ASSET_DIR/"; fi
    if [[ $NAME == sunskip ]]; then
      controls=dpad,left_stick,a,b,x,l,r,start
      cp games/horizon.fs "$ASSETS"/*.{vs,fs} "$ASSETS/story.ogg" "$ASSET_DIR/"
    elif [[ $NAME == brine ]]; then
      controls=dpad,left_stick,a,b,x,y,start
      cp "$ASSETS"/*.fs "$ASSETS/story.ogg" "$ASSET_DIR/"
    fi
    ASSETS=$ASSET_DIR
  fi
  "$SDK/scripts/cart.sh" "${files[@]}"
  args=()
  if [[ -n "$ASSETS" ]]; then args+=(--assets "$ASSETS"); fi
  if [[ -f art/$NAME/art.json && ${CAPTURE_ART:-0} != 1 ]]; then args+=(--art "art/$NAME"); fi
  "$SDK/node_modules/.bin/wasmcart-pack" --wasm "dist/$NAME.wasm" -o "dist/$NAME.wasc" \
    --title "$TITLE" --description "$DESCRIPTION" --author "$AUTHOR" --players "$PLAYERS" \
    --version "$VERSION" --width "$WIDTH" --height "$HEIGHT" --controls "$controls" "${args[@]}"
done
