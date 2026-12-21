#define SHOWCASE 2
#define STYLE 2
#define NAME "NEON PURSUIT"
#define MOVE "Steer"
#define PRIMARY "Nitro"
#define SECONDARY "Brake"
#define PROMPT "Chase"
#define TIP "Draft behind traffic. Dodge close for a free burst of nitro."
#define RULE "Catch three gold couriers before they escape the city."
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})

static int caught, life, nitro, hit, popup;
static float road, ped, motor, steer, gas, target, traffic, elapsed;
static bool removed[120];
enum { LOCK = 19, BURST = 29 };
static int draft, tucked, combo, comboTime, near, burst, sling, flash;
static float strikeX, strikeZ;
static Color strikeColor;
static float boostPower;
static void impact(float x, float ahead, Color color) {
    burst = BURST;
    strikeX = x;
    strikeZ = road + ahead;
    strikeColor = color;
}
static float seed(int i) {
    unsigned u = (unsigned)(i + 74) * 3266489917u;
    u ^= u >> 15;
    u *= 2246822519u;
    return (u >> 8) / 16777216.f;
}
static float lineX(int i) {
    float lane = floorf(4 * seed(i + 17));
    float slide = difficulty == REMIX ? .72f * sinf(.13f * i + elapsed * 2.6f) : 0;
    return (lane - 1.5f) * 3.5f + slide;
}
static float front(int i) { return traffic + 24 + i * 17 + 5 * seed(i + 85) - road; }
static float rival(void) {
    return 4.68f * sinf(elapsed * (difficulty == EXPERT ? 1.1f : .8f) + caught * 5.4f + .5f);
}
static void reset(void) {
    draft = combo = comboTime = near = burst = sling = flash = 0;
    tucked = -1;
    boostPower = 0;
    caught = nitro = hit = popup = score = 0;
    life = difficulty == EASY ? 6 : difficulty == EXPERT ? 3 : 4;
    road = traffic = ped = steer = elapsed = 0;
    gas = 100;
    motor = 29;
    target = 92;
    for (int i = 0; i < 120; i++)
        removed[i] = false;
}
static void step(void) {
    if (burst)
        burst--;
    if (flash)
        flash--;
    if (near)
        near--;
    if (sling)
        sling--;
    if (comboTime && !--comboTime)
        combo = 0;
    elapsed += 1.f / 60;
    if (hit)
        hit--;
    if (popup)
        popup--;
    if (nitro)
        nitro--;
    if (!nitro && pressed(A, KEY_SPACE) && gas >= 36) {
        nitro = 69;
        gas -= 36;
        ping(8);
    }
    boostPower = Lerp(boostPower, nitro ? 1 : 0, .117f);
    bool brake = down(B, KEY_X);
    steer = Lerp(steer, axis(0), .22f);
    ped = Clamp(ped + steer * (brake ? .212f : .168f), -6.32f, 6.32f);
    motor = Lerp(motor, brake ? 14 : nitro ? 58 : 39, .067f);
    road += motor / 60;
    traffic += 18.f / 60;
    gas = fminf(100, gas + .158f);
    float pace = (difficulty == EASY ? 26 : difficulty == EXPERT ? 32 : 29) + 1.5f * caught;
    target += pace / 60;
    if (target - road < 5.6f) {
        if (fabsf(ped - rival()) < 2.45f) {
            impact(rival(), target - road, SUN);
            flash = 18;
            caught++;
            ping(11);
            gas = fminf(100, gas + 25);
            popup = 64;
            score += 1000;
            spray(V(400, 150), SUN, 36);
            if (caught == 3) {
                score += (int)(life * 360 + fmaxf(0, 1800 - road));
                finish("INTERCEPTED", true);
                return;
            }
            target = road + 102 + caught * 14;
        } else
            target = fmaxf(target, road + 4.1f);
    }
    // Lock a slipstream to one car. You must exit its wake and pass that
    // same car close enough to launch. Collision forfeits the charge.
    if (tucked >= 0 && (removed[tucked] || front(tucked) > 26)) {
        tucked = -1;
        draft = 0;
    }
    for (int i = 0; i < 120; i++) {
        if (removed[i])
            continue;
        float dz = front(i), dx = fabsf(lineX(i) - ped);
        if (dz > 4 && dz < 21 && dx < 1.35f && (tucked == -1 || tucked == i)) {
            tucked = i;
            if (draft < LOCK && ++draft == LOCK)
                ping(10);
        }
        if (dz < -3.8f) {
            removed[i] = true;
            if (dx < 2.99f) {
                combo = combo < 5 ? combo + 1 : 5;
                comboTime = 168;
                near = 43;
                score += 140 * combo;
                gas = fminf(100, gas + 15);
                if (tucked == i && draft == LOCK) {
                    score += 450;
                    nitro = 69;
                    sling = 57;
                    ping(8);
                    impact(ped, 1, SEA);
                } else
                    ping(5 + combo);
            } else
                score += 30;
        } else if (dz < 3.96f && dx < 1.98f) {
            removed[i] = true;
            if (nitro || hit) {
                if (nitro) {
                    if (!flash)
                        impact(lineX(i), dz, SEA);
                    score += 100;
                    ping(7);
                    spray(V(400, 264), SEA, 9);
                }
            } else {
                impact(lineX(i), dz, ROSE);
                comboTime = combo = sling = near = 0;
                life--;
                motor = 14;
                hit = 62;
                ping(0);
                spray(V(400, 264), ROSE, 24);
                if (!life) {
                    finish("WRECKED", false);
                    return;
                }
            }
        }
    }
    if (target >= 1800 || elapsed >= 58)
        finish("ESCAPED", false);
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
static float carX, carZ, roll;
static Vector3 local(float x, float y, float z) {
    return P(carX + x - z * roll, y - x * roll * .28f, carZ + z + x * roll);
}
// Loft each body from transverse sections, including a continuous greenhouse.
static void coupe(float x, float z, Color base, bool player, int model) {
    static const float profile[][5] = {
        {-2.32f, .78f, .36f, .62f, .59f},  {-1.84f, 1.04f, .63f, .64f, .72f},
        {-.93f, 1.06f, .73f, .75f, .82f},  {-.28f, .99f, .72f, .72f, 1.27f},
        {.52f, 1, .78f, .69f, 1.3f},       {1.44f, 1.11f, .74f, .62f, .92f},
        {1.86f, 1.096f, .72f, .63f, .96f}, {2.17f, .959f, .66f, .62f, .8f}};
    carX = x;
    carZ = z;
    roll = player ? steer * .17f : 0;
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
        if (player) {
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
static void skyline(int key, int s, float z) {
    float d = seed(key + 47);
    float x = s * (14 + 10 * d), h = 8 + seed(key * 8) * 37;
    float w = 6 + 5 * seed(key * 3 + 83), l = 6 + 3.6f * d;
    Color facade = (Color){32 + 211 * seed(key + 3), 0, 94, 255};
    Color neon = seed(key + 28) < .33f ? C(4bebff) : d > .48f ? C(ff2595) : C(ff983c);
    DrawCube(P(x, h * .5f - 2, z), w, h + 4, l, facade);
    float ix = x - s * w * .5f;
    DrawCube(P(x, h - 4, z), w + .14f, .15f, l + .12f, lit(neon));
    if (d > .59f) {
        DrawCube(P(x, h + 2, z), w * .66f, 4, l * .78f, facade);
        lamp(P(x, h + 3, z), P(x, h + 8, z), .054f, ROSE);
        DrawSphereEx(P(x, h + 8, z), .18f, 4, 6, lit(WHITE));
    }
    if (d < .28f) {
        DrawCube(P(ix, 5.4f, z), .42f, 8, 2.4f, INK);
        lamp(P(ix - .23f * s, 1.4f, z + 1.2f), P(ix - .23f * s, 9.4f, z + 1.2f), .043f, neon);
        for (int j = 0; j < 6; j++) {
            int bits = (int)(seed(j + key) * 127) + 32;
            for (int m = 0; m < 7; m++) {
                if (!(bits & (1 << m)))
                    continue;
                float t = 2.25f + j * 1.13f;
                float u = z + (m % 3 - 1) * .36f;
                if (m < 3)
                    DrawCube(P(ix - .27f * s, t, u), .08f, .8f, .088f, lit(neon));
                else
                    DrawCube(P(ix - .27f * s, t + (m - 4.5f) * .26f, z), .08f, .08f, .96f,
                             lit(neon));
            }
        }
    } else {
        DrawCube(P(ix, 6, z - l * .4f), .21f, 12, .116f, lit(neon));
    }
}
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
static void collision(void) {
    if (!burst)
        return;
    float t = 1 - burst / (float)BURST;
    float z = road - strikeZ - 22 * t;
    float radius = 1.3f + t * 8;
    for (int i = 0; i < 44; i++) {
        float a = i * 2 * PI / 44;
        float b = (i + 1) * 2 * PI / 44;
        float r = radius + .17f;
        quad(P(strikeX + radius * cosf(a), .16f, z + radius * sinf(a)),
             P(strikeX + r * cosf(a), .16f, z + r * sinf(a)),
             P(strikeX + r * cosf(b), .16f, z + r * sinf(b)),
             P(strikeX + radius * cosf(b), .16f, z + radius * sinf(b)),
             Fade(strikeColor, .91f * (1 - t)));
    }
    for (int i = 0; i < 154; i++) {
        float a = seed(77 * i + 19) * 2 * PI, r = (.22f + t) * (1.4f + 7.96f * seed(i + 163));
        float h = .3f + (1.3f + 12.6f * seed(i + 39)) * t - 9.8f * t * t;
        Vector3 p = P(strikeX + r * cosf(a), h, z + r * sinf(a));
        Vector3 tip = Vector3Add(
            p, P(.63f * cosf(a), .085f + .81f * seed(i + 39) - 1.2f * t, .53f * sinf(a)));
        Vector3 w = P(.042f, .076f, .024f);
        quad(p, Vector3Add(p, w), Vector3Add(tip, Vector3Scale(w, .2f)), tip,
             Fade(i % 4 ? strikeColor : WHITE, 1 - t * t));
    }
}
static void downpour(float time, float dist) {
    float rain = Clamp((fabsf(dist - 670) - 59) * .1f, 0, 1);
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
static void render(void) {
    static Shader sh;
    if (!sh.id)
        sh = LoadShader("metropolis.vs", "metropolis.fs");
    float dist = mode == TITLE ? age * .46f : road;
    float time = mode == TITLE ? age / 60.f : elapsed;
    float focus = .8f * ped;
    float bend = .0056f * sinf(.012f * dist + .4f) + .0023f * sinf(.027f * dist);
    Camera3D cam = {P(focus, 2.58f, 7.35f), P(focus, .64f, -9), P(steer * .042f, 1, 0),
                    59 + boostPower * 10, CAMERA_PERSPECTIVE};
    if (burst) {
        float shake = burst / (float)BURST;
        cam.position.x += .12f * shake * sinf(time * 97);
        cam.position.y += .093f * shake * cosf(time * 57);
        cam.fovy += shake * 4;
    }
    if (mode == TITLE) {
        cam.position = P(-2.77f + .38f * sinf(time * .47f), 2.04f, 5.79f);
        cam.target = P(-.57f, -.24f, -3.86f);
    }
    Vector4 params = {dist, time, ped, boostPower};
    // Draw caustic pools below the actual traffic positions.
    Vector4 reflected = {-70, -100, -70, -100};
    int count = 0;
    for (int i = 0; i < 120 && count < 2; i++) {
        if (removed[i] || front(i) < -3 || front(i) > 45)
            continue;
        if (!count) {
            reflected.x = lineX(i);
            reflected.y = -front(i);
        } else {
            reflected.z = lineX(i);
            reflected.w = -front(i);
        }
        count++;
    }
    Vector4 runner = {rival(), road - target, burst / (float)BURST, draft / (float)LOCK};
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(sh);
    SetShaderValue(sh, GetShaderLocation(sh, "drift"), &reflected, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "runner"), &runner, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "bend"), &bend, SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "run"), &params, SHADER_UNIFORM_VEC4);
    quad(P(-260, -196, -164), P(260, -196, -164), P(260, 196, -164), P(-260, 196, -164), C(0000ff));
    for (int j = 0; j < 31; j++) {
        float z = 9 - j * 5;
        quad(P(-9, 0, z), P(9, 0, z), P(9, 0, z - 5), P(-9, 0, z - 5), C(ff00ff));
    }
    for (int s = -1; s <= 1; s += 2) {

        for (int j = -1; j <= 12; j++) {
            int k = (int)(dist / 10) + j;
            float z = dist - k * 10;
            DrawCube(P(s * 8, .39f, z - 5), .72f, .86f, 10.05f, C(1b2140));
            bool skyway = k >= 33 && k < 54;
            bool tunnel = k >= 60 && k < 74;
            if (skyway) {
                // Coastal viaduct with paired cable stays.
                if (k % 7 == 1) {
                    lamp(P(s * 8.1f, 0, z), P(s * 8.1f, 16, z), .42f, C(683481));
                    lamp(P(-8.1f, 12, z), P(8.1f, 12, z), .24f, SEA);
                    for (int i = -3; i < 4; i++) {
                        if (i)
                            lamp(P(s * 8, 15 - abs(i) * 1.4f, z), P(s * 8, 1, z + i * 9), .048f,
                                 i < 0 ? SEA : ROSE);
                    }
                } else if (k % 3 == 0)
                    skyline(k * 7 + s, s, z - 6);
            } else if (tunnel) {
                DrawCube(P(s * 10, 4.1f, z - 5), 2, 10, 10.15f, C(24223d));
                DrawCube(P(0, 9, z - 5), 24, 2, 10.05f, C(1d1429));
                lamp(P(s * 8.89f, 4, z), P(s * 8.89f, 4, z - 10), .18f, SUN);
                if (s == 1)
                    lamp(P(-8, 7.74f, z), P(8, 7.74f, z), .12f, k % 3 == 1 ? ROSE : WHITE);
            } else
                skyline(k * 7 + s, s, z);
            Color color = s > 0 ? C(ff1276) : C(24e9ff);
            lamp(P(7.62f * s, .64f, z), P(7.62f * s, .64f, z - 10), .053f, color);
            if (k % 3 == 0) {
                lamp(P(s * 7.73f, .77f, z), P(s * 7.73f, 6.62f, z), .128f, C(334074));
                lamp(P(s * 7.73f, 6.62f, z), P(s * 5.45f, 7.2f, z), .088f, WHITE);
            }
            if (s == 1 && !skyway && !tunnel && k % 13 == 7) {
                DrawCube(P(0, 8.12f, z), 30, 2, 4, C(27365e));
                lamp(P(-11, 7.24f, z + 2.1f), P(11, 7.24f, z + 2.1f), .097f, C(ff941a));
            }
        }
    }
    Color paint[] = {C(2a53af), C(d2d2eb), C(8e2649), C(83a8a6)};
    for (int i = 0; i < 120; i++)
        if (!removed[i] && front(i) > -4 && front(i) < 102)
            coupe(lineX(i), -front(i), paint[i % 4], false, i % 2);
    if (target - road < 148)
        coupe(rival(), road - target, C(ffbd20), false, 0);
    coupe(ped, 0, hit && tick % 12 < 4 ? C(ff1056) : C(9c74ec), true, 0);
    plumes(time);
    collision();
    EndShaderMode();
    EndMode3D();
    beginLayout();
    downpour(time, dist);
    if (hideHud() || mode == END)
        return;
    float gap = target - road;
    if (gap > 0 && caught < 3) {
        Vector2 aim = GetWorldToScreenEx(
            P(rival() + bend * gap * gap / (1 + .012f * gap), 2.2f, -gap), cam, 800, 450);
        float y = aim.y - 21;
        pill(aim.x - 30, y - 22, 60, 21, INK);
        text(TextFormat("%d M", (int)gap), aim.x, y - 19, 14, SUN);
        DrawTriangle(V(aim.x - 8, y + 1), V(aim.x, y + 10), V(aim.x + 8, y + 1), SUN);
    }
    pill(17, 16, 188, 44, Fade(INK, .88f));
    text(TextFormat("TAGS     %d / 3", caught), 110, 22, 18, SUN);
    for (int j = 0; j < life; j++)
        pill(33 + j * 26, 46, 22, 6, hit ? ROSE : SEA);
    pill(579, 16, 204, 44, Fade(INK, .88f));
    text(TextFormat("%d M    /   %02d S", (int)fmaxf(0, 1800 - target), (int)ceilf(58 - elapsed)),
         680, 27, 18, MILK);
    pill(300, 396, 200, 39, INK);
    text(TextFormat("%03d  KM/H   %06d", (int)(motor * 3.6f), score), 400, 402, 15, MILK);
    pill(307, 423, 186 * gas / 100, 6, SEA);
    if (!popup && !hit && (road < 77 || (road > 328 && road < 397) || (road > 600 && road < 659)))
        text(road < 77    ? "01   /   MIDTOWN"
             : road < 397 ? "02   /   SKYBRIDGE"
                          : "03   /   UNDERPASS",
             400, 32, 16, MILK);
    if (popup || hit || near || sling) {
        pill(274, 77, 252, 34, Fade(INK, .88f));
        text(popup   ? "INTERCEPT +1000"
             : hit   ? "IMPACT"
             : sling ? "SLINGSHOT +450"
                     : TextFormat("NEAR MISS x%d", combo),
             400, 82, 20,
             popup ? SUN
             : hit ? ROSE
                   : SEA);
    }
    if (draft && !removed[tucked]) {
        pill(107, 397, 170, 34, Fade(INK, .88f));
        text(draft == LOCK ? "DODGE NOW" : "SLIPSTREAM", 192, 401, 15, draft == LOCK ? SUN : WHITE);
        pill(114, 422, 156 * draft / LOCK, 5, SEA);
    }
}
