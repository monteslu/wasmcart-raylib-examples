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
    // The lit recesses differ in width, setback, and tint.
    trimBox(s, 0, 2.24f, .15f, 39.5f, 4.36f, .46f, shade);
    trimBox(s, 0, 4.32f, .37f, 39.7f, .18f, .27f, tube);
    for (int j = 0; j < 4; j++) {
        float u = -15 + 10 * j;
        if (seed(key + 81 * j) < .19f) {
            trimBox(s, u, 1.79f, .51f, 8.8f, 2.96f, .19f, alloy);
            continue;
        }
        Color glass = seed(key * 3 + j) > .45f ? C(093745) : C(4d2041);
        trimBox(s, u, 1.71f, .43f, 9.46f, 2.79f, .11f, glass);
        trimBox(s, u, 2.89f, .52f, 7.4f + seed(key + j), .12f, .14f, lit(j % 2 ? light : c));
        trimBox(s, u, 1.13f, .54f, 7.82f, .64f, .2f, alloy);
        if (!close)
            continue;
        trimBox(s, u, 1.14f, .65f, 7.86f, .07f, .1f, lit(light));
        trimBox(s, u + 2.42f, 1.7f, .58f, .12f, 2.8f, .16f, shade);
        for (int i = 0; i < 3; i++) {
            float h = .35f + .48f * seed(key + j * 31 + i);
            trimBox(s, u - 2.62f + i * .58f, 1.48f + h * .5f, .58f, .4f, h, .17f,
                    i == 1 ? C(f8b573)
                    : i    ? C(874384)
                           : C(358492));
        }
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
static void walker(ShopSide s, int k, float t, bool umbrella, bool detail) {
    float velocity = 1.04f + .61f * seed(k + 75);
    float f = fmodf(seed(k) * 74 + t * velocity, 74);
    float u = 18.5f - fabsf(f - 37), travel = f < 37 ? 1 : -1;
    float d = 1.49f + .76f * seed(k + 14);
    float height = .94f + .18f * seed(k + 21), step = t * velocity * 4.87f + k;
    float hip = .13f + height * (.79f + .048f * fabsf(sinf(step)));
    Color coat = shopNeon(k + 169), denim = C(20253a),
          skin = seed(k + 21) > .5f ? C(c78161) : C(82525a);
    Vector3 waist = pavement(s, u, hip, d);
    DrawCylinderEx(waist, pavement(s, u + .071f * travel, hip + .54f * height, d), .154f, .225f, 6,
                   coat);
    DrawSphereEx(pavement(s, u + .07f * travel, hip + .76f * height, d), .164f, 4, 6, skin);
    if (detail)
        DrawSphereEx(pavement(s, u + .035f * travel, hip + .82f * height, d), .164f, 4, 6, denim);
    for (int i = -1; i <= 1; i += 2) {
        float swing = i * travel * cosf(step), h = .19f + .13f * fmaxf(0, i * sinf(step));
        Vector3 toe = pavement(s, u + .32f * swing, h, d + .087f * i);
        Vector3 knee = pavement(s, u + .13f * swing + .091f * travel, hip - .32f, d + .1f * i);
        if (detail) {
            DrawCylinderEx(waist, knee, .11f, .087f, 5, denim);
            DrawCylinderEx(knee, toe, .087f, .062f, 5, denim);
            DrawCylinderEx(toe, Vector3Add(toe, P(.15f * travel * s.nz, 0, -.15f * travel * s.nx)),
                           .074f, .059f, 5, MILK);
        } else
            DrawCylinderEx(waist, toe, .092f, .067f, 5, denim);
        DrawCylinderEx(pavement(s, u, hip + .45f * height, d + .19f * i),
                       pavement(s, u - .23f * swing, hip, d + .24f * i), .086f, .052f, 5, coat);
    }
    if (umbrella) {
        Vector3 p = pavement(s, u + .24f * travel, hip + 1.07f * height, d);
        DrawCylinderEx(pavement(s, u + .24f * travel, hip, d), p, .021f, .021f, 4, denim);
        DrawCylinderEx(p, Vector3Add(p, P(0, .21f, 0)), .69f, .19f, 8, shopNeon(k + 34));
    }
}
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
        if (range < 47 || stand)
            streetSeats(side, k);
        if (range < 66) {
            walker(side, k, t, seed(k + 29) > .46f, detailed);
            if (range < 46)
                walker(side, k + 477, t, false, false);
        }
    }
}
