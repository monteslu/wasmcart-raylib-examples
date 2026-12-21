# Building and testing raylib cartridges

[Game catalog](README.md) · [Tests](#tests-and-art) · [Romdev replays](#replaying-the-3d-games-in-romdev) · [Gameplay reel](#make-the-one-minute-reel)

## Build on Linux x86-64

Use Node 24, Git, Bash, Python 3, a C compiler and the [SDK prerequisites](https://github.com/wasmcart/wasmcart-raylib#readme). From this checkout, install the same SDK revision as CI.

```sh
git clone https://github.com/wasmcart/wasmcart-raylib.git .sdk
git -C .sdk checkout 39d02e5abf26c8a68791d6701ad0989b6dd56244
export SDK="$PWD/.sdk"
(cd "$SDK" && npm ci && npm run build)
scripts/build.sh
"$SDK/node_modules/.bin/wasmcart-play" dist/brine.wasc
```

Without `SDK`, the scripts use a sibling checkout at `../wasmcart-raylib`. For a quick iteration run `scripts/build.sh moth` or pass several game IDs. The build writes intermediate WebAssembly and playable cartridges to `dist/`. Artwork, sound files and port sources are checked in.

## Explore the code

Start with [the shared loop](games/arcade.h). It handles the title, pause and results screens, sound, particles and save files. Each original supplies `reset`, `step` and `render` functions. Simulation runs at 60 steps per second. Mothlight demonstrates tree generation and a flood fill, Sunskip uses a perspective camera and 3D geometry, and Comet Court supports up to four controllers. The [build script](scripts/build.sh) demonstrates packaging C, C++ and embedded versus file-based assets.

For examples of how the games turn inputs into decisions, follow [Sunskip’s winch and crosswind simulation](games/sunskip/rescue.h), [the predator’s response to sonar and decoys](games/brine/trench.h) or [Crystal Depths’ equipment and shrine logic](games/crystal/logic.h). The [mission tests](test/missions.mjs) replay the winning controller inputs in the compiled games and reload their save files.

The four games with lobbies use the SDK's [wc_party.h](https://github.com/wasmcart/wasmcart-raylib/blob/39d02e5abf26c8a68791d6701ad0989b6dd56244/platform/wc_party.h) for seating and input. [Sunskip Racing](games/sunskip/race.h) renders independent cameras to textures before compositing. [horizon.fs](games/horizon.fs) draws sky, mountains and water. [flight.fs](games/sunskip/flight.fs) derives surface normals from the geometry for sunlight and rim lighting, then blends distant islands into haze. [island.h](games/island.h) mirrors nearby cliffs, trees and beacons below the waterline. The fragment shader breaks up their reflections with moving ripples.

Each original uses an 800 × 450 coordinate system and rasterizes the world, interface and text at 1920 × 1080. Four-player Sunskip renders four 960 × 540 cameras. [bloom.fs](games/bloom.fs) isolates bright pixels and blurs them horizontally and vertically at 480 × 270. [light.fs](games/light.fs) composites that glow with the scene and adds effects such as moving underwater caustics. The games pass positions and colors to the shader each frame so lights track the submarine, divers, comet, moth and players on the circuit floor. Drawing the menus after this pass keeps the button glyphs sharp. Comet Court renders its [ringed planet and mountains](games/court/cosmos.fs) in real time. [scenes.py](scripts/scenes.py) generates the layered backgrounds offline with Pillow and NumPy. Run it before building to regenerate those textures.

[Curved meshes](games/round.h) send vertex normals through raylib’s immediate mode batch. The world shaders use those normals on curved parts and preserve flat faces on nearby panels. See [Hydro Rush’s hulls](games/hydro/garage.h) and [Wildwood’s animals](games/wildwood/trailmates.h).

## Tests and art

```sh
(cd "$SDK" && npx playwright install --with-deps chromium)
scripts/test.sh
```

The [workflow](.github/workflows/carts.yml) builds every cart and uploads all 16 binaries. Rule tests exercise win conditions and save calls with a stub host. Node drives the packed games through GLES, checks their manifests and audio, captures title and gameplay frames and checks player two in Comet Court. Chromium runs separate WebGL2 startup and input checks. The four games with lobbies run 12 simulated CPU matches per difficulty across five modes (240 matches total) plus packed four-pad tests for joining, reconnecting, CPU substitution and restarting. The flight, dive and garden scripts play through Sunskip, Brine & Brass and Mothlight via the Node host and check saved scores and unlocks. A Singles replay checks Starfall against the CPU and verifies the saved score. Mantis and Ink Tide tests replay solo and four-controller victories and check the saved scores. On CI, long score replays skip fragment shading with GLES rasterizer discard. The separate screenshot and browser tests render full frames. The dive test replays the directional and sonar inputs from a native waypoint pilot against the packed cartridge.

### Replaying the 3D games in Romdev

Use the SDK for compilation and [Romdev](https://github.com/monteslu/romdev) for inputs, captures, GPU timing and WAV recording. Run the review script on the same host as the Romdev HTTP service so both can read the cartridge and capture paths. `ROMDEV_URL` defaults to `http://127.0.0.1:7331`.

```sh
games="hydro neon wildwood crystal starbreaker ironworks"
scripts/expedition.sh $games
scripts/build.sh $games
CW_GAME_PROFILE=1 node scripts/review.mjs $games
CW_GAME_DEEP=1 node scripts/review.mjs $games
# Skyjack adds a second gallery to Neon Pursuit
CW_SKYJACK=1 CW_GAME_DEEP=1 node scripts/review.mjs neon
# Take Pip up to the firebird before continuing the rescue
CW_JOB=canopy CW_GAME_DEEP=1 node scripts/review.mjs wildwood
# Climb to the nest and cross all six moving flowers
CW_JOB=bloom CW_GAME_DEEP=1 node scripts/review.mjs wildwood
# Lift powder in the first three furnaces before the dynamo
CW_JOB=crane CW_GAME_DEEP=1 node scripts/review.mjs ironworks
# The Wire has two routes through the same plaza
CW_JOB=wire CW_GAME_DEEP=1 node scripts/review.mjs neon
# Street bike, patrol collision and pedestrian knockback
CW_JOB=rider CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=smash CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=pier CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=fence CW_GAME_DEEP=1 node scripts/review.mjs neon
# Leave the booth by car and return to Mica, or sell a stolen vehicle
CW_JOB=tour CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=yard CW_GAME_DEEP=1 node scripts/review.mjs neon
# Publish the story, buy a V8 and bank Pier Payroll in the same session
CW_JOB=city CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=press CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=gallery CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=glass CW_GAME_DEEP=1 node scripts/review.mjs neon
# Verify ten Neon routes, save restoration and eight more 3D victories
WC_LOGIC_REPLAY=1 node test/raids.mjs
# Optional 8-second gameplay clips with audio
CW_GAME_VIDEO=1 node scripts/review.mjs $games
# Record full runs through the result screen
CW_GAME_VIDEO=full node scripts/review.mjs $games
CW_SKYJACK=1 CW_GAME_VIDEO=full node scripts/review.mjs neon
CW_JOB=canopy CW_GAME_VIDEO=full node scripts/review.mjs wildwood
CW_JOB=bloom CW_GAME_VIDEO=full node scripts/review.mjs wildwood
CW_JOB=crane CW_GAME_VIDEO=full node scripts/review.mjs ironworks
CW_JOB=wire CW_GAME_VIDEO=full node scripts/review.mjs neon
CW_JOB=city CW_GAME_VIDEO=full node scripts/review.mjs neon
CW_JOB=yard CW_GAME_VIDEO=full node scripts/review.mjs neon
CW_JOB=press CW_GAME_VIDEO=full node scripts/review.mjs neon
CW_JOB=gallery CW_GAME_VIDEO=full node scripts/review.mjs neon
CW_JOB=glass CW_GAME_VIDEO=full node scripts/review.mjs neon
```

The standard run also captures the alternate views in Neon Pursuit and Starbreaker. To update their guides, copy `out/gate/neon/{cockpit,walk}.png` into `games/neon/` and `out/gate/starbreaker/chase.png` into `games/starbreaker/`.

The simulation tests exercise failures, restarts and wins on all four tiers. They also generate frame-by-frame Arcade inputs in `.work/`. The deep run sends those inputs through Romdev, captures later stages, the result and a retry in `out/gate/`. Inspect the result frames for medals and the retry frames for a reset HUD. The yard and press replays leave the player in the city after the sale or photo assignment.

To refresh the six 3D artwork sets after both reviews, run the following. The art build hides the HUD during real runs. [Romdev](scripts/review.mjs) replays the pad inputs to a selected moment, takes a background and an icon, then pauses for the [cover lettering](games/lettering.h). The last command restores the playable build with the full gallery embedded. Neon Pursuit includes sixteen more screenshots from Skyjack, The Wire, the city replay, Coral Post, Orchid Gallery, the dockside sale and Glass Vault. Starbreaker includes two from the [rescue and docking sequence](games/starbreaker/README.md#rescue-and-docking) and five from inside the flagship. Ironworks includes the crane, the dynamo fight and the final meltdown.

```sh
CAPTURE_ART=1 scripts/build.sh $games
CW_GAME_ART=1 node scripts/review.mjs $games
python3 scripts/art.py --3d
scripts/build.sh $games
```

### Earlier games and music

Sunskip and Brine & Brass use winning mission replays for their artwork. Comet Court, Mothlight, Reef Raiders and Circuit Panic use [staged scenes](games/print.c) built from their own characters, lighting and scenery. To recreate their portraits, icons, backgrounds and titles with Romdev and Pillow, run the commands below. The first run captures actual gameplay for the gallery, including Racing and Doubles against CPU players. The deep runs capture the rescue missions, a solo Mantis victory, Starfall, Ink Tide, Night Flight and all twelve lantern gardens. The art run creates the launcher images.

```sh
classic="brine court sunskip moth reef circuit"
scripts/rules.sh
scripts/build.sh $classic
node scripts/review.mjs $classic
CW_GAME_DEEP=1 node scripts/review.mjs brine sunskip circuit moth reef court
CW_GAME_DEEP=1 CW_JOB=gardens node scripts/review.mjs moth
CW_GAME_VIDEO=1 node scripts/review.mjs court circuit moth reef
# Optional full mission recordings with sound
CW_GAME_VIDEO=full node scripts/review.mjs brine sunskip
CW_GAME_VIDEO=full CW_GAME_DEEP=1 node scripts/review.mjs circuit moth reef court
CAPTURE_ART=1 scripts/build.sh $classic
CW_GAME_ART=1 node scripts/review.mjs $classic
python3 scripts/art.py --classics
scripts/build.sh $classic
```

To regenerate the synthesized tracks and effects, run `python3 scripts/audio.py` and `python3 scripts/mission_audio.py` with NumPy and FFmpeg installed. Rebuild to include updated assets.

### Make the one-minute reel

After recording the full runs above, use [showcase.py](scripts/showcase.py) to cut a 1080p60 reel with game audio from all 12 originals. The script reads the Romdev videos in `out/gate/<name>/full.mp4` and writes `dist/showcase.mp4` with FFmpeg. Use the Glass Vault, Skyjack and gallery recordings for Neon Pursuit, the ground and windflower routes for Wildwood and the crane route for Ironworks.

```sh
python3 scripts/showcase.py
```
