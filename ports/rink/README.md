# Rink Slider

Original game by **[Douglas S. Elias](https://github.com/douglasselias)**. [Original raylib project](https://github.com/douglasselias/rink-slider) · [Source revision](https://github.com/douglasselias/rink-slider/tree/512972f4067ed3ef6b07799a7ad38d4ff64701f1) · [Unlicense](UNLICENSE)

This directory contains the WASMCart port. Build it from the root with `scripts/build.sh rink` after [setting up the SDK](../../README.md#build-on-linux-x86-64). The cartridge is `dist/rink.wasc`.

## Play

Pick two to four players and the number of computer opponents. Pass one controller between human turns. Walk on adjacent tiles with the D-pad or WASD. A or Space selects the platform under you. Slide it in a direction until it stops. Finish a slide on the center X to win. Start or Enter pauses.

## Port and credits

[Douglas Elias](https://github.com/douglasselias/rink-slider/tree/512972f4067ed3ef6b07799a7ad38d4ff64701f1) released Rink Slider under the [Unlicense](UNLICENSE). The port uses the game code, graphics and shaders. It adds gamepad controls, loads the fonts as cart files, updates the rounded outline call and converts shaders to GLSL ES 3.00. Newly synthesized music and effects replace the upstream audio.

The two fonts are [Russo One](assets/fonts/russoone-OFL.txt) and [Rowdies](assets/fonts/rowdies-OFL.txt), distributed with their SIL Open Font Licenses. The originals also use Russo One.
