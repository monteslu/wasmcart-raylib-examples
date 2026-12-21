#define SHOWCASE 1
#define STYLE 2
#define NAME "HYDRO RUSH"
#define MOVE "Steer"
#define PRIMARY "Turbo"
#define SECONDARY "Carve"
#define PROMPT "Race"
#define TIP "Draft Vega for half a second. Pull aside for a free boost."
#define RULE "Beat Vega to gate 24. Pass between flags to buy time."
#include "arcade.h"

#define P(x, y, z) ((Vector3){x, y, z})
static float travel, lateral, yaw, speed, charge, left, surf;
static int gates, chain, note, turbo;
enum { FLIGHT = 63, LANDING_WINDOW = 18, SPLASH = 31 };
static int air, splash, clean, jumps;
enum { ROLL_FRAMES = 39 };
static int rolling, rollSide;
static float bankAngle(void) {
    if (!rolling)
        return 0;
    float t = 1 - rolling / (float)ROLL_FRAMES;
    return rollSide * 2 * PI * t * t * (3 - 2 * t);
}
static float landingX, landingZ;
static bool rampGate(int i) { return i == 0 || i == 4 || i == 9 || i == 12 || i == 17 || i == 21; }
static float marker(int i) { return 38 + 36 * i; }
static float lane(int i) {
    float f = 7.2f * sinf(i * .84f) + 3.1f * sinf(i * 1.58f + .5f);
    return difficulty == REMIX ? -f + 1.6f * sinf(i + surf * 1.4f) : f;
}
static float width(void) { return difficulty == EASY ? 5.5f : difficulty == EXPERT ? 3.5f : 4.25f; }
static float wave(float x, float z) {
    float y = travel - z;
    return .146f * sinf(.61f * x + .83f * y - 2.4f * surf) +
           .24f * sinf(-.43f * x + .49f * y + 1.8f * surf) +
           .069f * sinf(.27f * x + 1.63f * y - 3.3f * surf);
}
// A floating kick ramp rises 1.3 metres in the last seven metres of a gate.
static float climb(void) {
    if (!rampGate(gates))
        return 0;
    float offset = fabsf(lateral - lane(gates));
    return Clamp((travel - marker(gates) + 7) / 7, 0, 1) * Clamp((3.3f - offset) * 1.25f, 0, 1);
}
static float lift(void) {
    float f = air / (float)FLIGHT;
    return air ? f * (1.3f + (1 - f) * 14.f) : climb() * 1.3f;
}
#include "hydro/vega.h"
static void reset(void) {
    grid();
    rolling = rollSide = 0;
    air = splash = clean = jumps = 0;
    landingX = landingZ = 0;
    travel = lateral = yaw = surf = 0;
    gates = chain = note = turbo = score = 0;
    charge = 100;
    left = difficulty == EASY ? 25 : difficulty == EXPERT ? 12 : 18;
    speed = 15;
}
static void step(void) {
    if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V))
        cockpit = !cockpit;
    if (note)
        note--;
    if (turbo)
        turbo--;
    if (splash)
        splash--;
    bool tap = pressed(A, KEY_SPACE);
    if (air) {
        if (rolling)
            rolling--;
        if (!rollSide && !clean && air > ROLL_FRAMES &&
            pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C)) {
            rolling = ROLL_FRAMES;
            rollSide = yaw < 0 ? -1 : 1;
            ping(7);
        }
        // The first tap commits the landing. Mashing through the meter won't help.
        if (tap && !clean) {
            clean = air > LANDING_WINDOW || rolling ? -1 : 1;
            ping(clean == 1 ? 11 : 2);
        }
        if (!--air) {
            splash = SPLASH;
            landingX = lateral;
            landingZ = travel;
            if (clean == 1) {
                score += rollSide ? 1450 : 600;
                if (rollSide)
                    charge = fminf(100, charge + 33);
                left += .65f;
                turbo = 49;
                ping(9);
            } else if (clean < 0) {
                speed *= .63f;
                turbo = 0;
                ping(0);
            } else
                ping(3);
        }
    } else if (tap && !turbo && charge >= 33) {
        charge -= 33;
        turbo = 57;
        ping(9);
    }
    bool carve = !air && down(B, KEY_X);
    yaw = Lerp(yaw, axis(0), carve ? .32f : .14f);
    lateral = Clamp(lateral + yaw * (carve ? .27f : .21f), -14, 14);
    speed = Lerp(speed, carve ? 12 : turbo ? 36 : 20 + gates * .19f, .082f);
    travel += speed / 60;
    surf += 1.f / 60;
    opponent();
    left -= 1.f / 60;
    charge = fminf(100, charge + .064f);
    if (left <= 0) {
        finish("TIME UP", false);
        return;
    }
    if (travel >= marker(gates)) {
        float distance = fabsf(lateral - lane(gates));
        if (distance <= width()) {
            chain++;
            if (chain % 5 == 0)
                charge = 100;
            left += difficulty == EXPERT ? 1.32f : 1.24f;
            charge = fminf(100, charge + 14);
            score += (distance < 1 ? 180 : 100) * fminf(5, chain);
            ping(4 + chain % 8);
            spray(V(400, 138), SUN, 18);
        } else {
            chain = 0;
            ping(0);
        }
        if (rampGate(gates) && distance < 2.9f) {
            air = FLIGHT;
            clean = rollSide = rolling = 0;
            jumps++;
            score += 125;
        }
        note = 35;
        if (++gates == 24) {
            score += (int)(left * 125);
            // Compare sub-frame crossing times when both bows clear the line together.
            float line = marker(23);
            bool won = (travel - line) / speed > (vega.distance - line) / vega.velocity;
            if (won)
                score += 3000;
            finish(won ? "GOLD   +3000" : "SILVER", true);
        }
    }
}

