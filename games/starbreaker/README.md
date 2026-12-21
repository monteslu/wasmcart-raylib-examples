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

A cannon hit or missile impact earns 15 points. Each kill adds 340 points. Breaking the flagship armor awards 500 points per surviving hull segment. The flagship stops firing and two pilots eject. Release the fire and seeker buttons to arm the tractor beam.

## Rescue and docking

| Recovering a pilot | Docking at the flagship |
|---|---|
| ![Pulling an escape pod toward the cockpit](../../art/starbreaker/screenshot-9.png) | ![Clamping onto the open bay](../../art/starbreaker/screenshot-10.png) |

You can board straight away or recover one or both pilots first. Each rescue awards **750 points** and adds one gold segment to your suit for the entire boarding fight. Clearing a deck can restore a lost gold segment.

* **Rescue.** Aim at a mint SOS signal within 55 meters. Hold West or Z until the pod reaches you. You can turn toward the next pod while the first one reels in. Releasing the button drops the tether. The pods have 25 seconds of life support on Easy, 18 on Arcade or Remix and 12 on Expert.
* **Approach.** Hold East or X to turn toward the gold BAY marker. Use the right shoulder or W to close the distance. If a tower blocks the line, climb or fly around it.
* **Dock.** Within 55 meters, aim at the bay and hold South or Space until the collar opens and you enter the airlock. Release to cancel. Docking stays available after the rescue timer expires.

## Boarding the flagship

| Action | Pad | Keyboard |
|---|---|---|
| Walk forward or back | Up / Down | Up / Down or W / S |
| Turn | Left / Right or right stick horizontal | Left / Right |
| Strafe | Left / Right shoulder | A / D |
| Automatic rifle | Hold South | Hold Space |
| Barrier | East | X |
| Breach grenade | West | Z |
| Reverse current on the generator deck | North | V |

**Airlock.** Face a sentry within 16 meters. The reticle turns gold as the rifle locks onto the red eye. A grenade deals seven damage to the target and three to its partner. Keep firing the rifle while the grenade recharges. When an eye flares white, strafe or tap Barrier. The barrier lasts just under a second, absorbs plasma for 90 points per shot and takes three seconds to recharge.

**Generator room.** The blue arcs power the next two sentries. Walk between the blue rails and watch the white marker sweep across the meter. Tap North or V inside the teal zone to send the charge back down a cable. Each successful reversal destroys one sentry and restores your barrier charge. A miss briefly locks the switch. You can keep moving and shielding while you wait for another pass.

| Airlock | Generator room |
|---|---|
| ![Breaking the airlock sentries](../../art/starbreaker/screenshot-4.png) | ![Reversing the current](../../art/starbreaker/screenshot-5.png) |

**Engine room.** The ceiling cannon marks your position, then fires after a delay. The white dot on the radar is you. The ring shows where the strike will land. Once it appears, strafe out of it or time your barrier. For a 600-point bonus, move close to a sentry before the cannon locks. When its dot turns gold, step away and let the cannon hit it.

**Reactor.** The core fires three bolts in a fan. Activate your barrier just before contact to return a bolt for six damage and 250 bonus points. The cannon keeps firing while you fight the core. Watch the ring even when the reactor fills your view.

| In the firing line | Returning fire | Reactor |
|---|---|---|
| ![A sentry inside the strike zone](../../art/starbreaker/screenshot-6.png) | ![The cannon takes out its own sentry](../../art/starbreaker/screenshot-7.png) | ![Incoming reactor volley](../../art/starbreaker/screenshot-8.png) |

Clearing a pair of sentries restores one suit segment. When the bulkhead lights turn mint, walk through the middle of the door. Each suit segment left when the core breaks earns 330 points.

An empty suit ends the run. Retry launches you back into the city.

Use Up or Down on the title screen to choose difficulty. Easy gives a wider firing cone and ten hull segments. Expert gives five segments against faster, better-aimed shots. Win to unlock Remix, where even the first patrol fires spreads.

## Behind the scenes

[Flight and combat](../starbreaker.c) share the tower coordinates used by [the city and cockpit renderer](spire.h). [Tractor controls](tether.h) track the pods and [the recovery renderer](salvage.h) draws the pilots, tethers and magnetic collar. [orbit.fs](orbit.fs) maps the planet and stars to your view direction. [alloy.fs](alloy.fs) shades the illuminated windows, instrument panels, plasma shields and supernova clouds. The [boarding simulation](breach.h) and [first-person renderer](vault.h) share sentry positions and bulkhead locations. [induction.h](induction.h) draws the generator, the timed switch and the cannon radar. [deck.fs](deck.fs) shades the sentry lenses, lights the decks and animates the reactor.

![Later in the run](../../art/starbreaker/screenshot-2.png)
