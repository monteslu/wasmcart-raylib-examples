# WASMCart games with raylib and Romdev

Twelve original games written in C with [raylib](https://www.raylib.com/) for [WASMCart](https://wasmcart.org). The screenshots and gameplay video were captured in [Romdev](https://github.com/monteslu/romdev) at 1920 × 1080.

**[Download all 12 games and guides](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/wasmcart-raylib-originals-2.1.0.zip)** · [Watch one minute of gameplay](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/gameplay.mp4) · [Release notes](https://github.com/monteslu/wasmcart-raylib-examples/releases/tag/v2.1.0)

Open a `.wasc` file in a GLES-capable WASMCart player. With Node 24 and a desktop display, try `npx --yes --package wasmcart@0.46.1 wasmcart-play neon.wasc` from your downloads folder.

[Single player](#single-player) · [Local multiplayer](#local-multiplayer) · [Controls](PLAY.md) · [Build and test](DEVELOPMENT.md) · [Credits](CREDITS.md)

## Single player

Select a screenshot for controls and strategies, or download one cartridge to play.

| [Neon Pursuit](games/neon/README.md) | [Starbreaker](games/starbreaker/README.md) |
|---|---|
| [![Motorcycle pursuit on the waterfront](art/neon/screenshot-4.png)](games/neon/README.md) | [![Flying between the towers](art/starbreaker/screenshot-1.png)](games/starbreaker/README.md) |
| Grab a street bike, shake a patrol through traffic or decide the fate of a witness in Port Coral.<br><br>[Download neon.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/neon.wasc) · [Watch crashes](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/neon-impact.mp4) | Fight through the skyline, tow stranded pilots to safety and board the flagship.<br><br>[Download starbreaker.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/starbreaker.wasc) |

| [Wildwood](games/wildwood/README.md) | [Crystal Depths](games/crystal/README.md) |
|---|---|
| [![Pip meets the fox in the woods](art/wildwood/screenshot-1.png)](games/wildwood/README.md) | [![Three hydra heads above the vault](art/crystal/screenshot-3.png)](games/crystal/README.md) |
| Pass the red scarf between five animals and follow a firebird across the canopy.<br><br>[Download wildwood.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/wildwood.wasc) | Turn prisms in a flooded city and draw a beam through the hydra’s exposed head.<br><br>[Download crystal.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/crystal.wasc) |

| [Hydro Rush](games/hydro/README.md) | [Ironworks](games/ironworks/README.md) |
|---|---|
| [![Two hydroplanes at the first ramp](art/hydro/screenshot-1.png)](games/hydro/README.md) | [![Taking aim at the dynamo](art/ironworks/screenshot-4.png)](games/ironworks/README.md) |
| Draft Vega through the Narrows and land a barrel roll to earn a burst of speed.<br><br>[Download hydro.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/hydro.wasc) | Swing explosives across the foundry and bend magnetic shots around the dynamo.<br><br>[Download ironworks.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/ironworks.wasc) |

| [Brine & Brass](games/brine/README.md) | [Mothlight](games/moth/README.md) |
|---|---|
| [![Submarine evading the trench predator](art/brine/screenshot-2.png)](games/brine/README.md) | [![A silk loop around glowing flowers](art/moth/screenshot-4.png)](games/moth/README.md) |
| Leave the submarine to search a wreck for six divers while a predator circles.<br><br>[Download brine.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/brine.wasc) | Loop silk around flowers in Night Flight or solve twelve moonlit garden puzzles.<br><br>[Download moth.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/moth.wasc) |

## Local multiplayer

Play solo or share a screen with up to four players total. In the lobby, press the bottom face button to join, then Start to play. [Controller setup](PLAY.md#controls)

| [Comet Court](games/court/README.md) | [Reef Raiders](games/reef/README.md) |
|---|---|
| [![Starfall behind the net](art/court/screenshot-3.png)](games/court/README.md) | [![Painting the lagoon gold](art/reef/screenshot-3.png)](games/reef/README.md) |
| Bend a comet over the net and time a reversal to steal the rally.<br><br>[Download court.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/court.wasc) | Claim the lagoon with ink or steal a pearl and hold it against three rivals.<br><br>[Download reef.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/reef.wasc) |

| [Circuit Panic](games/circuit/README.md) | [Sunskip](games/sunskip/README.md) |
|---|---|
| [![Attacking the Mantis shield](art/circuit/screenshot-5.png)](games/circuit/README.md) | [![Spraying water on a lighthouse fire](art/sunskip/screenshot-2.png)](games/sunskip/README.md) |
| Break the Mantis shield together or trap friends between electric trails.<br><br>[Download circuit.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/circuit.wasc) | Fight fires and hoist survivors at sea, then switch to gliders for a split-screen race.<br><br>[Download sunskip.wasc](https://github.com/monteslu/wasmcart-raylib-examples/releases/download/v2.1.0/sunskip.wasc) |

## Public-domain ports

The [four earlier ports](PLAY.md#public-domain-ports) have separate [downloads](https://github.com/monteslu/wasmcart-raylib-examples/releases/tag/v1.0.0). They include What the Road Brings, Rink Slider, Rainbow Bullet and Keyout.

## Development

[Build from source](DEVELOPMENT.md#build-on-linux-x86-64) · [Replay inputs in Romdev](DEVELOPMENT.md#replaying-the-3d-games-in-romdev) · [GitHub Actions](https://github.com/monteslu/wasmcart-raylib-examples/actions/workflows/carts.yml) · [MIT license](LICENSE)
