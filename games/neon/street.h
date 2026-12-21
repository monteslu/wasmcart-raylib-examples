#pragma once

// u is distance along a storefront, d is distance from its wall toward the
// street. The same local coordinates work when approaching an intersection
// from any direction.
typedef struct {
    float x, z, nx, nz;
} ShopSide;
static Vector3 pavement(ShopSide s, float u, float h, float d) {
    return P(s.x + s.nz * u + s.nx * d, h, s.z - s.nx * u + s.nz * d);
}
static void trimBox(ShopSide s, float u, float h, float d, float w, float height, float depth,
                    Color c) {
    DrawCube(pavement(s, u, h, d), s.nx ? depth : w, height, s.nx ? w : depth, c);
}
// Tube paths in a four-by-six grid. A space starts a separate stroke.
static void shopName(ShopSide side, const char *word, float u, float y, float d, Color light) {
    static const char *path[] = {"062046 1444",    "060040434606 0343", "40000646",
                                 "06003041453606", "40000646 0333",     "400006 0333",
                                 "400006464323",   "0006 0343 4046",    "0040 2026 0646",
                                 "0040460604",     "0006 400346",       "000646",
                                 "0600234046",     "06004640",          "100105163645413010",
                                 "0600404303",     "0006464000 2446",   "0600404303 2346",
                                 "400003434606",   "0040 2026",         "00064640",
                                 "002640",         "0006234640",        "0046 0640",
                                 "002340 2326",    "00400646"};
    int n = 0;
    while (word[n])
        n++;
    for (int j = 0; j < n; j++) {
        const char *g = path[word[j] - 'A'];
        Vector3 prev = {0};
        bool start = true;
        while (*g) {
            if (*g == ' ') {
                start = true;
                g++;
                continue;
            }
            Vector3 point = pavement(side, u + (j - (n - 1) * .5f) * 1.31f + .21f * (g[0] - '2'),
                                     y + .22f * ('3' - g[1]), d);
            if (!start)
                lamp(prev, point, .059f, light);
            prev = point;
            start = false;
            g += 2;
        }
    }
}
static Color shopNeon(int k) {
    Color colors[] = {C(ff339e), C(2ed5ff), C(ff5837), C(a378ff), C(16ffae), C(ffaf52)};
    return colors[(int)(seed(k + 24) * 6)];
}
#include "arcades.h"
#include "transit.h"
static void storefront(ShopSide s, int key, float time, bool close, bool deco) {
    static const char *names[] = {
        "JADE",  "WAVE",   "LUX",  "BASS", "JET",   "RAMEN", "VINYL", "PEARL", "TAXI",
        "PORT",  "ARCADE", "POP",  "NOVA", "ECHO",  "BAY",   "TIDE",  "QUAY",  "HIFI",
        "PULSE", "MOTO",   "GLOW", "CUBE", "OASIS", "INK",   "BOAT",  "DUET",  "PIER",
        "ATLAS", "BEAT",   "CAFE", "ROXY", "KITE",  "DISCO", "NIGHT", "KARA",  "SURF"};
    Color alloy = C(202132), shade = C(141326), c = deco ? C(ff3297) : shopNeon(key);
    Color tube = lit(c), light = deco ? C(ffb346) : shopNeon(key + 171);
    float sign = 6 + seed(key + 38) * 6;
    if (seed(key + 257) > .5f)
        sign = -sign;
    if (deco && s.nz > 0)
        sign = 13.7f;
    bool canopy = seed(key + 141) > .5f;
    if (close || deco) {
        const char *signs[] = {"BAR", "KTV", "EAT", "JAZZ", "CAFE", "HOTEL", "PIER",
                               "FM",  "GYM", "WOK", "BEER", "SPA",  "DYE",   "DIVE"};
        if (deco && s.nx > 0)
            blade(s, key, -16.6f, time, "LUNA");
        else if (key % 4)
            blade(s, key, sign > 0 ? -16.1f : 16.1f, time, signs[key % 14]);
    }
    // The lit recesses differ in width, setback, and tint.
    trimBox(s, 0, 2.24f, .15f, 39.5f, 4.36f, .46f, shade);
    trimBox(s, 0, 4.32f, .37f, 39.7f, .18f, .27f, tube);
    for (int j = 0; j < 4; j++) {
        float u = -15 + 10 * j;
        int id = key * 31 + j * 29 + 47;
        trimBox(s, u, 1.71f, .43f, 9.46f, 2.79f, .11f, displayGlass(id));
        trimBox(s, u, 3.03f, .54f, 9.24f, .09f, .18f, lit(j % 2 ? light : c));
        trimBox(s, u - 4.74f, 1.84f, .51f, .34f, 3.64f, .53f, alloy);
        if (close)
            displays(s, id, u, time);
    }
    trimBox(s, sign, 3.67f, .79f, 10, 1.85f, .54f, alloy);
    trimBox(s, sign, 4.63f, .84f, 10.1f, .14f, .6f, tube);
    if (close)
        shopName(s, deco && s.nz > 0 ? "LUNA" : names[key % 36], sign, 3.68f, 1.12f, light);
    // A projecting roof covers the second storefront. Some are glass with
    // exposed tubular edges, others are sloped canvas with brass brackets.
    float other = -sign;
    if (canopy) {
        quad(pavement(s, other - 5.6f, 4.15f, .5f), pavement(s, other + 5.6f, 4.15f, .5f),
             pavement(s, other + 5.6f, 3.09f, 2.23f), pavement(s, other - 5.6f, 3.09f, 2.23f), c);
        trimBox(s, other, 2.93f, 2.23f, 11.2f, .36f, .1f, tube);
    } else {
        trimBox(s, other, 3.51f, 1.25f, 12, .29f, 2, shade);
        trimBox(s, other, 3.48f, 2.29f, 12.15f, .09f, .1f, tube);
    }
    if (!close)
        return;
    if (seed(key + 311) > .48f) {
        for (int i = -1; i <= 1; i++) {
            float u = other + 2.32f * i, y = 2.47f + .19f * sinf(2 * time + key + i);
            Vector3 p = pavement(s, u, y, 1.86f);
            DrawCylinderEx(p, pavement(s, u, 3.49f, 1.86f), .039f, .039f, 4, alloy);
            DrawSphereEx(p, .31f, 5, 7, lit(i ? light : c));
        }
    } else
        for (int i = -1; i <= 1; i += 2) {
            trimBox(s, other + 5.4f * i, 1.71f, 2.19f, .19f, 3.24f, .18f, alloy);
            trimBox(s, other + 5.4f * i, 1.97f, 2.3f, .055f, 1.91f, .061f, tube);
        }
    if (deco)
        for (int i = -2; i <= 2; i++) {
            trimBox(s, i * 9.6f, 2.24f, .68f, .71f, 4.44f, .53f, alloy);
            trimBox(s, i * 9.6f, 2.37f, .96f, .14f, 3.93f, .12f, lit(light));
            trimBox(s, i * 9.6f, 4.34f, .79f, 1.16f, .26f, .74f, tube);
        }
}
// The soles follow alternating stance and swing arcs. A slight shoulder dip
// keeps people from appearing to slide rigidly along the curb.
static void streetSeats(ShopSide s, int k) {
    float x = seed(k + 15) < .5f ? -16 : 16;
    Color c = shopNeon(k), metal = C(28354b);
    if (seed(k + 14) > .56f) {
        // Elevated route panel above a shelter.
        trimBox(s, x, 1.62f, .42f, 4.8f, 3, .14f, metal);
        trimBox(s, x, 3.08f, 1.24f, 5.2f, .18f, 2.28f, lit(c));
        trimBox(s, x, .71f, .79f, 4, .21f, .61f, C(8c4b45));
        for (int sign = -1; sign <= 1; sign += 2)
            trimBox(s, x + 2.1f * sign, 1.62f, .79f, .21f, 2.98f, .52f, metal);
    } else {
        trimBox(s, x, 1.27f, .78f, 1.3f, 2.27f, .63f, metal);
        trimBox(s, x, 1.65f, 1.13f, 1.05f, 1.13f, .1f, lit(c));
        trimBox(s, x, .89f, 1.13f, .84f, .14f, .11f, C(101125));
        trimBox(s, x, 2.33f, 1.11f, 1.3f, .11f, .13f, lit(SUN));
    }
}
static void street(int ix, int iz, float t) {
    float x = (ix + .5f) * 64, z = (iz + .5f) * 64;
    Vector2 look = facing(chase);
    bool deco = ix == 2 && iz == 1;
    bool stand = (ix == -2 && iz == -2) || (ix == -2 && iz == 1);
    for (int i = 0; i < 4; i++) {
        float nx = i == 0 ? 1 : i == 1 ? -1 : 0, nz = i == 2 ? 1 : i == 3 ? -1 : 0;
        ShopSide side = {x + nx * 20, z + nz * 20, nx, nz};
        Vector2 v = V(side.x - driver.x, side.z - driver.y);
        if (v.x * nx + v.y * nz > 1 || Vector2DotProduct(v, look) < -24)
            continue;
        float range = Vector2Length(v);
        int k = (ix + 3) * 6 + iz + 3 + i * 79;
        bool detailed = range < 52;
        if (!stand)
            storefront(side, k, t, detailed, deco);
        if (!stand && !deco && range < 76)
            loft(side, k, t, range);
        if (range < 65)
            laneDetails(side, k, t, range < 41);
        if (range < 47 || stand)
            streetSeats(side, k);
    }
}

