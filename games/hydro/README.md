# Hydro Rush

![Gameplay](../../art/hydro/screenshot-1.png)

Take a twin-jet hydroplane from the bright lagoon through the Narrows and into the sunset. Pass the 24th gate line before the countdown expires. A missed gate costs your streak and its time bonus, but you can still finish.

| Action | Pad | Keyboard |
| --- | --- | --- |
| Steer | Left stick or D-pad | Left / Right |
| Turbo | Tap South | Space |
| Time a landing | Tap South in the green zone | Space |
| Carve | Hold East | X |
| Pause | Start | Enter |

**Line up the gold chevron between the flags.** A clean pass buys 1.24 seconds (1.32 on Expert) and restores 14 units of boost. Enter within one metre of centre for 180 points instead of 100. Successive hits multiply that score up to five times. Every fifth consecutive pass refills the entire turbo tank.

**Launch off the six striped ramps.** Cross within 2.9 metres of the centre of gates 1, 5, 10, 13, 18 and 22 for 125 points each. Keep steering in the air. The first tap of Turbo commits your landing. Tap in the final 0.30 seconds, as the meter enters the green zone, for 600 more points, 0.65 seconds and a free boost. An early tap cuts the engine speed on impact. Skip the tap for a safe landing.

Turbo costs 33 of 100 units and lasts just under a second. Save it for exits. Carving slows the boat and tightens steering. At the finish, every unused second adds 125 points.

Easy gives you wider gates and 25 seconds at launch. Arcade starts with 18. Expert narrows the gaps and starts with 12. Earn a medal to unlock Remix, where gates move sideways.

Choose difficulty with Up and Down on the title screen. After a finish or timeout, press South to retry or East for the title.

## Build

From the repository root, run `bash scripts/build.sh hydro`. The cart lands in `dist/hydro.wasc`. Test the simulation with `bash scripts/expedition.sh hydro`.

The water shader and the CPU evaluate the same three swells. The hull samples those heights fore and aft to follow the chop. Its twin lofted floats, turbine vanes and canopy are built in C. The fragment shader combines moving normal detail, refracted sand, foam, wake and sun glints.

![Later in the run](../../art/hydro/screenshot-2.png)
