#pragma once
static Color displayGlass(int k) { return (Color){1 + k % 240, 0, 95, 255}; }
static void strut(ShopSide s, float u, float y, float d, float a, float b, float z, float w,
                  Color c) {
    DrawCylinderEx(pavement(s, u, y, d), pavement(s, a, b, z), w, w, 5, c);
}
// A projecting blade faces along traffic. Characters read from top to bottom on both sides.
static void blade(ShopSide s, int k, float u, float t, const char *word) {
    int n = 0;
    while (word[n])
        n++;
    float bottom = 4.45f + seed(k) * 1.2f, h = 1.79f * n + .7f;
    trimBox(s, u, bottom + h * .46f + 1.6f, .04f, .26f, h + .65f, .34f, C(332a48));
    strut(s, u, 3.67f, .07f, u, bottom + .55f, 1.49f, .094f, C(363450));
    Color neon = shopNeon(k + 3), rim = lit(shopNeon(k + 55));
    trimBox(s, u, bottom + h * .5f, 1.74f, .42f, h, 1.97f, C(1d142d));
    for (int j = -1; j <= 1; j += 2) {
        trimBox(s, u, bottom + h * .5f, 1.74f + j * .93f, .49f, h, .086f, rim);
        trimBox(s, u, bottom + h * (.5f + j * .5f), 1.74f, .49f, .11f, 1.97f, rim);
        trimBox(s, u, bottom + h * (.5f + j * .34f), -.04f, .23f, .19f, 2.61f, C(242237));
        Vector3 p = pavement(s, u + j * .258f, 0, 1.74f);
        ShopSide face = {p.x, p.z, j * s.nz, -j * s.nx};
        for (int i = 0; i < n; i++) {
            char glyph[2] = {word[i], 0};
            shopName(face, glyph, 0, bottom + h - 1.22f - i * 1.79f, 0,
                     (int)(t * 3 + k) % (n + 4) == i ? MILK : neon);
        }
    }
}
// Arcade cabinets, noodle bars, fashion rails, and music shops.
static void displays(ShopSide s, int k, float u, float t) {
    Color dark = C(181e30), metal = C(728598), light = lit(shopNeon(k + 30));
    float direction = seed(k) > .5f ? 1 : -1;
    float door = u + direction * 3.08f;
    trimBox(s, door, 1.55f, .65f, 1.91f, 2.86f, .12f, dark);
    trimBox(s, door, 1.62f, .74f, 1.64f, 2.41f, .07f, displayGlass(k + 91));
    trimBox(s, door + direction * .61f, 1.4f, .84f, .065f, .78f, .1f, metal);
    trimBox(s, door, 2.39f, .82f, .93f, .37f, .07f, dark);
    trimBox(s, door, 2.39f, .88f, .71f, .12f, .04f, light);
    u -= direction * .98f;
    trimBox(s, u, 2.85f, .79f, 5.7f, .11f, .51f, lit(C(ffbc8a)));
    trimBox(s, u, .54f, .77f, 5.9f, .81f, .65f, dark);
    for (int j = -1; j <= 1; j += 2)
        trimBox(s, u + j * 2.86f, 1.64f, .84f, .1f, 2.85f, .38f, metal);
    int shop = (int)(seed(k + 1939) * 4);
    if (shop == 0) {
        for (int j = -2; j <= 2; j++) {
            float a = u + 1.05f * j;
            trimBox(s, a, 1.41f, .75f, .91f, 1.86f, .49f, C(272342));
            trimBox(s, a, 1.84f, 1.02f, .79f, .63f, .06f, displayGlass(k + 101 + j));
            trimBox(s, a, 1.38f, 1.02f, .93f, .11f, .45f, metal);
            trimBox(s, a, 2.31f, 1.04f, .87f, .14f, .05f, lit(shopNeon(k + 71 * j)));
            trimBox(s, a + .18f, 1.52f, 1.18f, .065f, .16f, .08f, ROSE);
        }
    } else if (shop == 1) {
        for (int j = 0; j < 2; j++) {
            trimBox(s, u, 1.02f + j * .63f, .78f, 5.62f, .087f, .69f, metal);
            for (int i = 0; i < 11; i++) {
                unsigned id = k * 139 + 17 * j + 5 * i;
                float x = u - 2.44f + i * .49f, y = 1.12f + j * .63f, h = .21f + seed(id) * .26f;
                trimBox(s, x, y + h * .5f, .8f, .24f, h, .19f, shopNeon(id % 325));
                trimBox(s, x, y + h, .81f, .11f, .18f, .13f, MILK);
            }
        }
        for (int j = -1; j < 2; j++) {
            Vector3 p = pavement(s, u + j * 1.53f, 2.49f, 1.29f);
            DrawSphereEx(p, .21f, 4, 6, lit(j ? SUN : ROSE));
        }
    } else if (shop == 2) {
        for (int j = -1; j <= 1; j++) {
            float x = u + j * 1.64f;
            trimBox(s, x, 1.48f, .85f, .31f, 1.01f, .28f, dark);
            strut(s, x, 1.58f, .84f, x, 2.22f, .84f, .28f, shopNeon(k + 103 * j));
            DrawSphereEx(pavement(s, x, 2.41f, .83f), .167f, 5, 7, C(e9c6a4));
            trimBox(s, x, 2.32f, .99f, .25f, .083f, .05f, light);
        }
    } else {
        // The amp, guitar and synth share a stage. Face the neck away from the door.
        float amp = u + direction * 2.03f, keys = u - direction * 1.52f;
        float x = u + direction * (.82f + .34f * seed(k + 9));
        trimBox(s, amp, 1.59f, .8f, 1.03f, 1.29f, .48f, C(412341));
        trimBox(s, amp, 2.11f, 1.06f, .94f, .09f, .05f, light);
        strut(s, amp, 1.53f, 1.04f, amp, 1.53f, 1.1f, .43f, dark);
        strut(s, amp, 1.53f, 1.1f, amp, 1.53f, 1.13f, .14f, metal);
        Color lacquer = shopNeon(k + 173);
        DrawSphereEx(pavement(s, x, 1.31f, .81f), .34f, 5, 9, lacquer);
        DrawSphereEx(pavement(s, x - direction * .16f, 1.61f, .81f), .245f, 5, 9, lacquer);
        float head = x - direction * (.43f + seed(k + 304) * .44f);
        strut(s, x, 1.37f, 1.14f, head, 2.58f, .84f, .074f, MILK);
        trimBox(s, head, 2.61f, .85f, .17f, .26f, .12f, lacquer);
        trimBox(s, x, 1.26f, 1.16f, .22f, .055f, .04f, dark);
        for (int sign = -1; sign <= 1; sign += 2)
            strut(s, keys + sign * .61f, .9f, .81f, keys - sign * .61f, 1.65f, .81f, .045f, metal);
        trimBox(s, keys, 1.71f, .85f, 2.03f, .21f, .53f, dark);
        trimBox(s, keys, 1.72f, 1.13f, 1.77f, .14f, .11f, MILK);
        for (int i = 0; i < 13; i++) {
            float at = keys - .77f + i * .128f;
            if (i % 7 != 2 && i % 7 != 6)
                trimBox(s, at, 1.77f, 1.2f, .067f, .109f, .04f, dark);
            float h = .09f + .42f * fabsf(sinf(t * 3 + k + i * .33f) * cosf(i * 1.12f));
            trimBox(s, at, 1.94f + h / 2, .65f, .091f, h, .06f, light);
        }
    }
}
static void curbLamp(ShopSide s, float u, int k) {
    float h = 4.92f + seed(k) * 1.46f;
    Color trim = C(2d374f), light = lit(k % 3 ? C(ffb36e) : C(90e5ff));
    trimBox(s, u, .53f, 2.68f, .38f, .9f, .38f, trim);
    trimBox(s, u, h * .5f, 2.68f, .14f, h, .14f, trim);
    trimBox(s, u, .84f, 2.68f, .41f, .09f, .41f, light);
    strut(s, u, h - .46f, 2.68f, u, h + .31f, 3.47f, .09f, trim);
    trimBox(s, u, h + .33f, 3.84f, .33f, .16f, 1.32f, trim);
    trimBox(s, u, h + .21f, 3.94f, .27f, .081f, .92f, light);
    if (k % 3) {
        trimBox(s, u, 3.36f, 2.27f, .083f, 1.73f, .79f, C(2d2352));
        trimBox(s, u, 3.36f, 2.48f, .092f, 1.73f, .13f, lit(shopNeon(k)));
        for (int i = 0; i < 3; i++)
            trimBox(s, u, 3.82f - i * .25f, 2.15f, .114f, .092f, .3f, light);
    }
}
static void laneDetails(ShopSide s, int k, float time, bool close) {
    float off = seed(k + 303) * 4 - 2;
    Color metal = C(454459);
    curbLamp(s, -11 + off, k);
    curbLamp(s, 10.5f + off, k + 37);
    trimBox(s, 0, .156f, 2.96f, 42.9f, .09f, .16f, C(87768c));
    if (!close)
        return;
    for (int j = 0; j < 3; j++) {
        float u = -13 + 13 * j + seed(k + j * 33) * 3;
        trimBox(s, u, .192f, 2.91f, 1.94f, .038f, .13f, lit(j ? SUN : SEA));
        trimBox(s, u, .19f, 2.47f, 1.72f, .07f, .44f, C(101622));
        for (int a = -3; a <= 3; a++)
            trimBox(s, u + a * .21f, .23f, 2.47f, .063f, .03f, .44f, metal);
    }
    float x = off + 2;
    if (seed(k + 77) > .51f) {
        // Sidewalk stools and a fold-out counter.
        trimBox(s, x, 1.12f, 1.01f, 4.28f, .19f, 1.26f, C(99583e));
        for (int j = -1; j <= 1; j++) {
            float a = x + 1.24f * j;
            strut(s, a, .15f, 1.88f, a, .69f, 1.88f, .078f, metal);
            strut(s, a, .7f, 1.88f, a, .81f, 1.88f, .31f, C(96334c));
            trimBox(s, a, 1.37f, 1.14f, .2f, .32f, .23f, MILK);
        }
    } else {
        trimBox(s, x, .71f, 2.56f, 1.53f, 1.09f, .71f, metal);
        trimBox(s, x, .96f, 2.96f, 1.34f, .39f, .15f, C(132432));
        trimBox(s, x, .47f, 2.93f, 1.32f, .21f, .11f, lit(shopNeon(k + 15)));
    }
    if (k % 3 == 2) {
        // A curved string of lanterns above the curb.
        Vector3 last = pavement(s, -11 + off, 4.83f, 2.67f);
        for (int i = 1; i <= 13; i++) {
            float q = i / 13.f;
            Vector3 p = pavement(s, -11 + off + q * 21.5f, 4.83f - 1.14f * sinf(q * PI),
                                 2.67f + .06f * sinf(time + i));
            DrawCylinderEx(last, p, .027f, .027f, 4, metal);
            if (i < 13)
                DrawSphereEx(Vector3Add(p, P(0, -.15f, 0)), .16f, 4, 5,
                             lit(i % 3 ? C(ff783e) : SUN));
            last = p;
        }
    }
}