// The boardwalk sits on the seaward side of the collision boundary.
// Separate kiosks preserve the sightline across the bay to the wheel.
static void promenade(float t) {
    nightMarket(t);
    towers(t);
    if (driver.x < 114)
        return;
    const int sites[] = {113, 88, 38, -24, -61, -114, -172};
    const char *names[] = {"SUSHI", "PIER", "GRILL", "SAIL", "BAIT", "CLUB", "COVE"};
    for (int i = 0; i < 7; i++) {
        float z = sites[i], d = Vector2Distance(driver, V(204, z));
        if (d > 93)
            continue;
        ShopSide s = {205.5f, z, -1, 0};
        Color alloy = C(283450), edge = lit(shopNeon(i * 19 + 77));
        float span = 5.1f + seed(i + 67) * 2.5f;
        trimBox(s, 0, .06f, -1, span * 2 + 2, .21f, 6.9f, C(724747));
        trimBox(s, 0, 1.6f, -1.77f, span * 2, 3, 1.63f, alloy);
        trimBox(s, 0, 1.65f, -.84f, span * 2 - .3f, 2.88f, .18f, displayGlass(21 * i + 19));
        trimBox(s, 0, .81f, .77f, 2 * span, 1.46f, .82f, C(4c344a));
        trimBox(s, 0, 1.52f, .77f, 2 * span, .09f, 1.41f, lit(C(ffb667)));
        trimBox(s, 0, 3.25f, .14f, 2 * span + 1, .26f, 4.2f, C(352034));
        trimBox(s, 0, 3.22f, 2.28f, 2 * span + 1.1f, .16f, .27f, edge);
        trimBox(s, 0, 4.41f, .57f, 9.01f, 2.26f, .34f, alloy);
        for (int j = -1; j <= 1; j += 2)
            trimBox(s, j * span, 1.76f, 1.4f, .17f, 3.4f, .26f, edge);
        if (d < 63) {
            shopName(s, names[i], 0, 4.46f, .81f, i % 2 ? SEA : SUN);
            curbLamp(s, -span - 1.56f, 813 + i);
            if (i % 2 == 0)
                blade(s, 108 + i, span - .6f, t, i == 0 ? "BAR" : "ICE");
            if (i % 3 == 1) {
                trimBox(s, -2.71f, 2.36f, 1.64f, 3.35f, 1.5f, .17f, alloy);
                for (int a = 0; a < 4; a++)
                    trimBox(s, -2.83f, 2.9f - a * .32f, 1.78f, 2.66f - .45f * seed(i * 144 + a),
                            .11f, .11f, a % 2 ? lit(MILK) : edge);
            } else {
                for (int j = -4; j <= 4; j++) {
                    float x = j * 1.06f;
                    if (abs(j) < 2)
                        continue;
                    float h = 2.5f + .2f * seed(834 * i + 19 * j + 23);
                    strut(s, x, h, 1.73f, x, 3.26f, 1.73f, .027f, alloy);
                    DrawSphereEx(pavement(s, x, h, 1.73f), .224f, 5, 7,
                                 lit(j % 3 ? C(ff5f33) : SUN));
                    trimBox(s, x, 1.71f, .88f, .28f, .35f, .29f, j % 2 ? C(b87651) : MILK);
                }
            }
            if (d < 41) {
                // Counter attendants shift their weight and work the serving hatch.
                float a = t * 2.24f + i;
                float u = .47f * sinf(a * .64f);
                Color coat = i % 2 ? C(286680) : MILK, skin = C(ba7d62);
                strut(s, u, 1.12f, -.13f, u, 1.95f, -.04f, .27f, coat);
                DrawSphereEx(pavement(s, u, 2.15f, -.058f), .196f, 5, 8, skin);
                strut(s, u, 2.21f, -.074f, u, 2.36f, -.074f, .21f, C(211527));
                strut(s, u, 2.22f, -.074f, u, 2.29f, -.074f, .22f, ROSE);
                for (int j = -1; j <= 1; j += 2) {
                    trimBox(s, u + j * .079f, 2.14f, .13f, .047f, .032f, .035f, INK);
                    float h = 1.64f + .21f * (.5f + j * .5f * cosf(a * 2.66f));
                    strut(s, u + j * .16f, 1.92f, 0, u + j * .36f, h, .45f, .096f, coat);
                    DrawSphereEx(pavement(s, u + j * .36f, h, .45f), .094f, 4, 5, skin);
                    trimBox(s, u + j * .46f, 1.61f, .83f, .64f, .083f, .36f, C(77312a));
                    for (int m = 0; m < 3; m++) {
                        float x = u + j * .46f + (m - 1) * .19f;
                        trimBox(s, x, 1.69f, .83f, .17f, .089f, .14f, MILK);
                        trimBox(s, x, 1.76f, .83f, .18f, .052f, .19f, m ? C(ff6755) : C(ffba58));
                    }
                }
            }
        }
    }
    if (driver.y > 48) {
        // Suspended lane signals along the first approach to the promenade.
        ShopSide s = {180, 96, 1, 0};
        for (int j = -1; j <= 1; j += 2) {
            float z = j == 1 ? 119 : 74;
            strut(s, 96 - z, 0, 2.51f, 96 - z, 7.81f, 2.51f, .138f, C(25354c));
            strut(s, 96 - z, 7.8f, 2.51f, 96 - z, 7.8f, 11.11f, .124f, C(25354c));
            for (int i = 0; i < 2; i++) {
                float x = 185.19f + i * 4.94f;
                DrawCube(P(x, 7.29f, z), 2.43f, .85f, .53f, C(18142b));
                for (int m = -1; m <= 1; m++) {
                    Color c = m == 1 ? lit(SEA) : m ? C(7a2141) : C(92663d);
                    DrawSphereEx(P(x + .71f * m, 7.29f, z + .24f), .27f, 5, 7, c);
                }
            }
        }
    }
}
