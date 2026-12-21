#include <stdbool.h>
static bool walking, insideGallery;
static int districtStart = 4, banked;
static bool roaming;
static bool onWire(void);
static bool canShootPhoto(void);
static bool nitroReady, chooseBike;
static const char *vaultNames[] = {"PIER PAYROLL", "WEST EXCHANGE", "GLASS VAULT", "SKYJACK",
                                   "THE WIRE"};
static const int payouts[] = {2500, 4250, 6000, 8100, 9600};
#define SHOWCASE 2
#define STYLE 2
#define NAME "NEON PURSUIT"
#define MOVE (walking || (mode == TITLE && districtStart != 3) ? "Walk" : "Steer")
#define PRIMARY (walking || (mode == TITLE && districtStart != 3) ? "Sprint" : "Gas")
#define SECONDARY (walking || (mode == TITLE && districtStart != 3) ? "Jump" : "Drift")
#define PROMPT "Enter"
#define TIP                                                                                        \
    (insideGallery ? "Jump amber, duck blue, slip through the gap. R / F to take or exit."         \
     : onWire()    ? "North / V to talk. R / F for an alternate choice or decoy."                  \
     : districtStart == 3 && !walking                                                              \
         ? "R / F fires EMP. Brake with Down and dismount with L / E."                             \
     : walking ? "Fire with North or F. Move off the red sights. Jump to dodge."                   \
               : "Down brakes and reverses. Release a charged drift to boost.")
#define RULE                                                                                       \
    (districtStart == 4 ? "Steal the wire. Sell the evidence or help a witness go public."         \
     : districtStart == 3                                                                          \
         ? "Ride close. Hold R or F to disable the drone. Retrieve its black box."                 \
         : "Rob a vault on foot or take a car and work the streets.")
static void readAccount(int value);
static bool cityInput(void);
static void cityPanel(void);
static bool cityOpen, canContinue;
#include "arcade.h"
#include "neon/dispatch.h"
#define P(x, y, z) ((Vector3){x, y, z})

// The city lives in the XZ plane. Y in a Vector2 is world Z. North is -Z.
static Vector2 driver, target, patrol[4];
static float heading, course, chase, motor, steer, skid, elapsed, boostPower;
static float policeYaw[4], danger, deadline, heat;
static int job, nitro, flash, hit, popup, ticket, scenic;
static const Vector2 tokens[] = {{160, 32},  {96, -96}, {-32, -96},
                                 {-160, 32}, {-32, 96}, {96, 160}};
static const Vector2 route[] = {{192, 64}, {64, -64}, {-128, -128}, {-128, 128}, {128, 128}};
static const char *contracts[] = {"PICKUP", "GLASS MILE", "HIGHLINE", "SOUTH DOCK", "SAFEHOUSE"};
static float seed(int i) {
    unsigned u = (unsigned)(i + 74) * 3266489917u;
    u ^= u >> 15;
    u *= 2246822519u;
    return (u >> 8) / 16777216.f;
}
static Vector2 facing(float angle) { return V(sinf(angle), -cosf(angle)); }
static float arc(float a) { return atan2f(sinf(a), cosf(a)); }
static bool plaza(int x, int z) {
    return (x == 2 && z == 0) || (x == 1 && z == -2) || (x == -1 && z == -2) ||
           (x == -3 && z == 0) || (x == -1 && z == 1) || (x == 1 && z == 2);
}
// All city blocks and the minimap use the same footprint. Open boardwalks
// allow diagonal shortcuts that the patrol cars will not attempt.
static const Vector2 pressVan = {185.5f, 52.5f};
static bool inVan(Vector2 p, float pad) {
    return districtStart == 4 && fabsf(p.x - pressVan.x) < 1.12f + pad &&
           fabsf(p.y - pressVan.y) < 2.35f + pad;
}
static bool blocked(Vector2 p) {
    if (inVan(p, .38f))
        return true;
    if (fabsf(p.x) > 201.4f || fabsf(p.y) > 201.4f)
        return true;
    int ix = floorf(p.x / 64), iz = floorf(p.y / 64);
    if (plaza(ix, iz))
        return false;
    float x = fabsf(p.x - 64 * ix - 32), z = fabsf(p.y - 64 * iz - 32);
    return x < 21.2f && z < 21.2f;
}
static Vector2 crossing(Vector2 p) { return V(roundf(p.x / 64) * 64, roundf(p.y / 64) * 64); }
static unsigned taken;
enum { BIKE = 29, CUSTOM = 30 };
static int ride, bikeFire;
static bool ridingBike(void) { return !walking && ride == BIKE; }
static const Color carPalette[] = {{83, 134, 193, 255},
                                   {254, 213, 220, 255},
                                   {153, 37, 74, 255},
                                   {95, 195, 182, 255},
                                   {220, 119, 18, 255}};
