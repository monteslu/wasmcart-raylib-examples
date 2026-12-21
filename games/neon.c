#include <stdbool.h>
static bool walking;
#define SHOWCASE 2
#define STYLE 2
#define NAME "NEON PURSUIT"
#define MOVE (walking ? "Walk" : "Steer")
#define PRIMARY (walking ? "Sprint" : "Gas")
#define SECONDARY (walking ? "Jump" : "Drift")
#define PROMPT "Drive"
#define TIP                                                                                        \
    (walking ? "Look with the right stick. Return to the car to drive."                            \
             : "Down brakes and reverses. Release a charged drift to boost.")
#define RULE "Roam the island or take the gold job and outrun the police."
#include "arcade.h"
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
static bool blocked(Vector2 p) {
    if (fabsf(p.x) > 201.4f || fabsf(p.y) > 201.4f)
        return true;
    int ix = floorf(p.x / 64), iz = floorf(p.y / 64);
    if (plaza(ix, iz))
        return false;
    float x = fabsf(p.x - 64 * ix - 32), z = fabsf(p.y - 64 * iz - 32);
    return x < 21.2f && z < 21.2f;
}
static Vector2 crossing(Vector2 p) { return V(roundf(p.x / 64) * 64, roundf(p.y / 64) * 64); }
static Vector2 traffic(int i) {
    int lane = i % 7;
    float side = i % 2 ? -1 : 1;
    float road = lane * 64 - 192 + side * 3.4f;
    float f = fmodf(seed(i + 94) * 396 + elapsed * (8 + 7 * seed(i + 25)), 396) - 198;
    return i < 14 ? V(road, -side * f) : V(side * f, road);
}
#include "neon/walk.h"
static void reset(void) {
    walking = false;
    doorHint = 0;
    driver = V(192, 128);
    target = route[0];
    steer = heading = course = chase = motor = skid = elapsed = boostPower = 0;
    hit = job = flash = popup = nitro = score = ticket = scenic = 0;
    heat = danger = deadline = 0;
}
// Patrols stay on the street grid at range, cutting across the final
// intersection only when they have a clear line to the getaway car.
static Vector2 pursuitPoint(Vector2 cop, int i) {
    Vector2 c = crossing(cop), end = crossing(driver);
    if ((fabsf(driver.x - cop.x) < 11 || fabsf(driver.y - cop.y) < 11 ||
         Vector2Distance(cop, driver) < 23) &&
        !blocked(Vector2Lerp(cop, driver, .5f)))
        return driver;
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
    for (int i = 0; i < job; i++) {
        Vector2 p = patrol[i], aim = pursuitPoint(p, i);
        float d = Vector2Distance(p, driver);
        float speed = (difficulty == EASY     ? 13
                       : difficulty == EXPERT ? 21
                                              : 17) +
                      job * 1.58f + 1.2f * i;
        speed = fminf(speed, 27);
        if (d < 5)
            speed = 0;
        Vector2 next = Vector2MoveTowards(p, aim, speed / 60);
        if (!blocked(next))
            patrol[i] = next;
        else
            patrol[i] = Vector2MoveTowards(p, crossing(p), .32f);
        policeYaw[i] = atan2f(aim.x - p.x, p.y - aim.y);
        nearest = fminf(nearest, d);
    }
    heat = Clamp(1 - nearest / 64, 0, 1);
    danger = Clamp(
        danger + (nearest < 8 ? 1.f : -1.3f) / ((difficulty == EASY ? 4.5f : 3.25f) * 60), 0, 1);
    if (nearest < 3.3f && !hit && !nitro && motor > 8) {
        danger += .18f;
        hit = 55;
        motor *= .6f;
        ping(0);
    }
    if (danger >= 1)
        finish("BUSTED", false);
}
static void step(void) {
    elapsed += 1.f / 60;
    if (hit)
        hit--;
    if (ticket)
        ticket--;
    if (popup)
        popup--;
    if (flash)
        flash--;
    if (nitro)
        nitro--;
    float vertical = axis(1);
    changeRide();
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
        float wanted = brake ? -11 : drifting ? (gas ? 15 : 0) : nitro ? 42 : gas ? 30 : 0;
        float change = brake && motor > 0       ? 42
                       : drifting && motor > 15 ? 28
                       : nitro                  ? 39
                       : gas                    ? 19
                                                : 11;
        motor += Clamp(wanted - motor, -change / 60, change / 60);
        float turn = Clamp(motor / 6, -1, 1);
        heading += steer * turn * (drifting ? .065f : .041f);
        if (fabsf(steer) < .2f) {
            float straight = roundf(heading / (PI * .5f)) * PI * .5f;
            if (fabsf(heading - straight) < .19f)
                heading = Lerp(heading, straight, .19f);
        }
        course += arc(heading - course) * (drifting ? .144f : .4f);
        chase += arc(heading - chase) * .178f;
        Vector2 delta = Vector2Scale(facing(course), motor / 60);
        bool wall = false;
        Vector2 next = V(driver.x + delta.x, driver.y);
        if (!blocked(next))
            driver = next;
        else
            wall = true;
        next = V(driver.x, driver.y + delta.y);
        if (!blocked(next))
            driver = next;
        else
            wall = true;
        if (wall && !hit && fabsf(motor) > 9) {
            hit = 22;
            nitro = 0;
            motor *= .47f;
            ping(0);
        }
        for (int i = 0; i < 28; i++)
            if (!hit && !nitro && Vector2Distance(driver, traffic(i)) < 2.8f) {
                hit = 51;
                motor *= .46f;
                ping(0);
            }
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
    if (Vector2Distance(driver, target) < 10) {
        ping(11);
        flash = 18;
        popup = 82;
        if (job)
            score += 1000;
        if (job == 4) {
            score += 500 + (int)(deadline * 50);
            finish("CLEAN GETAWAY", true);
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
// Loft each body from transverse sections, including a continuous greenhouse.
static void coupe(float x, float z, Color base, bool player, int model, float angle) {
    static const float profile[][5] = {
        {-2.32f, .78f, .36f, .62f, .59f},  {-1.84f, 1.04f, .63f, .64f, .72f},
        {-.93f, 1.06f, .73f, .75f, .82f},  {-.28f, .99f, .72f, .72f, 1.27f},
        {.52f, 1, .78f, .69f, 1.3f},       {1.44f, 1.11f, .74f, .62f, .92f},
        {1.86f, 1.096f, .72f, .63f, .96f}, {2.17f, .959f, .66f, .62f, .8f}};
    carX = x;
    carZ = z;
    roll = player ? steer * .17f : 0;
    carCos = cosf(angle);
    carSin = sinf(angle);
    Color lampColor = player && nitro ? SEA : C(ff173f);
    for (int s = -1; s <= 1; s += 2) {
        Vector3 last[5];
        for (int j = 0; j < 8; j++) {
            const float *p = profile[j];
            float d = p[0], w = p[1] * s, h = p[4] + (model && j >= 3 && j < 6 ? .19f : 0);
            Vector3 ring[] = {local(w * .89f, .16f, d), local(w, .46f, d), local(w * .96f, p[2], d),
                              local(p[3] * s, h, d), local(0, h + .037f, d)};
            for (int k = 0; k < 4; k++) {
                if (j) {
                    bool glass = (k == 2 && j >= 3 && j <= 5) || (k == 3 && (j == 3 || j == 5));
                    quad(last[k], last[k + 1], ring[k + 1], ring[k],
                         glass    ? C(071026)
                         : k == 0 ? INK
                                  : base);
                }
                if (j == 7 || !j) {
                    quad(ring[k], ring[k + 1], local(0, ring[k + 1].y, d), local(0, ring[k].y, d),
                         k == 0 ? INK : base);
                }
            }
            for (int k = 0; k < 5; k++)
                last[k] = ring[k];
        }
        for (int j = -1; j <= 1; j += 2) {
            float dz = j * 1.51f;
            DrawCylinderEx(local(.76f * s, .36f, dz), local(1.11f * s, .36f, dz), .373f, .373f, 14,
                           C(030513));
            DrawCylinderEx(local(1.10f * s, .36f, dz), local(1.13f * s, .36f, dz), .236f, .236f, 10,
                           C(69749e));
            DrawCylinderEx(local(1.12f * s, .36f, dz), local(1.14f * s, .36f, dz), .157f, .157f, 8,
                           C(16162e));
        }
        lamp(local(.1f * s, .675f, 2.193f), local(.912f * s, .693f, 2.193f), .058f, lampColor);
        lamp(local(.91f * s, .696f, 2.19f), local(.81f * s, .481f, 2.19f), .054f, lampColor);
        lamp(local(.81f * s, .487f, 2.19f), local(.493f * s, .487f, 2.19f), .034f, lampColor);
        lamp(local(.922f * s, .166f, .95f), local(.922f * s, .166f, -1), .027f, SEA);
        lamp(local(.37f * s, .49f, -2.31f), local(.74f * s, .5f, -2.31f), .055f, WHITE);
        if (player) {
            for (int j = -1; j <= 1; j += 2) {
                for (int k = 0; k < 9; k++) {
                    float a = k * 2 * PI / 9 + elapsed * motor;
                    Vector3 u = local(1.142f * s, .36f, j * 1.51f);
                    Vector3 v =
                        local(1.142f * s, .36f + .219f * cosf(a), j * 1.51f + .219f * sinf(a));
                    DrawCylinderEx(u, v, .018f, .009f, 5, C(94a0b7));
                }
            }
            for (int k = 0; k < 5; k++) {
                float u = .52f + k * .071f;
                lamp(local(u * s, .498f, 2.202f), local((u + .064f) * s, .622f, 2.206f), .012f,
                     C(ff5730));
            }
            lamp(local(.97f * s, .81f, -.88f), local(.74f * s, 1.32f, -.1f), .03f, C(242138));
            lamp(local(.74f * s, 1.32f, -.1f), local(.74f * s, 1.31f, .52f), .027f, C(877cab));
            // Rear louvers, gunmetal diffuser, mirror housings and slashed fender graphics.
            for (int j = 0; j < 5; j++) {
                float f = .16f * j;
                Vector3 a = local(s * .079f, 1.318f - .38f * f, .66f + .93f * f);
                Vector3 b = local(s * (.593f - .053f * f), 1.275f - .38f * f, .66f + .93f * f);
                lamp(a, b, .042f, C(0c1126));
            }
            DrawCylinderEx(local(.84f * s, .89f, -.48f), local(1.21f * s, .96f, -.55f), .036f,
                           .097f, 7, C(1a172f));
            lamp(local(.91f * s, .38f, 2.19f), local(.64f * s, .38f, 2.19f), .023f, C(536082));
            quad(local(.31f * s, .99f, 1.44f), local(.49f * s, .979f, 1.44f),
                 local(.47f * s, .806f, 2.2f), local(.27f * s, .826f, 2.2f), INK);
            quad(local(1.18f * s, 1.16f, 1.6f), local(1.18f * s, 1.37f, 1.94f),
                 local(1.18f * s, 1.35f, 2.14f), local(1.18f * s, 1.08f, 2.f), C(ff3958));
            DrawCylinderEx(local(.75f * s, .26f, 2.17f), local(.75f * s, .26f, 2.23f), .117f, .117f,
                           10, C(787896));
            DrawCylinderEx(local(.75f * s, .26f, 2.23f), local(.75f * s, .26f, 2.25f), .096f, .096f,
                           10, nitro ? WHITE : BLACK);
            if (nitro)
                DrawCylinderEx(local(.75f * s, .26f, 2.25f),
                               local(.75f * s, .26f, 2.92f + seed(tick) * .47f), .11f, .015f, 9,
                               lit(SEA));
            for (int j = 1; j < 4; j++)
                lamp(local(.16f * j * s, .13f, 2.18f), local(.16f * j * s, .31f, 2.22f), .017f,
                     C(674c89));
            DrawCylinderEx(local(.76f * s, .936f, 1.72f), local(.76f * s, 1.19f, 1.924f), .041f,
                           .058f, 6, BLACK);
        }
    }
    quad(local(-.22f, .38f, 2.19f), local(.22f, .38f, 2.19f), local(.22f, .55f, 2.19f),
         local(-.22f, .55f, 2.19f), INK);
    lamp(local(-.14f, .46f, 2.207f), local(.14f, .46f, 2.207f), .026f, WHITE);
    if (player) {
        lamp(local(-.29f, .68f, 2.2f), local(.29f, .68f, 2.2f), .082f, BLACK);
        for (int j = -1; j <= 1; j++)
            lamp(local(j * .09f, .62f, 2.3f), local(.088f + j * .09f, .741f, 2.3f), .019f,
                 j == 1 ? ROSE : MILK);
        quad(local(-1.18f, 1.16f, 1.75f), local(1.18f, 1.16f, 1.75f), local(1.18f, 1.23f, 2),
             local(-1.18f, 1.23f, 2), INK);
        lamp(local(-1.18f, 1.23f, 2), local(1.18f, 1.23f, 2), .019f, lampColor);
    }
}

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
    Color c = job == 4 ? SEA : SUN;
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
static int mapY;
static Vector2 marker(Vector2 p) { return V(86 + p.x * .305f, mapY + p.y * .305f); }
static void mapPanel(void) {
    mapY = cockpitMode() ? 292 : 358;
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
    for (int i = 0; i < 6; i++)
        if (!(scenic & (1 << i)))
            DrawCircleV(marker(tokens[i]), 2.12f, WHITE);
    if (walking) {
        Vector2 p = marker(parked);
        DrawCircleV(p, 6, INK);
        DrawCircleV(p, 4, SEA);
    }
    Vector2 dot = marker(driver);
    Vector2 aim = marker(target);
    Vector2 turn = marker(crossing(driver));
    Vector2 corner = fabsf(sinf(heading)) > .7f ? V(aim.x, turn.y) : V(turn.x, aim.y);
    line(dot, turn, 2, SUN);
    line(turn, corner, 2, SUN);
    line(corner, aim, 2, SUN);
    DrawCircleV(aim, 5, INK);
    DrawCircleV(aim, 3.7f, SUN);
    for (int i = 0; i < job; i++)
        DrawCircleV(marker(patrol[i]), 3.6f, tick % 19 > 8 ? ROSE : C(238bff));
    Vector2 dir = facing(heading), wing = V(-dir.y, dir.x);
    Vector2 base = Vector2Subtract(dot, Vector2Scale(dir, 4));
    DrawCircleV(dot, 5.7f, INK);
    line(base, Vector2Add(dot, Vector2Scale(dir, 6)), 3, WHITE);
    line(Vector2Add(dot, Vector2Scale(dir, 6)), Vector2Add(base, Vector2Scale(wing, 4)), 2, WHITE);
    line(Vector2Add(dot, Vector2Scale(dir, 6)), Vector2Subtract(base, Vector2Scale(wing, 4)), 2,
         WHITE);
}
static void render(void) {
    static Shader sh;
    if (!sh.id)
        sh = LoadShader("metropolis.vs", "metropolis.fs");
    float t = mode == TITLE ? age / 60.f : elapsed;
    Vector2 forward = facing(chase);
    Vector2 camPos = Vector2Subtract(driver, Vector2Scale(forward, 7.58f));
    Vector2 gaze = Vector2Add(driver, Vector2Scale(forward, 8));
    // Keep the chase camera out of facades when backing into a tight turn.
    for (int i = 1; i <= 8; i++) {
        Vector2 test = Vector2Lerp(driver, camPos, i / 8.f);
        if (blocked(test) && fabsf(test.x) < 195 && fabsf(test.y) < 195) {
            camPos = Vector2Lerp(driver, camPos, (i - 1) / 8.f);
            break;
        }
    }
    float drift = fabsf(arc(heading - course));
    Camera3D cam = {P(camPos.x, 2.78f + drift, camPos.y), P(gaze.x, .62f, gaze.y),
                    P(steer * .054f, 1, 0), 58 + boostPower * 8, CAMERA_PERSPECTIVE};
    if (mode == TITLE) {
        cam.position = P(driver.x - 2.77f + .38f * sinf(t * .43f), 2.04f, driver.y + 5.79f);
        cam.target = P(driver.x - .57f, -.24f, driver.y - 3.86f);
    }
    Vector2 lights = walking ? parked : driver;
    float yaw = walking ? parkedYaw : heading;
    Vector4 params = {lights.x, t, lights.y, boostPower};
    Vector4 state = {sinf(yaw), cosf(yaw), heat, skid};
    Vector4 police = {-450, -450, -450, -450};
    float best = 500;
    for (int i = 0; i < job; i++) {
        float d = Vector2Distance(patrol[i], driver);
        if (d < best) {
            best = d;
            police.x = patrol[i].x;
            police.y = patrol[i].y;
        }
    }
    police.z = target.x;
    police.w = target.y;
    EndMode2D();
    if (walking)
        streetCamera(&cam);
    else if (cockpitMode())
        cabinCamera(&cam);
    BeginMode3D(cam);
    BeginShaderMode(sh);
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "run"), &params, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "state"), &state, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "police"), &police, SHADER_UNIFORM_VEC4);
    Vector3 ray = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    Vector3 side = Vector3Scale(Vector3Normalize(Vector3CrossProduct(ray, cam.up)), 590);
    Vector3 top = Vector3Scale(Vector3Normalize(Vector3CrossProduct(side, ray)), 365);
    Vector3 center = Vector3Add(cam.position, Vector3Scale(ray, 450));
    Vector3 a = Vector3Add(center, side), b = Vector3Subtract(center, side);
    quad(Vector3Add(a, top), Vector3Add(b, top), Vector3Subtract(b, top), Vector3Subtract(a, top),
         C(0000ff));
    quad(P(-490, -.55f, -490), P(490, -.55f, -490), P(490, -.55f, 490), P(-490, -.55f, 490),
         C(00ff00));
    quad(P(-204, 0, -204), P(204, 0, -204), P(204, 0, 204), P(-204, 0, 204), C(ff00ff));
    seaside(t);
    for (int i = -3; i < 3; i++)
        for (int j = -3; j < 3; j++)
            block(i, j, t);
    boardwalk(t);
    if (mode != TITLE) {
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
        Vector2 v = traffic(i);
        if (Vector2Distance(driver, v) > 112)
            continue;
        float yaw = (i < 14 ? 0 : PI * .5f) + (i % 2 ? PI : 0);
        Color paint[] = {C(5386c1), C(fed5dc), C(99254a), C(5fc3b6), C(dc7712)};
        coupe(v.x, v.y, paint[i % 5], false, i % 2, yaw);
    }
    for (int i = 0; i < job; i++) {
        Vector2 p = patrol[i];
        if (Vector2Distance(driver, p) > 143)
            continue;
        coupe(p.x, p.y, C(23315b), false, 0, policeYaw[i]);
        lamp(local(-.58f, 1.39f, .1f), local(.58f, 1.39f, .1f), .099f, WHITE);
        for (int j = -1; j <= 1; j += 2)
            lamp(local(.08f * j, 1.54f, .1f), local(.54f * j, 1.54f, .1f), .11f,
                 (tick % 16 < 8) == (j == 1) ? C(178fff) : C(ff123f));
    }
    if (walking)
        coupe(parked.x, parked.y, C(483687), true, 0, parkedYaw);
    else if (!cockpitMode()) {
        coupe(driver.x, driver.y, hit && tick % 10 < 3 ? ROSE : C(483687), true, 0, heading);
        if (motor > 5 || mode == TITLE)
            plumes(t);
    }
    EndShaderMode();
    EndMode3D();
    beginLayout();
    downpour(t, driver.x);
    if (cockpitMode())
        insideCar();
    driveSound(fabsf(motor) / 42, Clamp(drift * 3.8f, 0, 1), heat);
    if (walking)
        driveLevel = 0;
    if (hideHud() || mode == END)
        return;
    mapPanel();
    pill(15, 15, 226, 47, Fade(INK, .9f));
    text(job ? TextFormat("JOB %d / 3    %s", job > 3 ? 3 : job, contracts[job]) : "FREE DRIVE",
         128, 21, 15, SEA);
    text(job ? TextFormat("%04d M     %02d S", (int)Vector2Distance(driver, target),
                          (int)ceilf(deadline))
             : "GOLD RING STARTS JOB",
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
    Vector2 to = Vector2Subtract(target, driver);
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
