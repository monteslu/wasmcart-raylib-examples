# Neon Pursuit

![Gameplay](../../art/neon/screenshot-1.png)

Explore an island after a rainstorm. The Sunset Strip faces the sea. Follow it north past the wheel and the lighthouse, drift through the downtown nightlife, or collect the six hidden caches in the plazas.

## Driving

| Action | Pad | Keyboard |
| --- | --- | --- |
| Accelerate | South or Up | Space or Up |
| Steer | Left stick or D-pad | Left / Right |
| Brake, then reverse | Down | Down |
| Handbrake drift | Hold East while steering | X |
| Toggle cockpit | North | V |
| Change radio station | West | C |
| Step out or return to car | Left shoulder | E |
| Pause | Start | Enter |

Hold the handbrake through a turn at speed, then release when the yellow meter is over half full. You get a burst of nitro, protection from collisions and 120 points on a job. The longer the slide, the longer the boost. Slow down before a tight corner to avoid sliding into a shop.

The map faces north. The white arrow shows your heading. Teal squares are open plazas. Cut across them to lose a patrol or grab a glowing cache for 300 points. Each cache you take during a job also adds three seconds.

## Explore on foot

| Behind the wheel | Back on foot |
|---|---|
| ![Driving at sunset](cockpit.png) | ![Standing beside the parked car](walk.png) |

Slow to 21 km/h or less before stepping out. Turn with Left or Right, walk forward or back with Up and Down, sprint with South or Space and jump with East or X. Look around with the right stick or tilt the view with I and K. Your parked car stays on the map. Approach it and press Left Shoulder or E to get back in.

You can collect the six plaza caches on foot or in the car. A live job keeps counting down while you walk.

## Courier run

You can free drive without a timer or police until you enter the gold ring straight ahead of the starting point. Pick up the package there, make three drops and reach the safehouse. The gold line suggests a route. Any path works.

Each pickup or drop adds a patrol to the chase. Watch for flashing red and blue dots on the map. A ram costs you speed and pushes the arrest meter up. Break contact to bring it down. Fill the meter or miss the deadline and the run ends. Every delivery pays 1,000 points. Escaping adds 500 and another 50 per second left.

Select a difficulty with Up and Down before starting. Easy gives 105 seconds, Arcade 78 and Expert 57. Earn a medal to unlock Remix, with alternate destinations. South retries after the result screen and East returns to the title.

## Build

From the repository root run `bash scripts/build.sh neon` to create `dist/neon.wasc`. Run `bash scripts/expedition.sh neon` to check free drive, reversing, plaza rewards, arrest, timeout and completed runs at every difficulty.

![Later in the run](../../art/neon/screenshot-2.png)
