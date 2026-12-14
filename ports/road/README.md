# What the Road Brings

Original game by **[Lukas Holzbeierlein (Captain4LK)](https://github.com/Captain4LK)**. [Original raylib project](https://github.com/Captain4LK/what_the_road_brings) · [Source revision](https://github.com/Captain4LK/what_the_road_brings/tree/3dfca2f10bfa660d5b507fbc1bfb3767b09501fd) · [CC0](COPYING)

This directory contains the WASMCart port. Build it from the root with `scripts/build.sh road` after [setting up the SDK](../../README.md#build-on-linux-x86-64). The cartridge is `dist/road.wasc`.

## Play

Confirm Play and the track with A or Enter. Race three laps of Dream-Land. Steer with left/right, accelerate with A or Up and brake with B or Down. Start or Enter pauses.

## Port and credits

[Lukas Holzbeierlein (Captain4LK)](https://github.com/Captain4LK/what_the_road_brings/tree/3dfca2f10bfa660d5b507fbc1bfb3767b09501fd) released the racer under [CC0](COPYING). The [jam build](https://captain4lk.itch.io/what-the-road-brings) supplies the Dream-Land track, images, effects and credits from [racer.data](https://html-classic.itch.zone/html/3628752/racer.data). The source revision matches that release's track format. See [individual asset credits](README.md) for the CC0 graphics and sounds. The track menu quotes Edgar Allan Poe. The [LIL interpreter](src/lil.c) by Kostas Michalopoulos carries its own zlib-style notice.

The port updates music stream calls, reserves Escape for game input and replaces both music tracks. The original music is excluded. The in-game credits reflect the change.


## Assets used

### Graphics

|Source|License|Author|
|---|---|---|
|[Sideview Fantasy Patreon Collection](https://opengameart.org/content/sideview-fantasy-patreon-collection)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[ansimuz](https://opengameart.org/users/ansimuz)|
|[Gothicvania Patreon's Collection](https://opengameart.org/content/gothicvania-patreons-collection)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[ansimuz](https://opengameart.org/users/ansimuz)|
|[GothicVania Cemetery Pack](https://opengameart.org/content/gothicvania-cemetery-pack)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[ansimuz](https://opengameart.org/users/ansimuz)|
|[Generic Platformer Tiles](https://opengameart.org/content/generic-platformer-tiles)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[surt](https://opengameart.org/users/surt)|
|[Car Kit](https://opengameart.org/content/car-kit)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[Kenney](https://opengameart.org/users/kenney)|
|[New original Grafx2 font collection](https://opengameart.org/content/new-original-grafx2-font-collection)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[devurandom](https://opengameart.org/users/devurandom)|
|[2.5D Racing Resources](https://opengameart.org/content/25d-racing-resources)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[drummyfish](https://opengameart.org/users/drummyfish)|

### Sounds

|Source|License|Author|
|---|---|---|
|[Sci-Fi Sounds](https://opengameart.org/content/sci-fi-sounds)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[Kenney](https://opengameart.org/users/kenney)|
|[Impact Sounds](https://kenney.nl/assets/impact-sounds)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[Kenney](https://kenney.nl/)|
|[Arcade Countdown](https://freesound.org/people/NXRT/sounds/546602/)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[NXRT](https://freesound.org/people/NXRT/)|
|[Power Up Charge [Remix of LegoLunatic's Charged laser 151243]](https://freesound.org/people/qubodup/sounds/172631/)|[CC0](https://creativecommons.org/publicdomain/zero/1.0/)|[qubodup](https://freesound.org/people/qubodup/)|
