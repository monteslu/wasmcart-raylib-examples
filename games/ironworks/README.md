# Ironworks

![Gameplay](../../art/ironworks/screenshot-1.png)

Silence four furnaces by blasting the cyan reactors out of their cooling towers. Each furnace has its own ammunition supply. Lose your last shell with a reactor still running and the mill wins.

## Running the magnetic cannon

| Action | Pad | Keyboard |
|---|---|---|
| Aim | D-pad or left stick | Arrows |
| Arm, fire or retry | South | Space |
| Magnetize an airborne shell | East | X |
| Pause or resume | Start | Enter |

Tap fire for a single shell. Holding fire launches the next shell when the previous one lands. The white sight follows your aim. A thin circle marks the blast radius at the projected impact point. You can line up the next shot while the first is flying.

Holding the magnet button as you fire pulls nearby blocks into the shell before it explodes. For a wider implosion, let the shell travel about two thirds of the way to the target before pressing East or X. Catch the last eight ticks of flight for **PERFECT MAGNET**. The bar at the lower right turns mint when the magnet is ready again.

## Getting more from each shell

* **Cyan reactors** are worth 700 points. Destroy all of them to advance.
* **Double hits** recover one shell when you break at least two reactors with one shot. Try a perfect magnet halfway between two stacked reactors.
* **Orange powder cells** are worth 300 points and trigger a second explosion. Hit one near a reactor to take both out in one shot.
* **Casings** are worth 40 points. Collapse a column from below and the remaining blocks fall together.
* **Unused shells** are worth 250 points each at the end of a furnace.

## Through the mill

**Smelter** has three stationary towers. Try a shot between the left reactor and its orange neighbor.

**Waterworks** has a sliding platform beside a waterwheel. Lead it slightly, then wait for the blocks to settle.

**Sky Dock** sends the center section and outer towers in opposite directions under a freight airship. A well-timed magnetic shot can catch two towers.

| Waterworks | Sky Dock |
|---|---|
| ![Waterwheel and spillways](../../art/ironworks/screenshot-2.png) | ![Airship overhead](../../art/ironworks/screenshot-3.png) |

**Dynamo** has five armored arms spinning around a red core. Aim ahead of a moving arm. A perfect magnet can catch two adjacent arms near the ends of their orbit. Once the core turns cyan, hit it three times to destroy the mill.

Use Up or Down on the title screen to change difficulty. Easy gives more shells and slower platforms. Expert starts with six shells and adds one per furnace. Win to unlock Remix, which moves the towers from the first shot.

## How it works

[ironworks.c](../ironworks.c) models the stacks, debris, pressure gauge, counter-moving platforms and final turbine. [mill.h](mill.h) builds the moving waterwheel, freight airship and dynamo. [foundry.fs](foundry.fs) draws the molten metal, oxidized steel and moving blast light. [fumes.fs](fumes.fs) layers wind-driven smoke behind the mill.

![Final meltdown](../../art/ironworks/screenshot-5.png)