static void pursuit(void);
static int squad(void);
static Vector2 traffic(int i);
#include "neon/walk.h"
#include "neon/raid.h"
#include "neon/traffic.h"
#include "neon/buyer.h"
#include "neon/intercept.h"
#include "neon/crowds.h"
#include "neon/wire.h"
static const Vector2 galleryDoor = {182.6f, 83};
#include "neon/city.h"
#include "neon/press.h"
#include "neon/gallery.h"
static bool roadClear(Vector2 p);
#include "neon/collision.h"
static void reset(void) {
    insideGallery = false;
    press = (PressCamera){0};
    canContinue = cityOpen = false;
    pin = -1;
    homeRide = 0;
    walking = false;
    doorHint = 0;
    driver = V(192, 128);
    target = route[0];
    steer = heading = course = chase = motor = skid = elapsed = boostPower = 0;
    hit = job = flash = popup = nitro = score = ticket = scenic = 0;
    heat = danger = deadline = 0;
    resetTraffic();
    resetCollisions();
    newStreet();
    newFlight();
    resetCrowds();
    roaming = false;
    startWire();
    for (int i = 0; i < 28; i++)
        getaway[i] = (Getaway){0};
    lastDriven = ride;
    saleTicks = dents = lastSale = 0;
}
// Patrols stay on the street grid at range, cutting across the final
// intersection only when they have a clear line to the getaway car.
// The lead car investigates the report. Backup fans out down different
// exits after two seconds, even if the player has doubled back on foot.
static Vector2 searchPoint(int i) {
    if (!wanted)
        return driver;
    if (!i || unseen < 120)
        return lastSeen;
    Vector2 center = crossing(lastSeen);
    int exit = 0;
    for (int j = 0; j < 4; j++) {
        Vector2 p = Vector2Add(center, Vector2Scale(facing(j * PI / 2), 64));
        if (!blocked(p) && ++exit == i)
            return p;
    }
    return center;
}
static Vector2 pursuitPoint(Vector2 cop, int i) {
    Vector2 quarry = searchPoint(i);
    Vector2 c = crossing(cop), end = crossing(quarry);
    if ((fabsf(quarry.x - cop.x) < 11 || fabsf(quarry.y - cop.y) < 11 ||
         Vector2Distance(cop, quarry) < 23) &&
        (wanted ? sight(cop, quarry) : !blocked(Vector2Lerp(cop, quarry, .5f))))
        return quarry;
    if (Vector2Distance(c, end) < 1)
        return c;
    Vector2 delta = Vector2Subtract(end, c);
    if (fabsf(c.x - cop.x) > 3) {
        if (fabsf(delta.x) < 1)
            return c;
        return V(c.x + copysignf(64, delta.x), c.y);
    }
    if (fabsf(c.y - cop.y) > 3) {
        if (fabsf(delta.y) < 1)
            return c;
        return V(c.x, c.y + copysignf(64, delta.y));
    }
    if (fabsf(delta.x) > 1 && (fabsf(delta.y) < 1 || i % 2))
        return V(c.x + copysignf(64, delta.x), c.y);
    return V(c.x, c.y + copysignf(64, delta.y));
}
static void pursuit(void) {
    float nearest = 999;
    for (int i = 0; i < squad(); i++) {
        Vector2 p = patrol[i], aim = pursuitPoint(p, i);
        float d = Vector2Distance(p, driver);
        // A wall also breaks arrest contact.
        if (wanted && d < 8 && !sight(p, driver))
            d = 8;
        if (patrolStun[i]) {
            patrolStun[i]--;
            Vector2 pushed = Vector2Add(p, Vector2Scale(policePush[i], 1.f / 60));
            if (!blocked(pushed))
                patrol[i] = pushed;
            policePush[i] = Vector2Scale(policePush[i], .93f);
            continue;
        }
        nearest = fminf(nearest, d);
        float speed = (difficulty == EASY     ? 13
                       : difficulty == EXPERT ? 21
                                              : 17) +
                      squad() * 1.58f + 1.2f * i;
        speed = fminf(speed, 27);
        if (d < 5)
            speed = 0;
        Vector2 next = Vector2MoveTowards(p, aim, speed / 60);
        if (wanted) {
            bool occupied = walking && Vector2Distance(parked, next) < 4.85f;
            for (int j = 0; j < i; j++)
                occupied |= Vector2Distance(patrol[j], next) < 4.6f;
            if (occupied)
                continue;
        }
        if (!blocked(next))
            patrol[i] = next;
        else
            patrol[i] = Vector2MoveTowards(p, crossing(p), .32f);
        policeYaw[i] = atan2f(aim.x - p.x, p.y - aim.y);
    }
    heat = Clamp(1 - nearest / 64, 0, 1);
    danger = Clamp(danger + (nearest < 8 ? Clamp((21 - fabsf(motor)) / 9, -.35f, 1) : -1.3f) /
                                ((difficulty == EASY ? 4.5f : 3.25f) * 60),
                   0, 1);
    if (danger >= 1)
        finish("BUSTED", false);
}
static bool roadClear(Vector2 p) {
    if (blocked(p) || inVan(p, 1.36f) || nearGetaway(p, ridingBike() ? 2.6f : 3.7f))
        return false;
    if (districtStart == 4 || roaming)
        for (int i = 0; i < 2; i++)
            if (i != mounted && Vector2Distance(p, bikes[i].pos) < (ridingBike() ? 1.4f : 2.3f) &&
                Vector2Distance(p, bikes[i].pos) < Vector2Distance(driver, bikes[i].pos))
                return false;
    int ix = floorf(p.x / 64), iz = floorf(p.y / 64);
    if (plaza(ix, iz))
        for (int k = -1; k <= 1; k += 2) {
            Vector2 plant = V(64 * ix + 32 + 16 * k, 64 * iz + 32 + (ix % 2 ? 16 : -16) * k);
            if (Vector2Distance(p, plant) < 5.35f &&
                Vector2Distance(p, plant) < Vector2Distance(driver, plant))
                return false;
        }
    return !spareHome() || Vector2Distance(p, homeCar) >= 3.7f ||
           Vector2Distance(p, homeCar) > Vector2Distance(driver, homeCar);
}
static void step(void) {
    if (insideGallery) {
        galleryStep();
        return;
    }
    if (enterGallery())
        return;
    elapsed += 1.f / 60;
    trafficStep();
    junctions();
    if (saleTicks)
        saleTicks--;
    if (hit)
        hit--;
    crashMotion();
    if (ticket)
        ticket--;
    if (popup)
        popup--;
    if (flash)
        flash--;
    if (nitro)
        nitro--;
    if (pressStep()) {
        stepCrowds();
        return;
    }
    float vertical = axis(1);
    // The record stand and the city share one world. A job only locks in
    // when the player makes a choice, starts a heist or accepts a delivery.
    if (districtStart == 4 && wire.phase == TIPOFF) {
        float booth = Vector2Distance(driver, mica);
        if (!roaming && (booth > 18 || (nearbyRide() >= 0 &&
                                       pressed(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_E)))) {
            roaming = true;
            target = hotCar() ? yard : route[0];
        } else if (roaming && walking && booth < 13 && (pin < 0 || pin == 3) &&
                   !pressed(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_E) && quietCity() && !hotCar()) {
            roaming = false;
            target = mica;
        }
    }
    if (pin >= 0 && (!quietCity() || Vector2Distance(driver, stopAt(pin)) < 9))
        pin = -1;
    if (onWire()) {
        explore(vertical);
        wireStep();
        stepCrowds();
        return;
    }
    if (deliverCar())
        return;
    int oldRide = ride;
    if ((ride == 0 || ride >= BIKE) && walking) {
        homeRide = ride;
        homeCar = parked;
        homeYaw = parkedYaw;
    }
    bool wasWalking = walking;
    unsigned beforeTheft = taken;
    changeRide();
    if (!wasWalking && walking && mounted >= 0) {
        bikes[mounted] = (StreetBike){parked, parkedYaw};
        mounted = -1;
        ride = homeRide;
        parked = homeCar;
        parkedYaw = homeYaw;
    }
    if (!wasWalking && walking && hotCar()) {
        getaway[ride - 1] = (Getaway){parked, parkedYaw, dents, true};
        ride = homeRide;
        parked = homeCar;
        parkedYaw = homeYaw;
        target = route[0];
    }
    bool switched = wasWalking && !walking && lastDriven != ride;
    if (!walking)
        lastDriven = ride;
    if (!walking && ride != oldRide && !job) {
        pin = -1;
        if (hotCar())
            target = yard;
    }
    if (!job && switched) {
        if (wanted && unseen > 0) {
            wanted -= ((banked & 16) && wanted > 1) ? 2 : 1;
            unseen = 165;
            danger = heat = 0;
        } else if (!wanted && beforeTheft != taken)
            alertCops(1);
    }
    streetStep();
    if (mode != END)
        interceptStep();
    stepCrowds();
    if (mode == END)
        return;
    if (walking)
        explore(vertical);
    else {
        bool gas = down(A, KEY_SPACE) || vertical < -.25f;
        bool brake = vertical > .25f;
        bool drifting = down(B, KEY_X);
        if (!drifting && skid > .53f) {
            nitro = 28 + (int)(skid * 32);
            score += job ? 120 : 0;
            ping(8);
        }
        if (drifting && fabsf(steer) > .28f && motor > 9)
            skid = fminf(1, skid + .036f);
        else if (!drifting)
            skid = 0;
        boostPower = Lerp(boostPower, nitro ? 1 : 0, .11f);
        steer = Lerp(steer, axis(0), .32f);
        float wanted = brake                 ? -11
                       : drifting            ? (gas ? 15 : 0)
                       : nitro               ? (ridingBike() ? 49 : 42)
                       : gas && ridingBike() ? 39
                       : gas                 ? (ride ? (float[]){30, 24, 34}[(ride - 1) % 3] : 30)
                                             : 0;
        float change = brake && motor > 0       ? 42
                       : drifting && motor > 15 ? 28
                       : nitro                  ? 39
                       : gas                    ? (ridingBike() ? 26 : 19)
                                                : 11;
        int damage = wear[vehicleId()];
        if (damage > 45)
            wanted *= 1 - .009f * (damage - 45);
        if (damage == 100)
            motor = nitro = 0;
        else
            motor += Clamp(wanted - motor, -change / 60, change / 60);
        float turn = Clamp(motor / 6, -1, 1) * (ridingBike()            ? 1.17f
                                                : ride && ride % 3 == 2 ? .78f
                                                                        : 1.f);
        heading += steer * turn * (drifting ? .065f : .041f);
        if (fabsf(steer) < .2f) {
            float straight = roundf(heading / (PI * .5f)) * PI * .5f;
            if (fabsf(heading - straight) < .19f)
                heading = Lerp(heading, straight, .19f);
        }
        course += arc(heading - course) * (drifting ? .144f : ride && ride % 3 == 0 ? .28f : .4f);
        chase += arc(heading - chase) * .178f;
        driveStep();
    }
    for (int i = 0; i < 6; i++)
        if (!(scenic & (1 << i)) && Vector2Distance(driver, tokens[i]) < 7) {
            scenic |= 1 << i;
            ticket = 78;
            score += 300;
            if (job)
                deadline += 3;
            ping(6);
        }
    if (job) {
        deadline -= 1.f / 60;
        if (deadline <= 0) {
            finish("OUT OF TIME", false);
            return;
        }
        pursuit();
        if (mode == END)
            return;
    }
    if (districtStart != 3 && raid < 0 && !wanted && !walking && !hotCar() &&
        (!roaming || job || pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F)) &&
        Vector2Distance(driver, target) < 10) {
        ping(11);
        flash = 18;
        popup = 82;
        if (job)
            score += 1000;
        if (job == 4) {
            score += 500 + (int)(deadline * 50);
            streetWin("CLEAN GETAWAY", 4500);
            return;
        }
        if (!job)
            deadline = difficulty == EASY ? 105 : difficulty == EXPERT ? 57 : 78;
        patrol[job] = (Vector2[]){{192, -64}, {-64, -64}, {-192, -64}, {64, 128}}[job];
        if (difficulty == REMIX && job > 0)
            patrol[job].x = -patrol[job].x;
        policeYaw[job] = 0;
        job++;
        target = route[job];
        if (difficulty == REMIX)
            target.x = -target.x;
        danger *= .5f;
    }
}
static Color lit(Color c) { return Fade(c, .968f); }
static void lamp(Vector3 a, Vector3 b, float width, Color color) {
    DrawCylinderEx(a, b, width, width, 6, lit(color));
}
static void quad(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color color) {
    DrawTriangle3D(a, b, c, color);
    DrawTriangle3D(c, d, a, color);
    DrawTriangle3D(c, b, a, color);
    DrawTriangle3D(a, d, c, color);
}
static float carX, carZ, roll, carCos, carSin;
static Vector3 local(float x, float y, float z) {
    return P(carX + x * carCos - z * carSin, y - x * roll * .28f, carZ + z * carCos + x * carSin);
}
#include "neon/vehicle.h"
#include "neon/airwatch.h"
#include "neon/landmarks.h"
#include "neon/street.h"
// Streaks in world space follow the tail lights through bends and
// scatter as hot exhaust meets rain off the back tyres.
static void plumes(float time) {
    for (int side = -1; side <= 1; side += 2) {
        for (int j = 0; j < 19; j++) {
            float t = j / 19.f, u = t + 1.f / 19;
            float x = side * .83f;
            float z = 2.23f + t * 3.18f;
            float h = .67f - .43f * t;
            float w = (.025f + .064f * boostPower) * (1 - t);
            Color color = nitro ? SEA : C(ff214e);
            quad(local(x, h + w, z), local(x, h - w, z), local(x, h - w - .023f, z + .168f),
                 local(x, h + w - .023f, z + .168f),
                 Fade(color, (.34f + boostPower * .4f) * (1 - u)));
        }
        for (int j = 0; j < 155; j++) {
            int k = j + 211 * side;
            float f = time * (3 + 2.7f * seed(k + 150)) + seed(k);
            int n = 13 * k + 347 * (int)f;
            float t = f - floorf(f);
            float x = side * (1.04f + t * (.44f + 1.4f * seed(n)));
            float z = 1.59f + 3.76f * t;
            float h = .08f + (1.48f + 1.59f * boostPower) * t * (1 - t) * seed(n + 1);
            float w = .006f + .024f * seed(n + 42);
            Vector3 p = local(x, h, z), q = local(x + w, h + w, z),
                    r = local(x + .062f * side, h + .039f, z + .28f);
            Color color = Fade(j % 3 ? C(bfeaff) : nitro ? SEA : ROSE, (1 - t) * .62f);
            DrawTriangle3D(p, q, r, color);
            DrawTriangle3D(p, r, q, color);
        }
    }
}
static void downpour(float time, float dist) {
    float rain = .15f + .85f * Clamp((180 - dist) / 190, 0, 1);
    for (int i = 0; i < 487 * rain; i++) {
        float f = time * (.88f + seed(i + 43) * 1.42f + 1.1f * boostPower) + seed(i * 91);
        int key = i * 43 + 157 * (int)f;
        float q = f - floorf(f);
        float x = 400 + (seed(key) - .5f) * 1140 * (.64f + .91f * q);
        float y = -23 + 495 * q;
        float stretch = seed(key + 36);
        float tilt = (x - 400) * (.023f + .085f * boostPower) - 7 * steer;
        Vector2 a = V(x, y), b = V(x + tilt, y + 4 + stretch * 14);
        line(a, b, .42f + stretch * .49f,
             Fade(x < 400 ? C(8af7ff) : C(ffb4eb), .08f + stretch * .29f));
    }
    if (boostPower > .03f) {
        for (int i = 0; i < 95; i++) {
            float f = time * (1.87f + seed(i + 19)) + seed(i);
            float a = 6.28f * seed(i * 13 + 711 * (int)f);
            float t = f - floorf(f);
            float d = .62f + t * .66f;
            Vector2 anchor = V(400, 192);
            Vector2 dir = V(cosf(a) * 426, sinf(a) * 256);
            Vector2 a1 = Vector2Add(anchor, Vector2Scale(dir, d));
            Vector2 b = Vector2Add(a1, Vector2Scale(dir, .06f + .15f * seed(i + 79)));
            line(a1, b, .8f + 1.2f * seed(i + 133),
                 Fade(i % 4 ? SEA : WHITE, .51f * t * boostPower));
        }
    }
    if (flash) {
        float t = 1 - flash / 18.f;
        DrawRing(V(400, 232), 62 + 468 * t, 73 + 468 * t, 0, 360, 72, Fade(SUN, (1 - t) * .7f));
        DrawRectangle(0, 0, 800, 450, Fade(SUN, .18f * (1 - t) * (1 - t)));
    }
}
static void palm(float x, float z, int k, float t) {
    if (x > 200 && z > 92 && z < 120)
        return;
    float h = 6 + 5 * seed(k);
    Vector3 crown = P(x + 1.95f * (seed(k + 1) - .5f), h, z + .83f);
    Vector3 trunk = P(x - .29f, h * .44f, z - .37f);
    for (int j = 0; j < 23; j++) {
        float f = j / 23.f;
        Vector3 base = Vector3Lerp(P(x, 0, z), trunk, f);
        DrawCylinderEx(base, Vector3Add(base, P(0, .14f, 0)), .292f - .08f * f, .26f - .08f * f, 6,
                       C(633c43));
    }
    DrawCylinderEx(P(x, 0, z), trunk, .27f, .18f, 7, C(6b3951));
    DrawCylinderEx(trunk, crown, .18f, .125f, 7, C(6f4052));
    for (int j = 0; j < 15; j++) {
        float a = j * 2.4f + k, r = 2.23f + 2 * seed(k + j * 7);
        int cuts = Vector2Distance(driver, V(x, z)) < 56 ? 8 : 4;
        Vector3 last = crown, edge = crown;
        for (int n = 1; n <= cuts; n++) {
            float f = n / (float)cuts;
            float height = f * (3.31f - f * (3.55f + r * .37f)) + .26f * f * sinf(t * 2 + j);
            Vector3 middle = Vector3Add(crown, P(r * f * cosf(a), height, r * f * sinf(a)));
            float w = .38f * sinf(f * PI);
            Vector3 off = P(-w * sinf(a), -.16f * w, w * cosf(a));
            Vector3 next = Vector3Add(middle, off);
            quad(last, middle, next, edge, j % 2 ? C(09473a) : C(165a49));
            Vector3 right = Vector3Subtract(middle, off);
            Vector3 back = Vector3Subtract(last, Vector3Subtract(edge, last));
            quad(last, middle, right, back, C(073040));
            if (cuts > 4 && n < cuts) {
                Vector3 tip = Vector3Add(next, P(.17f * cosf(a) - .22f * sinf(a), -.27f,
                                                 .17f * sinf(a) + .22f * cosf(a)));
                quad(edge, next, tip, middle, C(0d493d));
            }
            last = middle;
            edge = next;
        }
    }
}
static void block(int ix, int iz, float t) {
    float x = (ix + .5f) * 64, z = (iz + .5f) * 64;
    float distance = Vector2Distance(driver, V(x, z));
    int k = (ix + 3) * 677 + (iz + 3) * 131;
    if (distance > 220)
        return;
    if (plaza(ix, iz)) {
        // Two flower beds frame the diagonal drive through a public plaza.
        for (int s = -1; s <= 1; s += 2) {
            Vector3 pos = P(x + s * 16, .1f, z + s * (ix % 2 ? 16 : -16));
            DrawCylinderEx(pos, Vector3Add(pos, P(0, .44f, 0)), 4.8f, 4.3f, 10, C(12676e));
            palm(pos.x, pos.z, k + s, t);
        }
        return;
    }
    DrawCube(P(x, .04f, z), 46, .18f, 46, C(564669));
    Color trim = seed(k + 2) < .3f ? C(ff2d73) : seed(k + 44) < .49f ? C(24fbff) : C(ffa750);
    if (!landmark(ix, iz, t)) {
        // Each block has its own podium, roofline, apartments and shops.
        int count = 2 + (int)(seed(k + 37) * 3);
        DrawCube(P(x, 2.5f, z), 40, 5, 40, (Color){60 + 130 * seed(k), 0, 94, 255});
        for (int i = 0; i < count; i++) {
            int key = k + i * 56;
            float w = 11 + 8 * seed(key + 46), l = 13 + 6 * seed(key + 12);
            float h = 7 + seed(key + 5) * (ix == 2 ? 15 : ix == -3 ? 29 : 54);
            float bx = x + ((i % 2) ? 10 : -10), bz = z + (i == 0 || i == 3 ? 10 : -10);
            Color facade = (Color){37 + 199 * seed(key + 9), 0, 94, 255};
            DrawCube(P(bx, h * .5f + 4, bz), w, h, l, facade);
            DrawCube(P(bx, h + 3.8f, bz), w + .26f, .21f, l + .26f, lit(trim));
            if (seed(key + 89) > .52f) {
                DrawCube(P(bx, h + 5, bz), w * .6f, 2, l * .7f, facade);
                lamp(P(bx, h + 5, bz), P(bx, h + 12, bz), .09f, C(aeaac7));
                DrawSphereEx(P(bx, h + 12, bz), .23f, 4, 6, lit(ROSE));
            } else if (distance < 155) {
                float off = bx + (bx > x ? .51f : -.51f) * w;
                lamp(P(off, 4, bz), P(off, h + 4, bz), .15f, trim);
            }
        }
        DrawCube(P(x, 4.3f, z), 40.28f, .22f, 40.28f, lit(trim));
    }
    if (distance < 99)
        street(ix, iz, t);
    if (distance < 126) {
        for (int s = -1; s <= 1; s += 2) {
            float px = x + s * 21, pz = z - s * 19;
            lamp(P(px, 0, pz), P(px, 7, pz), .105f, C(514969));
            lamp(P(px, 6.97f, pz), P(px + 3 * s, 7.4f, pz), .094f, WHITE);
            if (seed(k + s * 8) > .32f || ix == 2)
                palm(px, z + 11 * seed(k + s * 32), k + s * 7, t);
        }
    }
}
static void boardwalk(float t) {
    // Low seawall and varied planting around four sides of the island.
    for (int i = 0; i < 4; i++) {
        int side = i % 2 ? 1 : -1;
        float x = i < 2 ? side * 203.7f : 0, z = i >= 2 ? side * 203.7f : 0;
        Vector3 span = i < 2 ? P(0, 0, 204) : P(204, 0, 0);
        DrawCube(P(x, .17f, z), i < 2 ? .7f : 408, .58f, i < 2 ? 408 : .7f, C(462b61));
        lamp(Vector3Subtract(P(x, .53f, z), span), Vector3Add(P(x, .53f, z), span), .071f,
             i % 2 ? SEA : ROSE);
        for (int j = -8; j <= 8; j++) {
            int k = i * 401 + j * 87;
            float u = j * 23 + 12 * seed(k);
            float px = x ? x * .995f : u, pz = z ? z * .995f : u;
            if (Vector2Distance(driver, V(px, pz)) < 145 && seed(k + 47) > .17f)
                palm(px, pz, k, t);
        }
    }
}
static void pickupBeam(float t) {
    Color c = hotCar() ? C(75fbb3) : job == 4 ? SEA : SUN;
    float x = target.x, z = target.y;
    for (int i = 0; i < 30; i++) {
        float a = t + i * PI / 15, b = a + .17f;
        Vector3 p = P(x + 8 * cosf(a), .18f, z + 8 * sinf(a));
        lamp(p, P(x + 8 * cosf(b), .18f, z + 8 * sinf(b)), .12f, c);
        if (i % 5 == 0)
            lamp(p, Vector3Add(p, P(0, 1.1f + .41f * sinf(t * 5 + i), 0)), .09f, c);
    }
    float y = 4.2f + .48f * sinf(4 * t);
    for (int i = 0; i < 4; i++) {
        float a = t * 1.33f + i * PI * .5f;
        Vector3 v = P(x + 1.3f * cosf(a), y, z + 1.3f * sinf(a));
        lamp(P(x, y - 1.61f, z), v, .14f, c);
        lamp(P(x, y + 1.61f, z), v, .14f, c);
    }
}
#include "neon/cockpit.h"
#include "neon/motorbike.h"
#include "neon/wreck.h"
#include "neon/intercept_art.h"
static int mapY;
static Vector2 marker(Vector2 p) { return V(86 + p.x * .305f, mapY + p.y * .305f); }
static void patrolRadar(void) {
    if (!wanted)
        return;
    if (unseen) {
        Vector2 report = marker(lastSeen);
        DrawCircleLinesV(report, 5 + (tick % 60) * .09f, SUN);
        line(V(report.x - 2, report.y - 2), V(report.x + 2, report.y + 2), 1.4f, SUN);
        line(V(report.x - 2, report.y + 2), V(report.x + 2, report.y - 2), 1.4f, SUN);
    }
    // Clip each sector to the actual street layout, including plaza shortcuts.
    for (int i = 0; i < wanted; i++) {
        Vector2 origin = marker(patrol[i]), previous = origin;
        for (int j = 0; j <= 32; j++) {
            Vector2 dir = facing(j * PI / 16), end = patrol[i];
            for (int r = 2; r <= WATCH_RANGE; r += 2) {
                Vector2 sample = Vector2Add(patrol[i], Vector2Scale(dir, r));
                if (blocked(sample))
                    break;
                end = sample;
            }
            Vector2 edge = marker(end);
            if (j)
                DrawTriangle(origin, edge, previous, Fade(ROSE, .57f));
            previous = edge;
        }
    }
}
static void mapPanel(void) {
    mapY = cockpitMode() ? (ridingBike() ? 211 : 292) : 358;
    pill(14, mapY - 73, 144, 146, Fade(INK, .91f));
    DrawRectangle(22, mapY - 64, 128, 128, C(156077));
    for (int i = -3; i <= 3; i++) {
        int f = i * 19.52f;
        DrawRectangle(24, mapY - 3 + f, 124, 7, C(777ba3));
        DrawRectangle(83 + f, mapY - 62, 7, 124, C(777ba3));
        for (int j = -3; j < 3 && i < 3; j++)
            DrawRectangle(90 + i * 19.52f, mapY + 4 + j * 19.52f, 13, 13,
                          plaza(i, j) ? C(35b8b0) : C(252645));
    }
    if (!onWire())
        for (int i = 0; i < 6; i++)
            if (!(scenic & (1 << i)))
                DrawCircleV(marker(tokens[i]), 2.12f, WHITE);
    if (!onWire() && !job && !cash && districtStart != 3)
        for (int i = 0; i < 3; i++)
            DrawCircleV(marker(vaults[i]), 3.5f, ROSE);
    if (roaming && !job && raid < 0 && !cash)
        DrawCircleV(marker(mica), 4, C(ff72db));
    if (districtStart == 4 || roaming)
        for (int i = 0; i < 2; i++)
            if (i != mounted)
                DrawCircleV(marker(bikes[i].pos), 3.35f, C(80bbff));
    if (spareHome())
        DrawCircleV(marker(homeCar), 4, SEA);
    if (walking && (!onWire() || wire.phase == TIPOFF)) {
        Vector2 p = marker(parked);
        DrawCircleV(p, 6, INK);
        DrawCircleV(p, 4, SEA);
    }
    for (int i = 0; i < 28; i++)
        if (getaway[i].present)
            DrawCircleV(marker(getaway[i].pos), 3.5f, C(ff943e));
    if (wanted >= 2 && raid >= 0)
        DrawCircleLinesV(marker(spot), 4, illuminated ? SUN : WHITE);
    Vector2 dot = marker(driver);
    Vector2 aim = marker(onWire() ? (wire.separated ? wire.jun : target)
                         : districtStart != 3 && !cash && !job && (walking || raid >= 0)
                             ? vaults[raid >= 0 ? raid : closestVault()]
                             : target);
    if (routing())
        aim = marker(stopAt(pin));
    Vector2 turn = marker(crossing(driver));
    Vector2 corner = fabsf(sinf(heading)) > .7f ? V(aim.x, turn.y) : V(turn.x, aim.y);
    if (routing())
        drawDirections(stopAt(pin), marker, 2);
    else if (onWire())
        line(dot, aim, 2, SUN);
    else {
        line(dot, turn, 2, SUN);
        line(turn, corner, 2, SUN);
        line(corner, aim, 2, SUN);
    }
    patrolRadar();
    DrawCircleV(aim, 5, INK);
    DrawCircleV(aim, 3.7f, SUN);
    for (int i = 0; i < squad(); i++)
        DrawCircleV(marker(patrol[i]), 3.6f, tick % 19 > 8 ? ROSE : C(238bff));
    Vector2 dir = facing(heading), wing = V(-dir.y, dir.x);
    Vector2 base = Vector2Subtract(dot, Vector2Scale(dir, 4));
    DrawCircleV(dot, 5.7f, INK);
    line(base, Vector2Add(dot, Vector2Scale(dir, 6)), 3, WHITE);
    line(Vector2Add(dot, Vector2Scale(dir, 6)), Vector2Add(base, Vector2Scale(wing, 4)), 2, WHITE);
    line(Vector2Add(dot, Vector2Scale(dir, 6)), Vector2Subtract(base, Vector2Scale(wing, 4)), 2,
         WHITE);
}
#include "neon/raid_art.h"
#include "neon/wire_art.h"
#include "neon/city_art.h"
static RenderTexture2D wetMirror;
#include "neon/gallery_art.h"
static void drawCity(bool mirror) {
    if (insideGallery) {
        galleryScene(mirror);
        return;
    }
    static Shader sh;
    if (!sh.id)
        sh = LoadShader("metropolis.vs", "metropolis.fs");
    float t = mode == TITLE ? age / 60.f : elapsed;
    Vector2 forward = facing(chase);
    Vector2 camPos = Vector2Subtract(driver, Vector2Scale(forward, ridingBike() ? 4.45f : 7.58f));
    Vector2 gaze = Vector2Add(driver, Vector2Scale(forward, ridingBike() ? 4 : 8));
    // Keep the chase camera out of facades when backing into a tight turn.
    for (int i = 1; i <= 8; i++) {
        Vector2 test = Vector2Lerp(driver, camPos, i / 8.f);
        if (blocked(test) && fabsf(test.x) < 195 && fabsf(test.y) < 195) {
            camPos = Vector2Lerp(driver, camPos, (i - 1) / 8.f);
            break;
        }
    }
    float drift = fabsf(arc(heading - course));
    Camera3D cam = {P(camPos.x, (ridingBike() ? 1.82f : 2.78f) + drift, camPos.y),
                    P(gaze.x, ridingBike() ? 1.04f : .62f, gaze.y), P(steer * .054f, 1, 0),
                    58 + boostPower * 8, CAMERA_PERSPECTIVE};
    // Lift the boom while retaining the car's screen position. A wall
    // behind the player also requires a steeper view over the roof.
    float reach = Vector2Distance(driver, camPos);
    float fullReach = ridingBike() ? 4.45f : 7.58f;
    float tight = Clamp(1 - reach / fullReach, 0, 1);
    if (mode != TITLE && !walking) {
        cam.position.y += cameraLift + tight * 3.1f;
        cam.target = Vector3Lerp(cam.target, P(driver.x, .65f, driver.y), tight);
        cam.target.y -= cameraLift * (1-tight);
    }
    if (mode == TITLE) {
        cam.position = P(driver.x - 2.77f + .38f * sinf(t * .43f), 2.04f, driver.y + 5.79f);
        cam.target = P(driver.x - .57f, -.24f, driver.y - 3.86f);
    }
    if (mode == TITLE && (districtStart == 3 || chooseBike)) {
        cam.position = P(driver.x - 2.21f, 1.14f, driver.y + 2.13f);
        cam.target = P(driver.x - .77f, .86f, driver.y - 1.24f);
    }
    if (mode == TITLE && districtStart == 4) {
        cam.position = P(180.41f + .22f * cosf(t * .64f), 1.19f, 51.37f + .21f * sinf(.47f * t));
        cam.target = P(179.78f, 1.51f, 48.56f);
        cam.fovy = 58;
    }
    Vector2 lights = walking ? parked : driver;
    float yaw = walking ? parkedYaw : heading;
    Vector4 params = {lights.x, t, lights.y, boostPower};
    Vector4 state = {sinf(yaw), cosf(yaw), heat, skid};
    Vector4 police = {-450, -450, -450, -450};
    float best = 500;
    for (int i = 0; i < squad(); i++) {
        float d = Vector2Distance(patrol[i], driver);
        if (d < best) {
            best = d;
            police.x = patrol[i].x;
            police.y = patrol[i].y;
        }
    }
    police.z = target.x;
    police.w = target.y;
    if (!mirror)
        EndMode2D();
    if (walking)
        streetCamera(&cam);
    else if (cockpitMode())
        ridingBike() ? bikeCamera(&cam) : cabinCamera(&cam);
#ifdef CAPTURE_ART
    // Set the portrait camera at the edge of Mica's booth with the pier behind it.
    if (onWire()) {
        cam.position = P(180.27f, 1.1f, 50.62f);
        cam.target = P(181.12f, 1.49f, 49.f);
        cam.fovy = 57;
    }
#endif
    bool preview = cityOpen && tab;
    if (preview) {
        float zoom = choice == 1 ? 5.5f : 8.65f;
        cam = (Camera3D){P(zoom * .375f, zoom * .37f, zoom), P(zoom * .375f, .65f, 0),
                         P(0,1,0), 47, CAMERA_PERSPECTIVE};
        params = (Vector4){0, age / 60.f, 0, 0};
        state = (Vector4){sinf(.97f + age * .011f), cosf(.97f + age * .011f), 0, 0};
    }
    if (press.open) {
        cam.position = P(flightX, press.height, press.coast);
        cam.target = Vector3Add(cam.position, P(sinf(press.yaw), tanf(press.pitch), -cosf(press.yaw)));
        cam.fovy = lens();
    }
    if (collision.life && !walking && !preview) {
        float kick = collision.strength * Clamp((collision.life - 26) / 19.f, 0, 1);
        cam.position.x += kick * .24f * sinf(collision.life * 1.7f);
        cam.position.y += kick * .28f * cosf(collision.life * .92f);
    }
    if (mirror) {
        cam.position.y = -cam.position.y;
        cam.target.y = -cam.target.y;
        cam.up.x = -cam.up.x;
        cam.up.z = -cam.up.z;
    }
    BeginMode3D(cam);
    BeginShaderMode(sh);
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "run"), &params, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "state"), &state, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "police"), &police, SHADER_UNIFORM_VEC4);
    Vector4 watch = {spot.x, spot.y, wanted >= 2 && raid >= 0 && sight(aircraft, spot),
                     illuminated};
    SetShaderValue(sh, GetShaderLocation(sh, "watch"), &watch, SHADER_UNIFORM_VEC4);
    // Bind the road sampler immediately before the ground batch. Subsequent
    // raylib flushes can release the slot while drawing the skyline.
    if (!mirror) {
        SetShaderValueTexture(sh, GetShaderLocation(sh, "streetMirror"), wetMirror.texture);
        quad(P(-204, 0, -204), P(204, 0, -204), P(204, 0, 204), P(-204, 0, 204), C(ff00ff));
    }
    if (preview) {
        showroom(mirror);
        EndShaderMode();
        EndMode3D();
        if (!mirror)
            beginLayout();
        return;
    }
    Vector3 ray = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    Vector3 side = Vector3Scale(Vector3Normalize(Vector3CrossProduct(ray, cam.up)), 590);
    Vector3 top = Vector3Scale(Vector3Normalize(Vector3CrossProduct(side, ray)), 365);
    Vector3 center = Vector3Add(cam.position, Vector3Scale(ray, 450));
    Vector3 a = Vector3Add(center, side), b = Vector3Subtract(center, side);
    quad(Vector3Add(a, top), Vector3Add(b, top), Vector3Subtract(b, top), Vector3Subtract(a, top),
         C(0000ff));
    if (!mirror)
        quad(P(-490, -.55f, -490), P(490, -.55f, -490), P(490, -.55f, 490), P(-490, -.55f, 490),
             C(00ff00));
    seaside(t);
    for (int i = -3; i < 3; i++)
        for (int j = -3; j < 3; j++)
            block(i, j, t);
    boardwalk(t);
    if (Vector2Distance(driver, galleryDoor) < 64)
        galleryEntrance();
    drawCrowds(cam, mirror);
    if (mode != TITLE && districtStart == 3)
        drawIntercept(t);
    if (districtStart == 4)
        wireScene(cam, t, mirror);
    if (hotCar() || saleTicks)
        drawBuyer(t, mirror);
    if (mode != TITLE && !onWire()) {
        if (!job)
            drawVaults(t, cam, mirror);
        if (!routing() && (job || cash || (raid < 0 && districtStart != 3)))
            pickupBeam(t);
        for (int i = 0; i < 6; i++) {
            Vector2 v = tokens[i];
            if (scenic & (1 << i) || Vector2Distance(v, driver) > 89)
                continue;
            // Crossed chrome diamonds over the plaza shortcut.
            for (int a = 0; a < 4; a++) {
                float phase = 2 * t + a * PI * .5f;
                Vector3 gem = P(v.x + 1.57f * cosf(phase), 2.1f + .34f * sinf(t * 3),
                                v.y + 1.57f * sinf(phase));
                lamp(gem, P(v.x, .6f, v.y), .097f, SEA);
                lamp(gem, P(v.x, 3.8f, v.y), .097f, WHITE);
            }
        }
    }
    for (int i = 0; i < 28; i++) {
        Getaway car = getaway[i];
        if (car.present && Vector2Distance(driver, car.pos) < 112) {
            coupe(car.pos.x, car.pos.y, carPalette[i % 5], false, i % 3, car.yaw);
            drawWreck(car.pos, car.yaw, wear[i + 1], false);
            if ((tick + i * 5) % 72 < 20)
                for (int side = -1; side <= 1; side += 2)
                    for (int end = -1; end <= 1; end += 2)
                        lamp(local(.76f * side, .76f, end * 2.27f),
                             local(.94f * side, .76f, end * 2.27f), .085f, C(ff8825));
        }
    }
    for (int i = 0; i < 28; i++) {
        Vector2 v = traffic(i);
        if ((walking && Vector2Distance(v, parked) < 4.65f) || nearGetaway(v, 4.65f))
            continue;
        if (Vector2Distance(driver, v) > 112)
            continue;
        float yaw = laneYaw(i);

        coupe(v.x, v.y, carPalette[i % 5], false, i % 3, yaw);
        drawWreck(v, yaw, wear[i + 1], false);
        if (drivers[i].yieldTicks)
            for (int s = -1; s <= 1; s += 2)
                lamp(local(.22f*s, .72f, 2.26f), local(.89f*s,.72f,2.26f),.078f,C(ff4735));
    }
    for (int i = 0; i < squad(); i++) {
        Vector2 p = patrol[i];
        if (Vector2Distance(driver, p) > 143)
            continue;
        coupe(p.x, p.y, C(23315b), false, 0, policeYaw[i]);
        drawWreck(p, policeYaw[i], policeDamage[i], false);
        lamp(local(-.58f, 1.39f, .1f), local(.58f, 1.39f, .1f), .099f, WHITE);
        for (int j = -1; j <= 1; j += 2)
            lamp(local(.08f * j, 1.54f, .1f), local(.54f * j, 1.54f, .1f), .11f,
                 (tick % 16 < 8) == (j == 1) ? C(178fff) : C(ff123f));
    }
    if ((districtStart == 4 || roaming) && mode != TITLE)
        for (int i = 0; i < 2; i++) {
            if (i == mounted || Vector2Distance(driver, bikes[i].pos) > 100)
                continue;
            motorbike(bikes[i].pos.x, bikes[i].pos.y, bikes[i].yaw, false);
            drawWreck(bikes[i].pos, bikes[i].yaw, wear[31 + i], true);
        }
    if (spareHome() && Vector2Distance(homeCar, driver) < 112) {
        if (homeRide == BIKE)
            motorbike(homeCar.x, homeCar.y, homeYaw, false);
        else
            coupe(homeCar.x, homeCar.y, homeRide ? carPalette[(homeRide - 1) % 5] : C(483687),
                  false, homeRide ? 2 : 0, homeYaw);
        drawWreck(homeCar, homeYaw, wear[homeRide], homeRide == BIKE);
    }
    if (mode == TITLE && (districtStart == 3 || chooseBike))
        motorbike(driver.x, driver.y, -.72f, false);
    else if (ride == BIKE) {
        if (walking)
            motorbike(parked.x, parked.y, parkedYaw, false);
        else if (!cockpitMode())
            motorbike(driver.x, driver.y, heading, true);
    } else if (walking)
        coupe(parked.x, parked.y, ride ? carPalette[(ride - 1) % 5] : C(483687), true,
              ride ? (ride - 1) % 3 : 0, parkedYaw);
    else if (!cockpitMode()) {
        coupe(driver.x, driver.y,
              hit && tick % 10 < 3 ? ROSE
              : ride               ? carPalette[(ride - 1) % 5]
                                   : C(483687),
              true, ride ? (ride - 1) % 3 : 0, heading);
        if (motor > 5 || mode == TITLE)
            plumes(t);
    }
    if (mode != TITLE && (walking || !cockpitMode()))
        drawWreck(walking ? parked : driver, walking ? parkedYaw : heading, wear[vehicleId()],
                  ride == BIKE);
    if (collision.life)
        drawImpact(collision.pos, collision.yaw, collision.life, collision.strength);
    if (mode != TITLE)
        drawAircraft();
    if (!mirror && ridingBike() && cockpitMode()) bikeCockpit(cam);
    EndShaderMode();
    EndMode3D();
    if (mirror)
        return;
    beginLayout();
    downpour(t, driver.x);
    if (cockpitMode())
        ridingBike() ? bikeHands() : insideCar();
    if (cockpitMode())
        windshieldDamage(wear[vehicleId()], ridingBike());
    driveSound(fabsf(motor) / 42, Clamp(drift * 3.8f, 0, 1), heat);
    if (ridingBike())
        revTarget *= 1.72f;
    if (walking)
        driveLevel = 0;
    if (hideHud() || mode == END || cityOpen)
        return;
    if (press.open) {
        viewfinder();
        return;
    }
    mapPanel();
    if (!walking && wear[vehicleId()]) {
        int damage = wear[vehicleId()];
        Color ink = damage >= 70 ? ROSE : SUN;
        pill(588, 397, 192, 36, Fade(INK, .93f));
        text(damage == 100 ? "WRECKED   L1 / E   EXIT" : TextFormat("BODY    %d%%", 100 - damage),
             684, 403, 14, ink);
        if (damage < 100)
            pill(602, 423, 164 * (100 - damage) / 100.f, 4, ink);
    }
    if (nearGallery()) {
        pill(235, 383, 330, 44, Fade(INK, .95f));
        cartHint(400, 405, 23, WC_KEY, "R/F", "Enter Orchid Gallery");
        return;
    }
    if (routing() && !walking) {
        pill(273, 16, 256, 35, Fade(INK, .92f));
        text(TextFormat("%s    %d M", stops[pin], (int)Vector2Distance(driver, stopAt(pin))),
             401, 25, 15, SUN);
    }
    if (saleTicks) {
        pill(278, 81, 244, 35, Fade(INK, .92f));
        text(TextFormat("SOLD   +$%d", lastSale), 400, 89, 16, SEA);
    }
    if (onWire()) {
        wireHud(cam);
        return;
    }
    if (rotors || falling) {
        interceptHud(cam);
        return;
    }
    if (!job && (walking || raid >= 0 || wanted)) {
        streetHud(cam);
        return;
    }
    pill(15, 15, 226, 47, Fade(INK, .9f));
    text(job ? TextFormat("JOB %d / 3    %s", job > 3 ? 3 : job, contracts[job])
             : hotCar() ? (atHandoff() ? (fabsf(motor) > 3 ? "BRAKE TO SELL" : "R / F   SELL CAR")
                                       : "DOCKSIDE BUYER")
             : routing() ? "GUIDANCE ON"
             : atHandoff() ? "R / F   Take job"
             : "FREE DRIVE",
         128, 21, 15, SEA);
    text(job ? TextFormat("%04d M     %02d S", (int)Vector2Distance(driver, target),
                          (int)ceilf(deadline))
             : hotCar() ? TextFormat("$%d   /   %d DENT%s", offerPrice(), dents, dents == 1 ? "" : "S")
             : routing() ? "START   /   MAP"
             : roaming ? "PINK DOT   /   MICA" : "GOLD RING STARTS JOB",
         128, 41, 13, SUN);
    pill(596, 15, 189, 47, Fade(INK, .9f));
    const char *district = driver.x > 158    ? "SUNSET STRIP"
                           : driver.x < -145 ? "WEST KEYS"
                           : driver.y > 97   ? "PORT CORAL"
                           : driver.y < -104 ? "HIGHLINE"
                                             : "GLASS MILE";
    text(district, 690, 21, 16, WHITE);
    for (int i = 0; i < 4; i++)
        pill(614 + 40 * i, 45, 32, 7, i < job ? ROSE : C(353556));
    if (walking || doorHint) {
        pill(236, 394, 328, 36, Fade(INK, .94f));
        int distance = Vector2Distance(driver, parked);
        text(!walking           ? "SLOW DOWN TO EXIT"
             : distance <= 5.6f ? "L1 / E     ENTER CAR"
                                : TextFormat("ON FOOT     /     CAR  %d M", distance),
             400, 403, 15, SEA);
    } else if (!cockpitMode()) {
        pill(300, 396, 200, 39, INK);
        text(TextFormat("%03d  KM/H   %06d", (int)(fabsf(motor) * 3.6f), score), 400, 402, 15,
             MILK);
        pill(307, 423, 186 * (nitro ? nitro / 60.f : skid), 6, nitro ? SEA : SUN);
    }
    if (danger > .02f) {
        pill(278, 108, 244, 34, INK);
        text("BREAK CONTACT", 400, 111, 17, ROSE);
        pill(287, 132, 226 * danger, 5, ROSE);
    } else if (ticket) {
        pill(284, 108, 232, 34, INK);
        text(job ? "CACHE +300 / +3S" : "PLAZA CACHE +300", 400, 115, 16, SEA);
    } else if (popup || nitro) {
        pill(284, 108, 232, 34, INK);
        text(popup ? (job == 1   ? "PACKAGE ON BOARD"
                      : job == 4 ? "ESCAPE TO BASE"
                                 : "DELIVERY +1000")
                   : "DRIFT BOOST",
             400, 115, 16, popup ? SUN : SEA);
    }
    Vector2 to = Vector2Subtract(routing() ? stopAt(pin) : target, driver);
    float relative = arc(atan2f(to.x, -to.y) - chase);
    float x = 400 + Clamp(relative, -1, 1) * 341;
    float y = fabsf(relative) > 1 ? 204 : 161;
    pill(x - 34, y - 12, 68, 24, INK);
    text(TextFormat("%d M", (int)Vector2Length(to)), x, y - 9, 15, SUN);
    Vector2 tip = V(x, y + 25);
    Vector2 arrow = facing(relative);
    line(tip, Vector2Add(tip, Vector2Scale(arrow, 11)), 3, SUN);
    for (int s = -1; s <= 1; s += 2)
        line(Vector2Add(tip, Vector2Scale(arrow, 11)),
             Vector2Add(tip, Vector2Scale(facing(relative + s * .78f), 7)), 3, SUN);
}

static void renderMirror(void) {
    if (!wetMirror.id) {
        wetMirror = LoadRenderTexture(640, 360);
        SetTextureFilter(wetMirror.texture, TEXTURE_FILTER_BILINEAR);
    }
    BeginTextureMode(wetMirror);
    ClearBackground(INK);
    drawCity(true);
    EndTextureMode();
}
static void render(void) { drawCity(false); }
