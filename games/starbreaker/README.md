# Starbreaker

![Gameplay](../../art/starbreaker/screenshot-1.png)

Sweep the patrols out of the debris belt and bring down the flagship. This is a solo score attack. Hull damage carries between waves, so an early hit can matter all the way to the final volley.

## Flying

| Action | Pad | Keyboard |
|---|---|---|
| Fly and aim | Left stick or D-pad | Arrows |
| Launch, fire twin cannons or retry | South | Space |
| Pulse | East | X |
| Pause or resume | Start | Enter |

Steer toward the pilot lights on the approaching ships. The targeting computer snaps to the nearest ship in your firing cone and shows a mint **LOCK** ring. Hold fire as you turn. Keep moving after the burst leaves a hostile ship. Its aim is fixed when it shoots.

The rocks give you a sense of speed. Only red plasma can damage the hull. Pulse wipes incoming plasma for a little under a second, awarding 60 points per bolt. Wait for the meter to turn mint again before pulsing. It takes 3.6 seconds to recharge.

## Flight plan

1. **Patrol.** Track the middle fighter first. The others weave across either side.
2. **Interceptors.** Four ships orbit an empty center. Follow one around the ellipse, then cut across to the next.
3. **Gunships.** Five ships dive in sequence. Their guns fire a spread. Save a pulse for two overlapping volleys.
4. **Flagship.** Keep your lock on the core. At half strength the outer fins shatter and the guns switch to a faster five-way barrage. Cross the stream between bursts.

A hit earns 15 points and a kill adds 340. Clearing a patrol repairs one hull segment. Destroy the flagship for 500 extra points per surviving segment.

Use Up or Down on the title screen to choose difficulty. Easy widens the firing cone and increases hull capacity. Expert gives you four hull segments against faster bolts. Win to unlock Remix, where even the first patrol fires spreads.

## Behind the scene

The ringed planet, its bands, the nebula and the star field are synthesized in [orbit.fs](orbit.fs). [The game](../starbreaker.c) builds the ships in local coordinates and deforms the rocks into irregular rotating bodies. [alloy.fs](alloy.fs) shades the panels, craters and hot exhaust. The shared arcade renderer applies bloom.

![Later in the run](../../art/starbreaker/screenshot-2.png)
