# Keyout

Original game by **[svn (7Games)](https://github.com/7Games)**. [Original raylib project](https://github.com/7Games/keyout) · [Source revision](https://github.com/7Games/keyout/tree/e2eb242ba387f51db7b19667a696ecbe9b24d56a) · [Unlicense](LICENSE)

This directory contains the WASMCart port. Build it from the root with `scripts/build.sh keyout` after [setting up the SDK](../../README.md#build-on-linux-x86-64). The cartridge is `dist/keyout.wasc`.

## Play

Type two different letters or move the gold cursor with the D-pad and choose each letter with A. A paddle joins the two letters and disappears on contact. B or Backspace clears it. A sloped paddle sends the ball sideways.

## Port and credits

[svn / 7Games](https://github.com/7Games/keyout/tree/e2eb242ba387f51db7b19667a696ecbe9b24d56a) released the game under the [Unlicense](LICENSE) and the game assets under CC0. The original idea is credited to [Connor Aitken](https://x.com/Aitken_/status/1555922340357328903). The game uses [GGBotNet's Public Pixel](https://ggbot.itch.io/public-pixel-font) and [Kenney's Interface Sounds](https://kenney.nl/assets/interface-sounds). See the [embedded credits](res/credits.csv).

The port adds a gamepad cursor, uses a single input selection per key, adapts formatting for C++17, fills an opening brick pattern and guards against attempting to spawn bricks on a full board.
