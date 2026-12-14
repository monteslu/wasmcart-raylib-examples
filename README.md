# WASMCart raylib examples

[![Eight cartridges](https://github.com/monteslu/wasmcart-raylib-examples/actions/workflows/carts.yml/badge.svg)](https://github.com/monteslu/wasmcart-raylib-examples/actions/workflows/carts.yml)

Four original games in C and four public-domain games ported from C and C++. Each builds as a standalone [WASMCart](https://wasmcart.org) cartridge with [wasmcart-raylib](https://github.com/wasmcart/wasmcart-raylib) and raylib 6.2.

**[Download the eight cartridges](https://github.com/monteslu/wasmcart-raylib-examples/releases/latest)**. Open a `.wasc` file in a GLES-capable WASMCart player. With Node 24 and a desktop display, try `npx --yes --package wasmcart@0.46.1 wasmcart-play brine.wasc` from your downloads folder.

## Originals

| [Brine & Brass](games/brine.c) | [Sunskip](games/sunskip.c) |
|---|---|
| ![A yellow sub exploring a reef](art/brine/screenshot-2.png) | ![Flying through island gates](art/sunskip/screenshot-3.png) |
| [Mothlight](games/moth.c) | [Comet Court](games/court.c) |
| ![Turning branches in a garden](art/moth/screenshot-2.png) | ![A volley over a neon city](art/court/screenshot-3.png) |

Use the D-pad or arrows, **A** or Space, **B** or X, and **Start** or Enter. Press Start to pause, then A to resume or B to return to the title. Finished runs save a personal best in the cart's save storage.

* **Brine & Brass** — Dive through five reefs. Press A for a burst of speed and B to stun the jellyfish. Return to the striped buoy to bank pearls and refill your tank. Delivering multiple pearls together earns a bonus. Running out of air costs a life and drops your unbanked cargo.
* **Sunskip** — Steer through 36 rings. Up climbs. A boosts for double points and B slows the glider. Both consume fuel. Five consecutive hits repair a point of hull damage. The reticle turns mint when you are lined up.
* **Mothlight** — Connect all flowers to the red root in 12 gardens. Move the moth and press A to rotate a tile. Tap B to undo. Hold B to find a tile that differs from the generated solution. You can solve it any way that connects the whole garden.
* **Comet Court** — Choose A for a CPU match or Start for a local match on two controllers. Move left or right, jump with A and dash with B to hit a faster return. Land the comet on the other half seven times. Player two can also use A/D to move, W to jump and S to dash. The score tracks Mint's points and rally bonuses.

## Ports

| [What the Road Brings](ports/road) | [Rink Slider](ports/rink) |
|---|---|
| ![Racing through Dream-Land](art/road/screenshot-3.png) | ![Sliding a tile on the ice](art/rink/screenshot-2.png) |
| [Rainbow Bullet](ports/rainbow) | [Keyout](ports/keyout) |
| ![A field of neon triangles](art/rainbow/screenshot-2.png) | ![A letter paddle and colored bricks](art/keyout/screenshot-1.png) |

* **[What the Road Brings](https://github.com/Captain4LK/what_the_road_brings)** by [Lukas Holzbeierlein (Captain4LK)](https://github.com/Captain4LK) — Confirm Play and the track with A or Enter. Race three laps of Dream-Land. Steer with left/right, accelerate with A or Up and brake with B or Down. Start or Enter pauses.
* **[Rink Slider](https://github.com/douglasselias/rink-slider)** by [Douglas S. Elias](https://github.com/douglasselias) — Pick two to four players and the number of computer opponents. Pass one controller between human turns. Walk on adjacent tiles with the D-pad or WASD. A or Space selects the platform under you. Slide it in a direction until it stops. Finish a slide on the center X to win. Start or Enter pauses.
* **[Rainbow Bullet](https://github.com/Bigfoot71/Rainbow-Bullet)** by [Bigfoot71](https://github.com/Bigfoot71) — Move left/right and hold A or Space to fire. Start or P pauses. The best score survives a restart on hosts with saves.
* **[Keyout](https://github.com/7Games/keyout)** by [svn (7Games)](https://github.com/7Games) — Type two different letters or move the gold cursor with the D-pad and choose each letter with A. A paddle joins the two letters and disappears on contact. B or Backspace clears it. A sloped paddle sends the ball sideways.

[Credits, licenses and port changes](CREDITS.md)

## Build on Linux x86-64

Use Node 24, Git, Bash, Python 3, a C compiler and the [SDK prerequisites](https://github.com/wasmcart/wasmcart-raylib#readme). From this checkout, install the same SDK revision as CI.

```sh
git clone https://github.com/wasmcart/wasmcart-raylib.git .sdk
git -C .sdk checkout 3e052f4cc3e0d7526ebe232228d9711e7d2ff1e6
export SDK="$PWD/.sdk"
(cd "$SDK" && npm ci && npm run build)
scripts/build.sh
"$SDK/node_modules/.bin/wasmcart-play" dist/brine.wasc
```

Without `SDK`, the scripts use a sibling checkout at `../wasmcart-raylib`. For a quick iteration run `scripts/build.sh moth` or pass several game IDs. The build writes intermediate WebAssembly and playable cartridges to `dist/`. Artwork, sound files and port sources are checked in.

## Explore the code

Start with [the shared loop](games/arcade.h). It handles the title, pause and results screens, sound, particles and save files. Each original supplies `reset`, `step` and `render` functions. Simulation runs at 60 steps per second. Mothlight demonstrates tree generation and a flood fill, Sunskip uses a perspective camera and 3D geometry, and Comet Court reads two controllers. The [build script](scripts/build.sh) demonstrates packaging C, C++ and embedded versus file-based assets.

## Tests and art

```sh
(cd "$SDK" && npx playwright install --with-deps chromium)
scripts/test.sh
```

The [workflow](.github/workflows/carts.yml) builds every cart and uploads the eight binaries. Rule tests exercise win conditions and save calls with a stub host. Node drives the packed games through GLES, checks their manifests and audio, captures the title and three gameplay frames per game and checks player two in Comet Court. Chromium runs separate WebGL2 startup and input checks. Full playthroughs are outside the automated suite.

After testing, `python3 scripts/art.py` uses Pillow to package the captured frames and draw the collection artwork. To regenerate the original synthesized tracks and effects, use `python3 scripts/audio.py` with NumPy and FFmpeg installed. Rebuild to include updated assets.