static void tri(Vector3 a, Vector3 b, Vector3 c, Color color) {
    DrawTriangle3D(a, b, c, color);
    DrawTriangle3D(a, c, b, color);
}
static void sheet(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color color) {
    tri(a, b, c, color);
    tri(c, d, a, color);
}
static void rod(Vector3 a, Vector3 b, float r, float s, Color color) {
    DrawCylinderEx(a, b, r, s, 10, color);
}
static float rnd(int k) {
    unsigned h = (unsigned)k * 2654435769u;
    h = (h ^ (h >> 16)) * 2246822519u;
    return (h >> 8) / 16777216.f;
}
static void marina(int key, float side, float z) {
    float x = 20 * side;
    float l = 2.3f + 2 * rnd(key + 32);
    DrawCube(P(x, 1, z), 5, .25f, l * 2, C(ac795a));
    for (int s = -1; s <= 1; s += 2) {
        for (int j = -1; j <= 1; j++) {
            float px = x + 2.26f * s, pz = z + j * l * .93f;
            rod(P(px, -.9f, pz), P(px, 1.76f, pz), .094f, .121f, C(5c3740));
            rod(P(px, 1.6f, pz), P(px, 1.8f, pz), .13f, .144f, MILK);
        }
    }
    Color paint = key == 4 ? C(ff7148) : key == 28 ? SEA : C(ffb344);
    DrawCube(P(x, 2.5f, z), 3.7f, 2.8f, 3.9f, paint);
    DrawCube(P(x - side * 1.88f, 2.58f, z), .15f, 1.31f, 2.97f, C(294757));
    for (int k = -2; k <= 2; k++)
        DrawCube(P(x - side * 1.97f, 2.58f, z + k * .73f), .12f, 1.48f, .075f, MILK);
    for (int s = -1; s <= 1; s += 2) {
        DrawCube(P(x, 2.57f, z + s * 1.98f), 2.42f, 1.24f, .11f, C(15415b));
        sheet(P(x, 5.16f, z - 2.38f), P(x, 5.16f, z + 2.38f), P(x + s * 2.56f, 3.7f, z + 2.38f),
              P(x + s * 2.56f, 3.7f, z - 2.38f), C(8c392c));
        tri(P(x, 5.16f, z + s * 1.95f), P(x - 2, 3.88f, z + s * 1.95f),
            P(x + 2, 3.88f, z + s * 1.95f), MILK);
    }
    float mx = x + 1.61f * side;
    rod(P(mx, 1, z + 2.29f), P(mx, 8, z + 2.29f), .062f, .043f, WHITE);
    tri(P(mx, 8, z + 2.29f), P(mx, 6.9f, z + 2.29f),
        P(mx - 2.1f, 7.41f, z + 2.4f + .66f * sinf(surf * 6)), paint);
}
static void catboat(float x, float z, int k) {
    float y = wave(x, z);
    rod(P(x, y + .21f, z - 2.52f), P(x, y + .22f, z + 2.13f), .18f, .68f, MILK);
    rod(P(x, y, z), P(x, y + 7, z), .061f, .042f, INK);
    Color fabric = k % 2 ? C(ff5443) : C(ffc455);
    for (int s = -1; s <= 1; s += 2) {
        Vector3 top = P(x, y + (s > 0 ? 6.9f : 5.66f), z);
        Vector3 base = P(x, y + 1.16f, z);
        for (int i = 1; i <= 9; i++) {
            float f = i / 9.f;
            Vector3 q = P(x + .68f * sinf(f * PI) + .083f * sinf(surf * 2 + 4 * f),
                          y + 1.14f + .27f * f, z + s * 2.34f * f);
            tri(top, base, q, i == 6 || i < 3 ? MILK : fabric);
            base = q;
        }
    }
}
static void shore(int seed, float x, float z) {
    float rise = 1 + 14 * rnd(seed);
    float side = x > 0 ? 1 : -1;
    if (seed == 4 || seed == 28 || seed == 64 || seed == 76)
        marina(seed, side, z);
    if (seed == 6 || seed == 17 || seed == 55 || seed == 71)
        catboat(side * 17.86f, z, seed);
    // Sand aprons, intertidal boulders and outlying pinnacles.
    DrawCylinderEx(P(x, -1.1f, z), P(x, 1.5f, z), 10, 6, 12, C(f2c989));
    for (int i = 0; i < 12; i++) {
        float side = x > 0 ? -1 : 1;
        float bx = x + side * (6 + 6 * rnd(seed * 9 + i)), bz = z + 14 * rnd(seed * 51 + i) - 7;
        float r = .53f + rnd(seed * 12 + i) * 2.1f;
        float tall = .24f + r * r * rnd(seed * 13 + i) * 1.3f;
        DrawCylinderEx(P(bx, -.8f, bz), P(bx + r * .32f, tall, bz), r * 1.3f, r * .66f, 7,
                       C(75626a));
        if (tall > 2)
            DrawCylinderEx(P(bx + r * .32f, tall, bz), P(bx + r * .31f, tall + .39f, bz), r * .81f,
                           r * .52f, 8, C(77a831));
    }
    for (int i = 0; i < 6; i++) {
        int k = seed * 7 + i;
        float a = x + 9 * rnd(k + 78) - 4, b = z + 13 * rnd(k + 43) - 6,
              h = rise * (.32f + .8f * rnd(k + 71)), r = 2 + 4 * rnd(k + 2);
        Vector3 base = P(a, -1, b), top = P(a + 1, h, b - 1);
        DrawCylinderEx(base, top, r + 1, r * .78f, 8, C(886454));
        DrawCylinderEx(top, P(top.x, h + .74f, b - 1), r * .87f, r * .68f, 9,
                       i % 2 ? C(75b344) : C(5f9335));
        // Break the plateau with tree crowns and vines silhouetted against the sky.
        if (z > -77 && h > 2) {
            for (int j = 0; j < 7; j++) {
                float theta = 2.4f * j + k;
                float size = .6f + 1.44f * rnd(k * 37 + j);
                Vector3 q =
                    P(top.x + r * .5f * cosf(theta), top.y + .65f, top.z + r * .52f * sinf(theta));
                DrawSphereEx(q, size, 4, 6, j % 3 ? C(316733) : C(6c9c38));
                if (j < 3) {
                    Vector3 lip = P(top.x - side * r * .81f, top.y + .36f, top.z + (j - 1) * .65f);
                    rod(lip, Vector3Add(lip, P(-.44f * side, -size, 0)), .36f, .04f, C(457439));
                }
            }
        }
        if ((seed == 3 || seed == 21 || seed == 62) && i == 0) {
            float mx = top.x, mz = top.z;
            for (int j = 0; j < 5; j++)
                rod(P(mx, h + .8f + 1.4f * j, mz), P(mx, h + 2.2f + 1.4f * j, mz), 1.7f - .14f * j,
                    1.56f - .14f * j, j % 2 ? C(ed3421) : WHITE);
            rod(P(mx, h + 7.8f, mz), P(mx, h + 8.4f, mz), 1.3f, 1.34f, INK);
            rod(P(mx, h + 8.4f, mz), P(mx, h + 10, mz), .91f, .91f, SUN);
            rod(P(mx, h + 10, mz), P(mx, h + 11.5f, mz), 1.35f, .04f, C(ed3421));
        }
        if (rnd(k + 109) < .43f)
            continue;
        Vector3 root = P(a, h + .5f, b),
                crown = P(a + (rnd(k) - .5f) * 4, h + 3 + 3 * rnd(k + 162), b);
        Vector3 bend = Vector3Add(Vector3Lerp(root, crown, .52f), P(.55f * side, 0, .22f));
        rod(root, bend, .24f, .17f, C(73452f));
        rod(bend, crown, .17f, .115f, C(81543a));
        int fronds = 7 + (int)(6 * rnd(k + 204));
        for (int u = 0; u < fronds; u++) {
            int seed = k * 37 + u;
            float theta = u * 2.4f + k, sz = 1.45f + 2.56f * rnd(seed);
            float arc = .54f + 1.31f * rnd(seed + 83);
            Vector3 tip = Vector3Add(crown, P(sz * cosf(theta), arc - sz * .61f,
                                              sz * sinf(theta) + .18f * sinf(surf * 2 + k)));
            Color leaf = ColorLerp(C(286834), C(a0cb2c), rnd(seed + 128));
            Vector3 off = P(.51f * sinf(theta), .11f, -.51f * cosf(theta));
            Vector3 prev = crown;
            int n = z > -39 ? 5 : 2;
            for (int j = 1; j <= n; j++) {
                float f = (float)j / n;
                Vector3 mid = Vector3Lerp(crown, tip, f);
                mid.y += arc * 3.4f * f * (1 - f);
                float spread = sinf((f - .5f / n) * PI);
                Vector3 span = Vector3Scale(off, spread);
                Vector3 vane = Vector3Subtract(mid, P(0, .22f * spread, 0));
                tri(prev, Vector3Add(vane, span), mid, leaf);
                tri(prev, mid, Vector3Subtract(vane, span), ColorBrightness(leaf, -.16f));
                prev = mid;
            }
        }
    }
}
static void ramp(float x, float z) {
    Vector3 nose = P(x, 1.32f, z), foot = P(x, .01f, z + 7);
    for (int s = -1; s <= 1; s += 2) {
        Vector3 top = Vector3Add(nose, P(2.94f * s, 0, 0));
        Vector3 end = Vector3Add(foot, P(2.94f * s, 0, 0));
        sheet(nose, top, end, foot, C(14345c));
        tri(top, end, P(top.x, -.15f, z), C(f64625));
        rod(top, end, .109f, .105f, SUN);
        for (int i = 0; i < 3; i++) {
            float q = .9f + i * 1.96f;
            Vector3 a = P(x, 1.37f - q * .187f, z + q);
            Vector3 b = Vector3Add(a, P(2.38f * s, -.233f, 1.25f));
            Vector3 stripe = P(0, -.102f, .55f);
            sheet(a, b, Vector3Add(b, stripe), Vector3Add(a, stripe), i == 1 ? SEA : SUN);
        }
    }
}
static void gateBuoy(float x, float z, int side, bool next) {
    // Flexible course markers fold under a direct strike, then disappear in the wake.
    float close = Clamp((3.65f - fabsf(x - lateral)) * .8f, 0, 1);
    float strike = Clamp((z + 5) / 2.5f, 0, 1);
    float hit = close * strike;
    if (mode != TITLE) {
        float dz = z + vega.distance - travel;
        float dip = Clamp((dz + 5) / 2.5f, 0, 1) * Clamp((10 - dz) / 6, 0, 1);
        hit = fmaxf(hit, dip * Clamp(3.55f - fabsf(x - vega.x), 0, 1));
    }
    float y = wave(x, z) - 6.2f * hit;
    if (y < -5.55f)
        return;
    Color c = next ? C(ff5622) : C(ffaf15);
    rod(P(x, y + .101f, z), P(x, y + .19f, z), .94f, .94f, SUN);
    rod(P(x, y - .4f, z), P(x, y + .22f, z), .86f, .77f, INK);
    rod(P(x, y + .22f, z), P(x, y + 1.3f, z), .78f, .27f, c);
    rod(P(x, y + .6f, z), P(x, y + .86f, z), .63f, .51f, WHITE);
    rod(P(x, y + 1.3f, z), P(x, y + 4.99f, z), .084f, .06f, INK);
    DrawSphereEx(P(x, y + 5, z), .161f, 5, 8, SUN);
    Vector3 prev[3] = {0};
    for (int i = 0; i <= 16; i++) {
        float t = i / 16.f;
        float a = y + 1.58f + 3.37f * t;
        float f = sinf(surf * 6 + i * .42f) * .22f;
        float w = side * (.78f + .38f * sinf(PI * t));
        Vector3 r[3] = {P(x, a, z), P(x + w * .72f, a, z + .18f + f * .57f),
                        P(x + w, a, z + .16f + f)};
        if (i) {
            sheet(prev[0], prev[1], r[1], r[0], i == 2 || i == 14 || i == 15 ? WHITE : c);
            sheet(prev[1], prev[2], r[2], r[1], i > 11 ? c : INK);
        }
        for (int k = 0; k < 3; k++)
            prev[k] = r[k];
    }
    for (int j = 0; j < 2; j++) {
        float h = y + 2.35f + .73f * j;
        Vector3 apex = P(x + side * .14f, h + .25f, z + .5f);
        rod(P(x + side * .59f, h, z + .51f), apex, .087f, .087f, WHITE);
        rod(P(x + side * .59f, h + .5f, z + .51f), apex, .087f, .087f, WHITE);
    }
}
static float deck, pitch, hullX, hullZ, lean, rollSin, rollCos;
static Vector3 boat(float x, float y, float z) {
    if (rollSin || rollCos != 1) {
        float u = x * rollCos + (y - .45f) * rollSin;
        y = (y - .45f) * rollCos - x * rollSin + .45f;
        x = u;
    }
    return P(hullX + x - .24f * lean * z, deck + y - .31f * lean * x - z * pitch,
             hullZ + z + .2f * lean * x);
}
static void hull(bool rival) {
    // Port and starboard planing hulls with a raised glass cockpit.
    static const float section[][3] = {{-2.86f, .035f, .29f},
                                       {-1.74f, .30f, .49f},
                                       {-.58f, .405f, .55f},
                                       {1.05f, .4f, .5f},
                                       {1.7f, .36f, .44f}};
    bool burning = rival ? vega.jet > 0 : turbo > 0;
    Color paint = rival ? C(00c5ad) : C(ed3216);
    Color jet = burning ? (rival ? C(ffb833) : C(2fedff)) : C(ff7b12);
    float angle = rival ? 0 : bankAngle();
    rollSin = sinf(angle);
    rollCos = cosf(angle);
    hullX = rival ? vega.x : lateral;
    hullZ = rival ? travel - vega.distance : 0;
    lean = rival ? vega.rudder : yaw;
    int flight = rival ? vega.flight : air;
    float altitude = rival ? vega.height : lift();
    float slope = flight ? 0 : altitude / 1.3f;
    deck = wave(hullX, hullZ) * (flight ? .12f : 1 - slope) + .22f + altitude;
    pitch = (wave(hullX, hullZ - 1.6f) - wave(hullX, hullZ + 1.6f)) * .17f + .023f;
    pitch = flight ? .52f * flight / FLIGHT - .24f : pitch + .17f * slope;
    for (int s = -1; s <= 1; s += 2) {
        Vector3 last[7] = {0};
        for (int i = 0; i < 5; i++) {
            float z = section[i][0], r = section[i][1], h = section[i][2],
                  x = s * (.93f - .034f * z);
            Vector3 ring[] = {boat(x, -.22f, z),
                              boat(x + s * r, .08f, z),
                              boat(x + s * r * .76f, h, z),
                              boat(x + s * r * .52f, h + .035f, z),
                              boat(x - s * r * .07f, h + .061f, z),
                              boat(x - s * r * .64f, h + .03f, z),
                              boat(x - s * r, .11f, z)};
            Color panels[] = {INK, C(132344), paint, i == 1 ? paint : MILK, paint, INK, INK};
            for (int j = 0; j < 7; j++) {
                if (i)
                    sheet(last[j], last[(j + 1) % 7], ring[(j + 1) % 7], ring[j], panels[j]);
                if (i == 4)
                    tri(ring[j], ring[(j + 1) % 7], boat(x, .14f, z), C(202b42));
            }
            for (int j = 0; j < 7; j++)
                last[j] = ring[j];
        }
        // Annular turbine lips, vanes, incandescent inner ring and center cones.
        float x = .873f * s;
        rod(boat(x, .18f, 1.56f), boat(x, .18f, 1.89f), .324f, .294f, INK);
        rod(boat(x, .18f, 1.88f), boat(x, .18f, 1.93f), .304f, .285f, C(8b9db2));
        rod(boat(x, .18f, 1.93f), boat(x, .18f, 1.95f), .254f, .254f, BLACK);
        for (int j = 0; j < 10; j++) {
            float a = .6283185f * j;
            rod(boat(x + .23f * sinf(a), .18f + .23f * cosf(a), 1.96f),
                boat(x + .14f * sinf(a + .4f), .18f + .14f * cosf(a + .4f), 1.97f), .015f, .027f,
                C(536c83));
        }
        rod(boat(x, .18f, 1.97f), boat(x, .18f, 1.98f), .161f, .159f, jet);
        rod(boat(x, .18f, 1.99f), boat(x, .18f, 2.11f), .11f, .067f, burning ? WHITE : C(2b3c51));
        if (burning)
            rod(boat(x, .18f, 2.02f), boat(x, .27f, 2.77f), .13f, .026f, Fade(SEA, .71f));
        // Outboard swept hydrofoils and rudder fins.
        sheet(boat(1.05f * s, .18f, -.87f), boat(1.59f * s, .38f, .84f),
              boat(1.51f * s, .28f, 1.25f), boat(1.06f * s, .12f, 1.42f), paint);
        sheet(boat(1.26f * s, .31f, .47f), boat(1.44f * s, 1.04f, 1.21f),
              boat(1.41f * s, 1.11f, 1.76f), boat(1.23f * s, .24f, 1.57f), INK);
        tri(boat(1.285f * s, .35f, .51f), boat(1.43f * s, .98f, 1.24f),
            boat(1.36f * s, .89f, 1.75f), paint);
        rod(boat(1.44f * s, 1.04f, 1.21f), boat(1.41f * s, 1.11f, 1.76f), .04f, .042f, SUN);
        sheet(boat(.67f * s, .5f, .87f), boat(.83f * s, .92f, 1.53f), boat(.83f * s, .92f, 1.8f),
              boat(.67f * s, .3f, 1.7f), INK);
        for (int j = 0; j < 4; j++) {
            float z = -.36f + j * .155f;
            rod(boat(.81f * s, .613f, z), boat(1.17f * s, .588f, z + .112f), .038f, .035f, INK);
        }
        sheet(boat(0, .54f, -1.53f), boat(.71f * s, .32f, -1.76f), boat(.68f * s, .27f, 1.55f),
              boat(0, .46f, 1.62f), paint);
        if (cockpit && !rival && mode != TITLE)
            continue;
        // Bubble canopy, trim and stepped engine vents.
        Vector3 rows[3] = {0};
        for (int i = 0; i < 7; i++) {
            float a = i * .523599f, z = -.59f - 1.09f * cosf(a);
            Vector3 p[3] = {boat(0, .47f + .69f * sinf(a), z),
                            boat(.37f * s * sinf(a), .48f + .53f * sinf(a), z),
                            boat(.52f * s * sinf(a), .4f, z)};
            if (i) {
                sheet(rows[0], rows[1], p[1], p[0], C(063453));
                sheet(rows[1], rows[2], p[2], p[1], C(052238));
                rod(rows[1], p[1], .024f, .026f, C(83a5bd));
                rod(rows[2], p[2], .045f, .046f, INK);
            }
            for (int k = 0; k < 3; k++)
                rows[k] = p[k];
        }
        sheet(boat(0, .71f, .21f), boat(0, .46f, 1.62f), boat(.54f * s, .27f, 1.55f),
              boat(.41f * s, .4f, .06f), INK);
    }
    if (rival) {
        rod(boat(0, .7f, .08f), boat(0, 1.53f, 1.91f), .112f, .042f, SUN);
        tri(boat(0, .53f, .28f), boat(0, .6f, 1.65f), boat(0, 1.53f, 1.91f), paint);
        for (int side = -1; side <= 1; side += 2)
            rod(boat(.17f * side, .93f, .94f), boat(1.21f * side, 1.16f, 1.75f), .075f, .122f, SUN);
        return;
    }
    for (int i = 0; i < 5; i++) {
        float y = .704f - .046f * i, z = .42f + .202f * i;
        rod(boat(-.36f, y, z), boat(.36f, y, z), .05f, .05f, C(1d3748));
    }
    sheet(boat(-1.28f, .97f, 1.48f), boat(1.28f, .97f, 1.48f), boat(1.28f, .99f, 1.86f),
          boat(-1.28f, .99f, 1.86f), INK);
    sheet(boat(-1.28f, .99f, 1.86f), boat(1.28f, .99f, 1.86f), boat(1.28f, .85f, 1.86f),
          boat(-1.28f, .85f, 1.86f), paint);
    rod(boat(-.42f, .92f, 1.89f), boat(.42f, .92f, 1.89f), .027f, .027f, jet);
}
// Emit wind-swept droplets on ballistic arcs. Refresh the velocity and size
// independently when each particle is recycled.
static void roosterTail(bool rival) {
    if (rival ? vega.flight : air)
        return;
    float burst = rival ? 0 : splash / (float)SPLASH;
    float power = .68f + (rival ? vega.velocity : speed) * .015f + burst * 1.7f;
    for (int i = rival ? 540 : 0; i < (rival ? 834 : 540); i++) {
        float phase = surf * (2.8f + 2.5f * rnd(i + 81)) + rnd(19 * i);
        int key = 71 * i + (int)phase * 997;
        float t = phase - floorf(phase), side = i % 2 ? 1 : -1;
        float arc = 4 * t * (1 - t), lift = rnd(key + 7);
        float x = hullX + side * (1.16f + t * (.39f + 2.23f * rnd(key + 3)) * power) -
                  lean * (.65f + 1.3f * t) * t;
        float y = .16f + arc * (.07f + lift * lift * power * (.95f - .35f * lean * side));
        float z = hullZ - .56f + t * (3.1f + 2.03f * rnd(key + 13));
        float r = (.007f + .031f * rnd(key + 8)) * power;
        Vector3 p = P(x, y, z);
        Vector3 streak = P(side * r * 1.65f, r * (1 - 2 * t) * 2.6f, 4 * r);
        tri(p, Vector3Add(p, P(r * .8f, r, 0)), Vector3Add(p, streak),
            Fade(i % 4 ? WHITE : SEA, .87f * (1 - t * t)));
    }
}
static void skyBirds(void) {
    for (int i = 0; i < 11; i++) {
        float f = surf * (1 + rnd(i + 4)) + 27 * rnd(43 + i);
        Vector3 p =
            P(27 * sinf(.16f * f), 6 + 6 * rnd(i + 31) + sinf(.48f * f), -21 - 33 * rnd(i + 62));
        for (int s = -1; s <= 1; s += 2) {
            Vector3 elbow = Vector3Add(p, P(.35f * s, .14f, 0));
            Vector3 tail = Vector3Add(p, P(0, .02f, .32f));
            Vector3 tip = Vector3Add(p, P(.84f * s, .12f + .32f * sinf(f * 3.43f), .24f));
            tri(p, elbow, tail, C(59485a));
            tri(elbow, tip, tail, C(59485a));
        }
    }
}
// A school escorts the boat into the Narrows. The jumps are scheduled by
// distance along the course so pausing, braking and boosting stay in sync.
static void dolphin(float phase, float x) {
    Vector3 spine[8];
    static const float radius[] = {.038f, .102f, .218f, .25f, .218f, .158f, .083f, .036f};
    for (int i = 0; i < 8; i++) {
        float t = phase - .045f * i;
        spine[i] = P(x + (t - .5f) * 5, 2.21f - 17 * (t - .5f) * (t - .5f), -6 + .39f * i);
        if (i)
            rod(spine[i - 1], spine[i], radius[i - 1], radius[i], C(435a79));
    }
    tri(spine[3], Vector3Add(spine[3], P(0, .6f, .32f)), spine[5], C(26364d));
    for (int j = -1; j <= 1; j += 2) {
        tri(spine[7], Vector3Add(spine[7], P(j * .42f, 0, .18f)), spine[6], C(354866));
        tri(spine[3], Vector3Add(spine[3], P(j * .45f, -.26f, .23f)), spine[4], C(26364d));
    }
}
static void landmarks(void) {
    if (travel > 96 && travel < 167)
        for (int j = 0; j < 5; j++) {
            float t = (travel - 101 - 6 * j) / 26;
            if (t > 0 && t < 1.4f)
                dolphin(t, (j % 2 ? 1 : -1) * (5 + j));
        }
    // The stone arch marks a turn into the cliff section.
    float z = travel - 303;
    if (z > -123 && z < 13) {
        for (int s = -1; s <= 1; s += 2) {
            Vector3 last = P(s * 23, -2, z);
            for (int i = 1; i <= 12; i++) {
                float a = PI * i / 24.f;
                Vector3 tip = P(s * 23 * cosf(a), 16 * sinf(a), z + 2 * rnd(36 + i * s));
                rod(last, tip, 4.3f, 3.8f + .6f * sin(i), C(64596b));
                if (i > 4)
                    rod(Vector3Add(tip, P(0, 3, 0)), Vector3Add(tip, P(0, 5 + rnd(i + 93) * 2, 0)),
                        3.05f, 2.16f, C(448235));
                last = tip;
            }
        }
    }
    for (int j = 0; j < 4; j++) {
        int s = j % 2 ? -1 : 1;
        z = travel - (346 + 49 * j + j * j * 3);
        if (z < -120 || z > 14)
            continue;
        float h = 14 + 12 * rnd(64 + j);
        rod(P(s * 25, -1, z), P(s * 27, h, z), 7.2f, 6.8f, C(555367));
        for (int k = 0; k < 17; k++) {
            float t = z - 3.8f + k * .46f;
            float a = 17.1f + rnd(j * 18 + k);
            sheet(P(s * a, -1, t), P(s * a, -1, t + .52f), P(s * 20.6f, h, t + .52f),
                  P(s * 20.6f, h, t), C(00ff00));
            float mist = .6f + 1.4f * rnd(k * 14 + j);
            DrawSphereEx(P(s * a, .36f + .37f * sinf(surf * 7 + k), t), mist, 4, 7,
                         Fade(WHITE, .65f));
        }
    }
    z = travel - marker(23);
    if (z > -125 && z < 8) {
        for (int s = -1; s <= 1; s += 2)
            rod(P(s * 16, -1, z), P(s * 16, 10, z), .64f, .64f, INK);
        for (int j = -16; j < 16; j++)
            for (int k = 0; k < 3; k++)
                DrawCube(P(j + .5f, 7.5f + k, z), 1, 1, .19f, (k + j) % 2 ? INK : WHITE);
    }
}
#include "hydro/helm.h"
static void render(void) {
    static Shader sh;
    if (!sh.id)
        sh = LoadShader("regatta.vs", "regatta.fs");
    if (mode == TITLE)
        surf = age / 60.f;
    Camera3D cam = {P(lateral, 3.15f + .13f * wave(lateral, 0), 6.75f), P(lateral, .24f, -6.3f),
                    P(0, 1, 0), 57 + speed * .16f, CAMERA_PERSPECTIVE};
    float height = lift(), shock = splash / (float)SPLASH;
    cam.position.y += height * .78f - .23f * shock * sinf(shock * 12);
    cam.target.y += height * .73f;
    cam.position.z += height * .46f;
    cam.up.x = yaw * (.051f + height * .023f);
    cam.fovy += (turbo ? 5 : 0) + 2 * shock;
    if (mode == TITLE) {
        float pan = -3.5f + .68f * sinf(surf * .5f);
        cam.position = P(pan, 2.65f, 5.95f);
        cam.target = P(-.29f, -.51f, -4.1f);
    }
    bool helmView = cockpit && mode != TITLE;
    if (helmView) {
        float bounce = height + .66f * wave(lateral, 0) * (air ? .12f : 1 - climb());
        cam.position = P(lateral, 1.45f + bounce - .12f * shock, -.28f);
        cam.target = P(lateral + yaw * 1.4f, .7f + bounce * .58f + climb() * .83f, -11);
        cam.position.x += .78f * sinf(bankAngle());
        cam.position.y += .78f * (cosf(bankAngle()) - 1);
        float bank = bankAngle() + yaw * .175f;
        cam.up = P(sinf(bank), cosf(bank), 0);
        cam.fovy = 73 + speed * .16f + (turbo ? 5 : 0);
    }
    Vector4 values = {travel, surf, yaw, lateral};
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(sh);
    Vector4 wash = {height, shock, landingX, travel - landingZ};
    Vector4 opponentData = {vega.x, travel - vega.distance, vega.height, mode != TITLE};
    SetShaderValue(sh, GetShaderLocation(sh, "pilot"), &opponentData, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "wash"), &wash, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "race"), &values, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    sheet(P(-278, -192, -160), P(278, -192, -160), P(278, 192, -160), P(-278, 192, -160),
          C(0000ff));
    for (int i = (int)(travel / 11); i <= (int)(travel / 11) + 10; i++) {
        shore(i + 1, (i % 2 ? -1 : 1) * (29 + 13 * rnd(i + 74)), travel + 10 - i * 11);
    }
    landmarks();
    skyBirds();
    for (int i = gates; i < 24 && i < gates + 3; i++)
        if (rampGate(i))
            ramp(lane(i), travel - marker(i));
    for (int i = gates > 0 ? gates - 1 : 0; i < 24 && i < gates + 3; i++)
        for (int j = -1; j <= 1; j += 2)
            gateBuoy(lane(i) + width() * j, travel - marker(i), j, i == gates);
    for (float z = 6; z > -122;) {
        float d = 6 - z, b = z - .34f - .038f * d, span = 10 + 1.18f * (6 - b);
        for (int i = -23; i < 23; i++) {
            float x = lateral + span * i / 23, next = x + span / 23;
            float u = lateral + (10 + 1.18f * d) * i / 23,
                  v = lateral + (10 + 1.18f * d) * (i + 1) / 23;
            Vector3 a = P(u, 0, z), c = P(next, 0, b);
            DrawTriangle3D(a, P(v, 0, z), c, C(ff00ff));
            DrawTriangle3D(a, c, P(x, 0, b), C(ff00ff));
        }
        z = b;
    }
    if (mode != TITLE && vega.distance - travel < 105 && vega.distance > travel - 6) {
        hull(true);
        if (vega.distance - travel < 40)
            roosterTail(true);
    }
    hull(false);
    roosterTail(false);
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (hideHud())
        return;
    pill(20, 16, 162, 36, Fade(INK, .82f));
    text(TextFormat("GATE   %02d / 24", gates), 101, 24, 18, MILK);
    pill(627, 16, 152, 36, Fade(INK, .82f));
    text(TextFormat("%05.2f  S", left), 703, 23, 20, left < 5 ? ROSE : WHITE);
    if (helmView)
        helm();
    else {
        pill(300, 400, 200, 32, INK);
        pill(307, 422, 186 * charge / 100, 5, SUN);
        text(TextFormat("%03d KM/H    %06d", (int)(speed * 3.6f), score), 400, 403, 14, WHITE);
    }
    float gap = vega.distance - travel;
    pill(20, 56, 162, 31, Fade(INK, .86f));
    text(TextFormat(gap > 0 ? "TRAIL  %.1f M" : "LEAD  %.1f M", fabsf(gap)),
         101, 64, 15, gap > 0 ? SUN : SEA);
    if (tow || sling) {
        pill(20, 91, 162, 36, Fade(INK, .89f));
        text(sling ? "SLINGSHOT +350" : tow == 30 ? "PULL OUT" : "DRAFTING", 101, 98, 14, SEA);
        pill(28, 118, 146 * (sling ? sling / 55.f : tow / 30.f), 4, SUN);
    }
    if (tick < 250 && !helmView) {
        pill(628, 56, 151, 32, Fade(INK, .82f));
        wcHint(703, 72, 21, WC_NORTH, "", "Cockpit");
    }
    if (air) {
        pill(294, 16, 212, 52, Fade(INK, .9f));
        if (!rollSide && air > ROLL_FRAMES) {
            pill(321, 73, 158, 32, Fade(INK, .87f));
            wcHint(400, 89, 22, WC_WEST, "", "Roll");
        }
        if (clean)
            text(clean > 0 ? "LOCKED" : "TOO EARLY", 400, 22, 18, clean > 0 ? SEA : SUN);
        else if (rolling)
            text("FINISH THE ROLL", 400, 24, 16, SUN);
        else
            wcHint(400, 33, 25, WC_SOUTH, "", air <= LANDING_WINDOW ? "LAND NOW" : "LAND IN GREEN");
        pill(306, 51, 188, 8, C(495075));
        int window = rolling ? (int)fminf(LANDING_WINDOW, air - rolling) : LANDING_WINDOW;
        pill(494 - 188 * window / FLIGHT, 51, 188 * window / FLIGHT, 8, SEA);
        pill(304 + 188 * (FLIGHT - air) / FLIGHT, 47, 5, 16, WHITE);
    } else if (splash) {
        pill(298, 17, 204, 33, INK);
        text(clean > 0   ? rollSide ? "ROLL +1450" : "PERFECT +600"
             : clean < 0 ? "ROUGH LANDING"
                         : "SPLASH +125",
             400, 22, 18, clean > 0 ? SEA : SUN);
    } else if (note) {
        pill(312, 58, 176, 33, Fade(INK, .86f));
        text(chain ? TextFormat("STREAK  x%d", chain) : "MISSED", 400, 62, 22, chain ? SUN : WHITE);
    }
    if (!splash && !air && (gates == 8 || gates == 16))
        text(gates == 8 ? "THE  NARROWS" : "GOLDEN  MILE", 400, 23, 20, INK);
    if (gates < 24 && !rolling) {
        Vector2 p = GetWorldToScreenEx(P(lane(gates), 2.6f, travel - marker(gates)), cam, 800, 450);
        if (helmView && marker(gates) - travel < 4) {
            p.x = 400 + 69 * (lane(gates) - lateral);
            p.y = 231;
        }
        if (air && !helmView)
            p.y = fminf(p.y, 131);
        p.x = Clamp(p.x, 19, 781);
        p.y = Clamp(p.y, 99, 248);
        DrawCircleV(p, 12, INK);
        line(V(p.x - 6, p.y - 2), V(p.x, p.y + 4), 3, SUN);
        line(V(p.x, p.y + 4), V(p.x + 6, p.y - 2), 3, SUN);
    }
}
