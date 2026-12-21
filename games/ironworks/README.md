# Ironworks

![Gameplay](../../art/ironworks/screenshot-1.png)

Silence three furnaces by blasting the cyan reactors out of their cooling towers. Each furnace has its own ammunition supply. Lose your last shell with a reactor still running and the mill wins.

## Running the magnetic cannon

| Action | Pad | Keyboard |
|---|---|---|
| Aim | D-pad or left stick | Arrows |
| Arm, fire or retry | South | Space |
| Charge an airborne shell | Hold East | Hold X |
| Pause or resume | Start | Enter |

Tap fire for a single shell. Holding fire launches the next shell when the previous one lands. The white sight follows your aim. A thin circle marks the blast radius at the projected impact point. You can line up the next shot while the first is flying.

Holding the magnet button as you fire widens the blast. You can also engage it during flight. The bar at the lower right turns mint when the cannon can use it again.

## Getting more from each shell

* **Cyan reactors** are worth 700 points. Destroy all of them to advance.
* **Orange powder cells** are worth 300 points and trigger a second explosion. Hit one near a reactor to take both out in one shot.
* **Casings** are worth 40 points. Collapse a column from below and the remaining blocks fall together.
* **Unused shells** are worth 250 points each at the end of a furnace.

The first furnace has three stationary towers. Try a shot between the left reactor and its orange neighbor. The second has a sliding platform. Lead it slightly, then wait for the blocks to settle. In the final furnace the center section and outer towers move in opposite directions. A well-timed magnetic shot can catch two towers.

Use Up or Down on the title screen to change difficulty. Easy gives more shells and slower platforms. Expert starts with six shells and adds one per furnace. Win to unlock Remix, which moves the towers from the first shot.

## Behind the scene

[ironworks.c](../ironworks.c) models the stacks, debris, pressure gauge and counter-moving platforms. [foundry.fs](foundry.fs) draws the molten metal, oxidized steel and moving blast light. [fumes.fs](fumes.fs) layers wind-driven smoke behind the mill.

![Later in the run](../../art/ironworks/screenshot-2.png)
