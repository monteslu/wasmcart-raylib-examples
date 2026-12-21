# Provenance

The twelve originals, port changes, audio generator, new music, launcher designs and tools are under the [MIT license](LICENSE). Each port retains its upstream license and author. Every `ports/*/UPSTREAM` records the source URL and commit. Only files needed for these builds are vendored.

All twelve original games use their own renderer for cover art. Four stage objects from the game in a [portrait composition](games/print.c). The other eight use frames from Arcade replays. Romdev captures the images with [lettering drawn in raylib](games/lettering.h). The gameplay screenshots and title screens are unedited cartridge captures.

The [button prompts](games/prompt.h) adapt the geometry of [Cartwheel Engine](https://github.com/monteslu/cartwheel-engine/blob/123d8072994367ba98704cf7228709f5ea8b6727/src/ui/prompt.c) to raylib. Both projects share the [MIT license](LICENSE) and copyright holder. The music and sound effects are synthesized from [scores](scripts/audio.py), [rescue themes](scripts/mission_audio.py) and [one-shot instruments](games/foley.h).

## What the Road Brings

[Lukas Holzbeierlein (Captain4LK)](https://github.com/Captain4LK/what_the_road_brings/tree/3dfca2f10bfa660d5b507fbc1bfb3767b09501fd) released the racer under [CC0](ports/road/COPYING). The [jam build](https://captain4lk.itch.io/what-the-road-brings) supplies the Dream-Land track, images, effects and credits from [racer.data](https://html-classic.itch.zone/html/3628752/racer.data). The source revision matches that release's track format. See [individual asset credits](ports/road/README.md) for the CC0 graphics and sounds. The track menu quotes Edgar Allan Poe. The [LIL interpreter](ports/road/src/lil.c) by Kostas Michalopoulos carries its own zlib-style notice.

The port updates music stream calls, reserves Escape for game input and replaces both music tracks. The original music is excluded. The in-game credits reflect the change.

## Rink Slider

[Douglas Elias](https://github.com/douglasselias/rink-slider/tree/512972f4067ed3ef6b07799a7ad38d4ff64701f1) released Rink Slider under the [Unlicense](ports/rink/UNLICENSE). The port uses the game code, graphics and shaders. It adds gamepad controls, loads the fonts as cart files, updates the rounded outline call and converts shaders to GLSL ES 3.00. Newly synthesized music and effects replace the upstream audio.

The two fonts are [Russo One](ports/rink/assets/fonts/russoone-OFL.txt) and [Rowdies](ports/rink/assets/fonts/rowdies-OFL.txt), distributed with their SIL Open Font Licenses. The originals also use Russo One.

## Rainbow Bullet

[Bigfoot71](https://github.com/Bigfoot71/Rainbow-Bullet/tree/3f89fbe3e3e7189541375c354171a50a81f61fd1) released the shooter under [CC0](ports/rainbow/LICENSE). This port adds gamepad play, pausing, persistent high score, a new soundtrack and hit cues. A new run clears the previous enemy wave.

## Keyout

[svn / 7Games](https://github.com/7Games/keyout/tree/e2eb242ba387f51db7b19667a696ecbe9b24d56a) released the game under the [Unlicense](ports/keyout/LICENSE) and the game assets under CC0. The original idea is credited to [Connor Aitken](https://x.com/Aitken_/status/1555922340357328903). The game uses [GGBotNet's Public Pixel](https://ggbot.itch.io/public-pixel-font) and [Kenney's Interface Sounds](https://kenney.nl/assets/interface-sounds). See the [embedded credits](ports/keyout/res/credits.csv).

The port adds a gamepad cursor, uses a single input selection per key, adapts formatting for C++17, fills an opening brick pattern and guards against attempting to spawn bricks on a full board.

## Runtime

The carts link [raylib 6.2](notices/raylib.txt) with the [WASMCart backend](notices/wasmcart-raylib.txt). See [wasmcart-raylib](https://github.com/wasmcart/wasmcart-raylib) for the platform changes.