// Surface-mounted fire escapes alternate with corner signs and ducts.
// Setbacks vary with local street width and keep the ground floor clear.
static void loft(ShopSide s, int k, float t, float range) {
    Color night = C(202739), pipe = C(667488), accent = shopNeon(24 * k + 89);
    float u = seed(k + 77) * 14 - 7;
    float base = 6.55f + 2 * seed(k + 147);
    if (k % 4 == 3) {
        trimBox(s, u, base, -.71, 13, base, 2.91, marinaGlass(97 + k % 107));
        trimBox(s, u, base * 1.5, .16, 13.3, .28, 2.34, night);
        trimBox(s, u, base * .66, .8, 12.6, .19, .096, lit(accent));
        if (range < 61) {
            for (int i = -1; i <= 1; i++)
                trimBox(s, u + i * 4.1, base, 1.19, .24, base, .37, pipe);
            for (int i = -1; i <= 1; i += 2) {
                trimBox(s, u + 5.78 * i, base + .21, 1.21, .16, base - .43, .21, lit(SUN));
            }
        }
    } else if (k % 4 == 1) {
        trimBox(s, u, 6.47, -1.18, 19.54, 5.7, 2.56, marinaGlass(36 + k % 164));
        trimBox(s, u, 9.51, -.46, 19.76, .45, 4.24, night);
        trimBox(s, u, 5.73, 1.16, 18, .25, 2.08, pipe);
        trimBox(s, u, 6.83, 2.11, 18, .113, .15, night);
        if (range < 59) {
            for (int i = -3; i <= 3; i++)
                strut(s, u + i * 2.87, 5.78, 2.11, u + i * 2.87, 6.83, 2.11, .061, night);
            for (int j = -1; j <= 1; j += 2)
                strut(s, u - 3.36, 5.79, 1 + j * .46, u + 3.35, 9.74, 1 + j * .46, .096, night);
            for (int j = 0; j <= 11; j++)
                trimBox(s, u + j * .554 - 3.13, 5.89 + .32 * j, 1, .56, .102, .95,
                        j == 0 ? lit(accent) : pipe);
            strut(s, u - 3.36, 6.81, 1.52, u + 3.35, 10.75, 1.52, .046, lit(accent));
        }
    } else {
        float x = (k % 3 ? 1 : -1) * (13.8f + 1.88f * seed(k + 291));
        float h = 9.37 + 3 * seed(k + 72);
        trimBox(s, x, 5.12, -.52, 5.18, 9.3, 1.04, night);
        for (int j = -1; j <= 1; j += 2) {
            strut(s, x + j * 1.23, 3.7, .12, x + j * 1.23, 9.54, .12, .34, pipe);
            strut(s, x + j * 1.23, 8.77, .12, x + j * 1.23, 8.78, 2.62, .41, pipe);
        }
        trimBox(s, x, h * .5 + 2.33, 2.34, .42, h - 3.44, 2.31, night);
        for (int j = -1; j <= 1; j += 2) {
            trimBox(s, x, h * .5 + 2.28, 2.34 + j * 1.17, .47, h - 3.28, .132, lit(accent));
            if (range < 55)
                for (int a = 0; a < 3; a++) {
                    float y = h * .5 + .91 + 1.08 * a;
                    Color color = (int)(t * 3 + k) % 4 == a ? lit(MILK) : lit(accent);
                    strut(s, x + j * .28, y + .51, 1.66, x + j * .28, y, 2.34, .086, color);
                    strut(s, x + j * .28, y, 2.34, x + j * .28, y + .51, 3.02, .086, color);
                }
        }
    }
}
