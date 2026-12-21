# Neon Pursuit

![Gameplay](../../art/neon/screenshot-1.png)

Intercept three gold couriers on a rain-soaked expressway. The gold arrow shows your target and its distance ahead. Steer alongside the arrow and close to within 5.6 metres. You have 58 seconds, and a courier reaching the 1,800 metre exit ends the chase.

| Action | Pad | Keyboard |
| --- | --- | --- |
| Steer | Left stick or D-pad | Left / Right |
| Nitro | Tap South | Space |
| Brake | Hold East | X |
| Pause | Start | Enter |

**Use nitro to punch through traffic.** Each burst costs 36 of 100 units and protects you for a little over a second. The cyan bar refills gradually. Close passes give 15 units and 140 points. Keep threading through traffic within 2.8 seconds of each pass to build a multiplier up to five. An unprotected collision breaks the chain. Each interception adds 25 units and 1,000 points. Braking gives you extra steering authority.

**Get a free slingshot.** Sit on the tail of an ordinary car within 21 metres for about a third of a second. When the slipstream meter fills, dodge to one side and stay close as you pass. Aim for a gap of less than a metre between the two cars. A successful pass adds 450 bonus points and launches a full nitro burst, even with an empty tank. Smashing through the car forfeits that bonus.

The green segments show your remaining armour. An unprotected collision costs one segment and slows you down. Brief immunity after a crash gives you time to steer clear. Lose the last segment and the car is wrecked. Finish with armour intact and distance to spare for bonus points.

Choose Easy, Arcade or Expert with Up and Down. Faster couriers and fewer armour segments make Expert tougher. A medal unlocks Remix, where traffic drifts across the lanes. South retries after the result screen. East returns to the title.

## Build

From the repository root, run `bash scripts/build.sh neon`. The cart lands in `dist/neon.wasc`. Test the simulation with `bash scripts/expedition.sh neon`.

The city, bridge and underpass are built along a straight route in simulation space. A vertex shader bends the route ahead, with the same transform applied to the target marker. The asphalt shader uses puddles and road grain to break up the reflected street lights and tail lights.

![Later in the run](../../art/neon/screenshot-2.png)
