# Starbreaker

![Gameplay](../../art/starbreaker/screenshot-1.png)

Launch above the city, climb past the spires and bring down the flagship. This is a solo score attack. Hull damage carries between waves, so an early hit can matter all the way to the final volley.

## Flying

| Action | Pad | Keyboard |
|---|---|---|
| Fly and aim | Left stick or D-pad | Arrows |
| Launch, fire twin cannons or retry | South | Space |
| Pulse | East | X |
| Toggle cockpit or chase camera | North | V |
| Pause or resume | Start | Enter |

Steer toward the pilot lights on the approaching ships. The targeting computer snaps to the nearest ship in your firing cone and marks it with a segmented mint ring. Hold fire as you turn. Keep moving after the burst leaves a hostile ship. Its aim is fixed when it shoots.

You start inside the cockpit. Steer through a green repair beacon for 450 points and one hull segment up to your maximum. Switch to the chase camera for a clear view of your wings.

![Chase view above the city](chase.png)

The rocks give you a sense of speed. Only red plasma can damage the hull. Pulse wipes incoming plasma for a little under a second, awarding 60 points per bolt. Wait for the meter to turn mint again before pulsing. The standard recharge takes 3.6 seconds.

### Counter and overdrive

If a bolt is heading straight at you, wait for **PULSE NOW**. A close counter earns 500 extra points, cuts pulse recharge to 1.5 seconds and immediately gives you 1.75 seconds of overdrive. Your cannons fire faster and hit twice as hard. Hold fire and sweep the braided beams through the formation.

You can also earn overdrive by landing 14 ordinary hits. Watch the flux meter under the score. Hull damage drains accumulated flux. You keep flux between waves.

## Flight plan

1. **Patrol.** Track the middle fighter first. The others weave across either side.
2. **Interceptors.** Four ships orbit an empty center. Follow one around the ellipse, then cut across to the next.
3. **Gunships.** Five ships dive in sequence. Their guns fire a spread. Save a pulse for two overlapping volleys.
4. **Flagship.** Shoot the two orbiting relays to drop the pink shield, then turn toward the core. Bright orange charges at the gun barrels signal an incoming salvo. At half strength the outer fins shatter and the guns switch to a faster five-way barrage. Cross the stream between bursts.

A hit earns 15 points and a kill adds 340. Clearing a patrol repairs one hull segment. Destroy the flagship for 500 extra points per surviving segment.

Use Up or Down on the title screen to choose difficulty. Easy widens the firing cone and increases hull capacity. Expert gives you four hull segments against faster bolts. Win to unlock Remix, where even the first patrol fires spreads.

## Behind the scene

[The spires and cockpit](spire.h) frame the climb into orbit. The ringed planet, its bands, the nebula and the star field are synthesized in [orbit.fs](orbit.fs). [The game](../starbreaker.c) builds the ships in local coordinates and deforms the rocks into irregular rotating bodies. [alloy.fs](alloy.fs) shades the panels, craters, hot exhaust, plasma shields and supernova clouds. The shared arcade renderer applies bloom.

![Later in the run](../../art/starbreaker/screenshot-2.png)
