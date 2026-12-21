# Starbreaker

![Gameplay](../../art/starbreaker/screenshot-1.png)

Fly a gunship through a city under siege. You control the throttle and heading. Stop and pivot to face a pursuer, reverse out of a firing lane, or circle the flagship while keeping its relays in your sights. Clear three squadrons and disable the flagship. Board it on foot and destroy its reactor.

## Flight controls

| Action | Pad | Keyboard |
|---|---|---|
| Turn left or right, aim up or down | Left stick or D-pad | Arrows |
| Thrust forward | Right shoulder | W |
| Reverse | Left shoulder | S |
| Strafe left or right | Right stick horizontal | A / D |
| Rise or descend | Right stick up or down | E / Q |
| Launch, fire twin cannons or retry | South | Space |
| Fire a guided missile | West | Z |
| Defensive pulse | East | X |
| Switch cockpit and chase views | North | V |
| Pause or resume | Start | Enter |

Release the shoulders to slow to a hover. In the cockpit, check the lower left radar for red contacts and the lower right display for altitude and bank. Pink arrows point toward enemies outside your view. At the city limit, turn back toward the fleet.

A segmented mint ring marks your weapon lock. Turn to put an enemy under your center sight, then hold fire. If a tower blocks the shot, climb above it or strafe out of cover. A tower also blocks incoming plasma. Hitting the building itself costs a hull segment.

![Chase view above the city](chase.png)

## Weapons and repairs

* **Cannons** build flux. Land 14 ordinary hits to trigger a burst of overdrive. The braided beams fire faster and hit twice as hard. Damage drains stored flux.
* **Seekers** home in on a locked target and deal nine points of damage. Their reload takes 2.2 seconds. Launch one at a healthy fighter or an armored relay. Switch to another target while it flies.
* **Pulse** clears nearby plasma for just over half a second, awarding 60 points per bolt. Normal recharge takes about three seconds.
* **Counter** by pulsing when an incoming bolt is close enough for **PULSE NOW**. You get 500 extra points, overdrive for 1.7 seconds and a shorter pulse recharge of 1.4 seconds.
* **Repair** by flying through a floating green cross for 450 points and one hull segment. Each wave has one beacon. Clearing a squadron also repairs one segment.

## The fight

1. **Patrol.** Three fighters approach from the city center. Fire on the middle ship, then turn toward a wingman.
2. **Interceptors.** Four fast fighters break formation and try to get behind you. Strafe and turn to keep them in sight.
3. **Gunships.** Five ships fire spreads. Change direction after they shoot. A close counter can buy time to clear several targets.
4. **Flagship.** Shoot both orbiting relays to drop the pink shield. Lock on to the armored hull. Watch for orange charges on its cannons before a volley. At half strength the fins shatter and the guns switch to a fast five-way barrage.

A cannon hit or missile impact earns 15 points. Each kill adds 340 points. Breaking the flagship armor awards 500 points per surviving hull segment. You board automatically as the armor bursts.

## Boarding the flagship

| Action | Pad | Keyboard |
|---|---|---|
| Walk forward or back | Up / Down | Up / Down or W / S |
| Turn | Left / Right or right stick horizontal | Left / Right |
| Strafe | Left / Right shoulder | A / D |
| Automatic rifle | Hold South | Hold Space |
| Barrier | East | X |
| Breach grenade | West | Z |

| Sentry deck | Power core |
|---|---|
| ![Firing across the deck](../../art/starbreaker/screenshot-4.png) | ![Breaking the reactor](../../art/starbreaker/screenshot-5.png) |

Look for the sentries with red camera eyes. Approach to within 16 meters and turn until your sight turns gold. Your rifle tracks their height. Fire a grenade at one to deal seven damage to it and three to its partner. Keep firing the rifle while the grenade recharges.

When an eye flares white, strafe across the shot or tap Barrier. For just under a second, the barrier absorbs plasma and awards 90 points per shot. It takes three seconds between activations.

Clear each pair of sentries to recover one suit segment and open the way forward. Walk through the middle of the bulkhead when its lights change from red to mint. The last pair protects a rotating reactor. Keep moving across the core’s line of fire while you break it. Each surviving suit segment earns another 330 points.

An empty suit ends the run. Retry launches you back into the city.

Use Up or Down on the title screen to choose difficulty. Easy gives a wider firing cone and ten hull segments. Expert gives five segments against faster, better-aimed shots. Win to unlock Remix, where even the first patrol fires spreads.

## Behind the scenes

[Flight and combat](../starbreaker.c) share the tower coordinates used by [the city and cockpit renderer](spire.h). [orbit.fs](orbit.fs) maps the planet and stars to your view direction. [alloy.fs](alloy.fs) shades the illuminated windows, instrument panels, plasma shields and supernova clouds. The [boarding simulation](breach.h) and [first-person renderer](vault.h) share sentry positions and bulkhead locations. [deck.fs](deck.fs) lights the decks and animates the reactor.

![Later in the run](../../art/starbreaker/screenshot-2.png)
