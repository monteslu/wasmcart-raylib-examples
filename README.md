# WASMCart games with raylib and Romdev

**[WASMCart](https://wasmcart.org) · [raylib](https://www.raylib.com/) · [Romdev](https://github.com/monteslu/romdev)**

**16 playable cartridges** · 12 original games in C and four public-domain ports in C and C++.

Build a standalone `.wasc` with the [wasmcart-raylib SDK](https://github.com/wasmcart/wasmcart-raylib) and raylib 6.2. Use **Romdev** to play back controller inputs, compare screenshots, record video with sound and measure GPU frame times. Replaying the same run makes a camera, lighting or gameplay change easy to check.

[Build a cartridge](#build-on-linux-x86-64) · [Replay a game in Romdev](#replaying-the-3d-games-in-romdev) · [Get the latest successful build](https://github.com/monteslu/wasmcart-raylib-examples/actions/workflows/carts.yml?query=branch%3Amain+is%3Asuccess)

[![Raylib cartridges](https://github.com/monteslu/wasmcart-raylib-examples/actions/workflows/carts.yml/badge.svg)](https://github.com/monteslu/wasmcart-raylib-examples/actions/workflows/carts.yml)

**[Download the previous six originals](https://github.com/monteslu/wasmcart-raylib-examples/releases/tag/v1.5.0)**. Open a `.wasc` file in a GLES-capable WASMCart player. With Node 24 and a desktop display, try `npx --yes --package wasmcart@0.46.1 wasmcart-play brine.wasc` from your downloads folder.

On `main`, [Sunskip](games/sunskip/) opens with a helicopter rescue in a storm. [Brine & Brass](games/brine/) opens with a submarine crew venturing under the ice. You can still select the glider and pearl-diving games from their title screens.

## Six new 3D games in development

All six solo games are playable from source on `main`. [Build a cartridge](#build-on-linux-x86-64) or download the artifact from a [successful main build](https://github.com/monteslu/wasmcart-raylib-examples/actions/workflows/carts.yml?query=branch%3Amain). The v1.5.0 release predates these games.

Select a cover to open the game guide. Each row shows two moments from Arcade replays in Romdev at 1920 × 1080. Neon Pursuit starts with [The Wire](games/neon/README.md#the-wire). Take the car with L1 or E to explore Port Coral. After a job, press North or V to [stay in the city](games/neon/README.md#stay-in-port-coral), call a ride and choose the next job. On the title screen, Left selects Skyjack and Right selects Pier Payroll. For vault jobs, West or C picks your vehicle on the title screen. During a raid, tap it as a drone fires to send the shot back. Starbreaker starts in a hover. Use the right shoulder or W for thrust.

| Game | Starting out | Later in the run |
|---|---|---|
| [<img src="art/hydro/cover.png" width="120" alt="Hydro Rush cover">](games/hydro/README.md)<br>**[Hydro Rush](games/hydro/README.md)**<br>Draft Vega for a slingshot pass and land a barrel roll for a free boost. | ![Cockpit view alongside Vega](art/hydro/screenshot-2.png) | ![Rolling into the sunset](art/hydro/screenshot-3.png) |
| [<img src="art/neon/cover.png" width="120" alt="Neon Pursuit cover">](games/neon/README.md)<br>**[Neon Pursuit](games/neon/README.md)**<br>Counter drones during a vault raid. On The Wire, steal evidence and decide whether to protect a witness or sell the files. | ![Returning a drone strike](art/neon/screenshot-1.png) | ![Jun asks for protection](art/neon/screenshot-7.png) |
| [<img src="art/wildwood/cover.png" width="120" alt="Wildwood cover">](games/wildwood/README.md)<br>**[Wildwood](games/wildwood/README.md)**<br>Pass the scarf between five animals. Climb to the firebird’s nest with Pip or dive into a pack of wolves with Ash. | ![Pip leads the fox](art/wildwood/screenshot-1.png) | ![Pip at the firebird’s nest](art/wildwood/screenshot-7.png) |
| [<img src="art/crystal/cover.png" width="120" alt="Crystal Depths cover">](games/crystal/README.md)<br>**[Crystal Depths](games/crystal/README.md)**<br>Turn the prisms at Starwell, then draw a beam across the hydra’s gold head. | ![Directing light through Starwell](art/crystal/screenshot-2.png) | ![Vault hydra](art/crystal/screenshot-3.png) |
| [<img src="art/starbreaker/cover.png" width="120" alt="Starbreaker cover">](games/starbreaker/README.md)<br>**[Starbreaker](games/starbreaker/README.md)**<br>Tow escape pods to reinforce your suit, then grapple the flagship and fight through its decks. | ![Rescuing a pilot](art/starbreaker/screenshot-9.png) | ![Reversing the current on the generator deck](art/starbreaker/screenshot-5.png) |
| [<img src="art/ironworks/cover.png" width="120" alt="Ironworks cover">](games/ironworks/README.md)<br>**[Ironworks](games/ironworks/README.md)**<br>Swing live powder between towers with the crane, then fire magnetic shells at the dynamo’s arms. | ![Moving powder across Waterworks](art/ironworks/screenshot-7.png) | ![The spinning dynamo](art/ironworks/screenshot-4.png) |

**[Glass Vault](games/neon/README.md#chain-a-shot-at-glass-vault)** has four sentries. Press Left twice on Neon Pursuit’s title screen. Release Fire as you reload, then tap Fire again when the white marker reaches the mint band to chain a shot between drones.

**[Getaway cars](games/neon/README.md#park-a-getaway-car)** in Neon Pursuit stay where you leave them. Park a V8 by a vault before the raid, break the patrol’s line of sight and switch cars. Orange dots mark your getaway cars on both maps.

**[Orchid Gallery](games/neon/README.md#orchid-gallery)** is job 7 on the Port Coral map. Walk in, jump the amber beam and duck under blue. Taking the diamond starts the countdown. Detour for the ruby and escape without tripping a beam to earn $8,300.

| Gallery entrance hall | Diamond case | Optional ruby |
|---|---|---|
| ![The first security beams](art/neon/screenshot-14.png) | ![Taking the diamond](art/neon/screenshot-15.png) | ![Ruby on the west wall](art/neon/screenshot-16.png) |

**[Coral Post](games/neon/README.md#coral-post)** is a side job in Neon Pursuit. Press West or C at Mica’s stand to fly the newspaper’s drone. Land three cover shots to pay for a motorcycle before your first heist.

| Pier Wheel | North Light | South Sails |
|---|---|---|
| ![The wheel at sunset](art/neon/screenshot-11.png) | ![Beacon above the reef](art/neon/screenshot-12.png) | ![Tracking a catamaran](art/neon/screenshot-13.png) |

The D-pad and face button prompts use the [Cartwheel control icons](games/prompt.h). South starts or retries, East returns from results, and Start pauses. On a keyboard use the arrows, Space, X and Enter.

## The first six originals

Select a game below for its illustrated **how-to-play guide**. All six run at 1920 × 1080.

| Cover | Gameplay | How to play | Players |
|---|---|---|---|
| [<img src="art/sunskip/cover.png" width="132" alt="sunskip cover">](games/sunskip/README.md) | [![Spraying the fire at the lighthouse](art/sunskip/screenshot-2.png)](games/sunskip/README.md) | **[Sunskip](games/sunskip/README.md)**<br>Fight fires at sea and winch survivors aboard, or fly a glider in Slalom and split-screen Racing | 1–4 |
| [<img src="art/court/cover.png" width="132" alt="court cover">](games/court/README.md) | [![Starfall dropping behind the net](art/court/screenshot-3.png)](games/court/README.md) | **[Comet Court](games/court/README.md)**<br>Bend the comet mid-flight in Singles or set up a teammate in Doubles | 1–4 |
| [<img src="art/reef/cover.png" width="132" alt="reef cover">](games/reef/README.md) | [![Burst paints the lagoon gold](art/reef/screenshot-3.png)](games/reef/README.md) | **[Reef Raiders](games/reef/README.md)**<br>Paint the lagoon in Ink Tide or steal the crown in Pearl Raid | 1–4 |
| [<img src="art/circuit/cover.png" width="132" alt="circuit cover">](games/circuit/README.md) | [![Breaking the Mantis shield](art/circuit/screenshot-5.png)](games/circuit/README.md) | **[Circuit Panic](games/circuit/README.md)**<br>Fight Mantis together or turn the rails against your rivals | 1–4 |
| [<img src="art/brine/cover.png" width="132" alt="brine cover">](games/brine/README.md) | [![Evading the trench predator](art/brine/screenshot-2.png)](games/brine/README.md) | **[Brine & Brass](games/brine/README.md)**<br>Pilot a sub and explore flooded decks in a diving suit | 1 |
| [<img src="art/moth/cover.png" width="132" alt="moth cover">](games/moth/README.md) | [![Looping two flowers in Night Flight](art/moth/screenshot-4.png)](games/moth/README.md) | **[Mothlight](games/moth/README.md)**<br>Weave silk around flowers in flight or solve 12 lantern gardens | 1 |

## Controls

**Use Up or Down on the title or lobby screen to choose Easy, Arcade or Expert.** Arcade is the default. Complete the adventure or win a match with a human player to earn a medal and unlock Remix in that cartridge. Each mode and difficulty tracks its own best score and medal. Existing personal bests count toward Arcade. Start pauses play and shows a gameplay tip.

Use Left or Right on the title screen to switch activities in Sunskip, Brine & Brass and Comet Court. In Circuit Panic, Left or Right switches between Mantis and Live Rails. Each mode keeps its own record.

**Read the filled dot on the diamond.** South is the bottom face button and East is the one on the right. These are physical positions regardless of the letters or symbols printed on your controller.

* In Racing, Doubles, Reef Raiders and Circuit Panic, press South to join, East to leave, then Start on a joined controller to play. Seats fill in join order. The game supplies CPU opponents and teammates for open seats except in Mantis, where the boss scales to your squad.
* One person can join on the keyboard with Space. Use the arrows to move, Space for South, X for East and Enter for Start.
* If a controller drops out, play stops. Reconnect it on the same host port or press East on another pad to let a CPU finish that seat's match.
* Start pauses. South resumes and East goes back to the title. After the result, South starts a rematch with the same seats and East returns to the lobby.

## How to play

### Sunskip

**Rescue** opens on a hospital ship. Fly to the four distress calls in any order. Hold East to hover and South to lower the cable, then release South to lift the survivor. The shoulders adjust altitude. Hold West or C to spray a fire, then skim open water at 12 meters or lower with the same button held to refill. [Put out all four fires](games/sunskip/README.md#perfect-rescue) and bring everyone home for a Perfect Rescue.

**Glider modes** use the same archipelago. Look for a gold star off to one side of every third ring, starting at gate two. Fly through it for extra fuel. It also pays 400 points in Slalom. Easy slows Slalom and makes CPU racers less accurate. Expert starts Slalom with three hull points and speeds up the course. Remix makes gates move in both modes.

* **Slalom** — Steer through 36 rings. Up climbs. South boosts for double points and East slows the glider. Both consume fuel. Five consecutive hits repair a point of hull damage. The reticle turns mint when you are lined up.
* **Racing** — Beat the other three gliders across 30 gates. Fly through a ring to refuel. Missing one costs distance. Follow close behind another glider to refill your boost in its slipstream. Watch for DRAFT. South spends 35 fuel on a boost. Hold East to brake. Each human has a camera. Two players share the screen in columns and three get a standings panel in the fourth quadrant. The results show rank and rings hit.

### Comet Court

In Singles, press West or C when your shot clears the net to drop a [Starfall](games/court/README.md#starfall). Every three returns restore the shot. Dash into a falling Starfall for a Reversal.

In either Singles matchup, hit the ball in the first four frames of a dash for a Quick Strike and a faster recharge. Hold Up on contact to lob over a player guarding the net. Hold Down to drop the ball short against a deep defender. A smash takes priority over aiming. On Expert, the Singles CPU watches your position and chooses its return. Remix changes gravity every touch.

* **Singles** — Choose South for a CPU match or Start for a local match on two controllers. Move left or right, jump with South and dash with East. Land the comet on the other half seven times. Player two can also use A/D to move, W to jump, S to dash and F for Starfall. The score tracks Mint's points and rally bonuses.
* **Doubles** — P1 and P3 play P2 and P4. Move left and right, jump with South and charge a smash with East. A backcourt touch sets up the front player. A teammate's return powers up the comet. Gravity builds during long rallies. First team to seven wins.

### Reef Raiders

**Ink Tide** opens by default. Swim to paint the lagoon and take the largest share in 30 seconds. Dash with South to paint a wide stripe. Pulse with East to shove rivals out of your patch. Aim with your last movement and press West or C to fire your [character’s special](games/reef/README.md#ink-tide).

Select **Pearl Raid** with Left or Right at the title. Bring pearls to the dock marked with your color and number. South dashes and East pulses nearby rivals to steal cargo. Dash into a pulse to parry it and recharge your own pulse immediately. Gold pearls count twice. The gold segments around your diver show your cargo. Six units weigh you down but pay a 30 gold bonus when banked together. Only banked gold counts after 60 seconds.

Watch for the roaming crown six seconds into the match. Carry it back to your own dock for 50 gold, even with empty hands. A pulse steals the crown before ordinary pearls. Expert divers chase the carrier. Remix brings the crown back sooner and raises its value to 80 gold.

### Circuit Panic

[Open the illustrated Circuit Panic guide](games/circuit/README.md)

**Mantis** opens with a team of one to four pilots against a mechanical insect. Join with South or Space and launch with Start or Enter. Hold West or C to fire, dash into gold shots with East or X, and jump red shockwaves with South or Space. Drive through the mint cells to break the shield. Fly over a downed teammate to revive them once.

**Live Rails** is the competitive mode. Press Left or Right in the lobby to select it. Press Space to join and Enter to start, or use the bottom face button and Start on a controller. Look for **YOU**. The arrows at an edge show where a moving line will come from. Wait for the **Jump** prompt, then press Space or the bottom face button to jump in place. If you jump when the arrows first appear, you may land on the line. Pause with Enter or Start for a guide.

Dodge rails as the arena contracts. South jumps, East dashes, and a gold pickup shields you. Three hits eliminate you for the round. Survive longest or have the most health at lockdown. A tie replays the round. Win three rounds to take the match.

Dash head-on into a nearby rail to send it back at your rivals. With the stick centered, East aims at the closest incoming rail within reach. Each rail can be reversed once.

Dash into a grounded rival to shove them toward a rail. Jump or dash to avoid getting pushed. The mint pause icon slows all rails and refreshes the collector’s jump and dash. Expert opponents hunt for shoves. In Remix each rail turns purple and sweeps back once after a warning.

### Brine & Brass

**The Last Descent** puts you at the helm of a rescue sub. Ping with South to locate the wreck. The predator can hear it too. Hold East for silent running or fire a decoy with North. Hold West at a scanned station to dock, or away from one to repair a damaged hull. At each dock, [swim into the wreck](games/brine/README.md#outside-the-sub). Kick with South, hold East to shield against jellyfish and currents, and hold West to operate machinery. Recover the recorder, evacuate all six divers and shut down the turbine before the air runs out.

| Salvage the recorder | Unlock the rescue pods | Stop the turbine |
|---|---|---|
| ![Radio salon](art/brine/screenshot-3.png) | ![Pelagic garden](art/brine/screenshot-4.png) | ![Turbine hall](art/brine/screenshot-5.png) |

**Pearl Dive** takes you through five reefs. Press South for a burst of speed and East to stun the jellyfish. Return to the striped buoy to bank pearls and refill your tank. Delivering multiple pearls together earns a bonus. Running out of air costs a life and drops your unbanked cargo.

A bubbling AIR vent refills a low tank and resets both abilities. It takes eight seconds to recharge. Bring the deep chest to the buoy for 750 points and an extra life, up to five. From reef three, watch for a ray crossing the dashed line. A jet or stun pulse protects you. Easy gives more air and fewer jellyfish. Expert cuts the air supply and adds a jellyfish. Remix mirrors the pearl layout and strengthens currents.

### Mothlight

[Open the illustrated guide](games/moth/README.md). Press West or C at the title to switch modes.

**Night Flight** lets you steer the moth with the D-pad, stick or arrows. Hold South or Space to draw silk around flowers and release to close the loop. Trap a spider to get double silk on your next loop. East or X dashes through danger. Wake all 26 flowers across four ponds.

**Lantern Gardens** — Connect all flowers to the red root in 12 gardens. Move the moth with the D-pad and press South to rotate a tile. Tap East to undo. Hold East to find a tile that differs from the generated solution. Keep holding to see the turn count. Any layout that connects the whole garden wins. Build a branch in the dark, then connect it in one turn for a chain bonus.

Use Left and Right on the title screen to start at any unlocked garden for the chosen difficulty. Match or beat par without hints for a permanent perfect mark and 150 extra points. Easy starts with a 3 × 3 board. Expert starts at 6 × 6. Each difficulty has 12 layouts for 48 total. In Remix the tiles marked CCW rotate counterclockwise.

## 4 ports

The four ports remain available from the [1.0.0 release](https://github.com/monteslu/wasmcart-raylib-examples/releases/tag/v1.0.0). Their controls and graphics are unchanged.

| [What the Road Brings](ports/road) | [Rink Slider](ports/rink) |
|---|---|
| ![Racing through Dream-Land](art/road/screenshot-3.png) | ![Sliding a tile on the ice](art/rink/screenshot-2.png) |
| [Rainbow Bullet](ports/rainbow) | [Keyout](ports/keyout) |
| ![A field of neon triangles](art/rainbow/screenshot-2.png) | ![A letter paddle and colored bricks](art/keyout/screenshot-1.png) |

* **[What the Road Brings](https://github.com/Captain4LK/what_the_road_brings)** by [Lukas Holzbeierlein (Captain4LK)](https://github.com/Captain4LK) — Confirm Play and the track with A or Enter. Race three laps of Dream-Land. Steer with left/right, accelerate with A or Up and brake with B or Down. Start or Enter pauses.
* **[Rink Slider](https://github.com/douglasselias/rink-slider)** by [Douglas S. Elias](https://github.com/douglasselias) — Pick two to four players. Pass one controller between human turns. Walk on adjacent tiles with the D-pad or WASD. A or Space selects the platform under you. Slide it in a direction until it stops. Finish a slide on the center X to win. Start or Enter pauses.
* **[Rainbow Bullet](https://github.com/Bigfoot71/Rainbow-Bullet)** by [Bigfoot71](https://github.com/Bigfoot71) — Move left/right and hold A or Space to fire. Start or P pauses. The best score survives a restart on hosts with saves.
* **[Keyout](https://github.com/7Games/keyout)** by [svn (7Games)](https://github.com/7Games) — Type two different letters or move the gold cursor with the D-pad and choose each letter with A. A paddle joins the two letters and disappears on contact. B or Backspace clears it. A sloped paddle sends the ball sideways.

[Credits, licenses and port changes](CREDITS.md)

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
# Lift powder in the first three furnaces before the dynamo
CW_JOB=crane CW_GAME_DEEP=1 node scripts/review.mjs ironworks
# The Wire has two routes through the same plaza
CW_JOB=wire CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=fence CW_GAME_DEEP=1 node scripts/review.mjs neon
# Leave the booth by car and return to Mica, or sell a stolen vehicle
CW_JOB=tour CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=yard CW_GAME_DEEP=1 node scripts/review.mjs neon
# Publish the story, buy a V8 and bank Pier Payroll in the same session
CW_JOB=city CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=press CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=gallery CW_GAME_DEEP=1 node scripts/review.mjs neon
CW_JOB=glass CW_GAME_DEEP=1 node scripts/review.mjs neon
# Verify ten Neon routes, save restoration and seven more 3D victories
WC_LOGIC_REPLAY=1 node test/raids.mjs
# Optional 8-second gameplay clips with audio
CW_GAME_VIDEO=1 node scripts/review.mjs $games
# Record full runs through the result screen
CW_GAME_VIDEO=full node scripts/review.mjs $games
CW_SKYJACK=1 CW_GAME_VIDEO=full node scripts/review.mjs neon
CW_JOB=canopy CW_GAME_VIDEO=full node scripts/review.mjs wildwood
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

After recording the full runs above, use [showcase.py](scripts/showcase.py) to cut a 1080p60 reel with game audio from all 12 originals. The script reads the Romdev videos in `out/gate/<name>/full.mp4` and writes `dist/showcase.mp4` with FFmpeg. It uses the city, yard, Glass Vault, gallery and press recordings for Neon Pursuit, the canopy route for Wildwood and the crane route for Ironworks.

```sh
python3 scripts/showcase.py
```
