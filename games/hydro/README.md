# Hydro Rush

![Gameplay](../../art/hydro/screenshot-1.png)

Race Vega’s teal hydroplane from the bright lagoon through the Narrows and into the sunset. Beat Vega across the 24th gate line before time runs out for Gold and 3,000 points. Finish in time but behind Vega for Silver. Either finish unlocks Remix. A missed gate costs your streak and its time bonus, but you can still finish.

| Action | Pad | Keyboard |
| --- | --- | --- |
| Steer | Left stick or D-pad | Left / Right |
| Turbo | Tap South | Space |
| Time a landing | Tap South in the green zone | Space |
| Carve | Hold East | X |
| Barrel roll | West | C |
| Switch cockpit / chase view | North | V |
| Pause | Start | Enter |

**Draft for a pass.** Stay in the white wake 5–23 metres behind Vega for half a second while both boats are on the water. When the bar fills, pull three metres to either side for a free slingshot boost and 350 points. Vega steers away in close quarters and can boost at the gate. Watch the lead distance on the left.

**Line up the gold chevron between the flags.** A clean pass buys 1.24 seconds (1.32 on Expert) and restores 14 units of boost. Enter within one metre of centre for 180 points instead of 100. Successive hits multiply that score up to five times. Every fifth consecutive pass refills the entire turbo tank.

**Launch off the six striped ramps.** Cross within 2.9 metres of the centre of gates 1, 5, 10, 13, 18 and 22 for 125 points each. Keep steering in the air. The first tap of Turbo commits your landing. Tap in the final 0.30 seconds, as the meter enters the green zone, for 600 more points, 0.65 seconds and a free boost. An early tap cuts the engine speed on impact. Skip the tap for a safe landing.

**Roll for points.** Press West or C while the Roll prompt is visible. Steering left starts a left roll. The boat takes 0.65 seconds to rotate. Wait until it’s upright before locking in the landing. Starting late shortens the green zone. A perfect roll earns 1,450 points and restores 33 charge in addition to the time and speed bonus.

**Choose your view.** The cockpit has a live speedometer on the left and turbo gauge on the right. The horizon turns through a full rotation during a cockpit roll. Use chase view for a steady horizon.

Turbo costs 33 of 100 units and lasts just under a second. Save it for exits. Carving slows the boat and tightens steering. At the finish, every unused second adds 125 points.

Easy gives you wider gates and 25 seconds at launch. Arcade starts with 18. Expert narrows the gaps and starts with 12. Earn a medal to unlock Remix, where gates move sideways.

Choose difficulty with Up and Down on the title screen. After a finish or timeout, press South to retry or East for the title.

| Racing Vega | Rolling into the sunset |
|---|---|
| ![Racing Vega from the cockpit](../../art/hydro/screenshot-2.png) | ![Barrel roll](../../art/hydro/screenshot-3.png) |

## Build

From the repository root, run `bash scripts/build.sh hydro`. The cart lands in `dist/hydro.wasc`. Test the simulation with `bash scripts/expedition.sh hydro`.

The water shader and the CPU evaluate the same three swells. The hull samples those heights fore and aft to follow the chop. Its twin lofted floats, turbine vanes and canopy are built in C. The fragment shader combines moving normal detail, refracted sand, foam, wake and sun glints.

![Approaching the Narrows](../../art/hydro/screenshot-5.png)
