#pragma once
// The fleet launches from a shipyard tethered to the rings. Recycle block
// indices in world space so individual towers remain stable as we pass.
static float yardHash(int i) {
    unsigned k = (unsigned)i * 2654435761u;
    k ^= k >> 16;
    k *= 0x93ad52cfu;
    return (k >> 8) / 16777216.f;
}
static void shipyard(float distance, float drop) {
    if (drop > 148)
        return;
    int base = (int)(distance / 15);
    for (int i = base - 2; i < base + 14; i++) {
        float z = distance - i * 15;
        for (int s = -1; s <= 1; s += 2) {
            int id = i * 7 + s;
            float w = 7 + yardHash(id) * 12, x = s * (18 + .5f * w + yardHash(id + 63) * 7);
            float top = yardHash(id - 34) * 47 - 6 - drop;
            float depth = 7 + yardHash(id + 203) * 7;
            Color steel = {(unsigned char)(75 + 140 * yardHash(id + 47)),
                           (unsigned char)(s > 0 ? 87 : 37), 72, 103};
            Color power = lit(i % 3 == 0 ? C(ff9255) : s < 0 ? C(8ac8ff) : C(52efff));
            if (i % 5 != 0) {
                DrawCube(P(x, top - 56, z), w, 112, depth, steel);
                DrawCube(P(x, top - 2, z), w + 1, .72f, depth + 1, C(354059));
                DrawCube(P(x - s * w * .51f, top - 18, z + depth * .22f), .17f, 28, .21f, power);
                if (i % 3) {
                    DrawCube(P(x, top + 1, z), w * .6f, 3, depth * .57f, steel);
                    fuselage(P(x, top + 2, z), P(x, top + 7, z), .3f, .04f, C(394163));
                    DrawSphereEx(P(x, top + 7, z), .21f, 4, 6, lit(ROSE));
                }
            }
            float outer = x * 2.36f;
            DrawCube(P(outer, -34 + yardHash(id + 42) * 53 - drop, z - 3), 22, 140, 12, steel);
            float a = yardHash(id + 64);
            DrawCube(P(s * (9 + 9 * a), -63 - drop, z), 14, 89 + 14 * a, 13, steel);
            if (i % 4 == 1) {
                DrawCube(P(x * .5f, -11 - drop, z), fabsf(x), 1.3f, 4, steel);
                DrawCube(P(x * .5f, -10.26f - drop, z + 1.8f), fabsf(x), .1f, .21f, power);
            }
            float lane = 19 + 13 * yardHash(id + 515);
            Vector3 car = P(s * lane, -9 - drop,
                            fmodf(z + (s > 0 ? .7f : -.55f) * distance + 600, 188) - 142);
            DrawCube(car, .9f, .54f, 2.8f, C(496088));
            DrawCube(add(car, P(0, 0, 1.7f)), .76f, .16f, 2.2f, power);
        }
    }
}
static void canopy(float t) {
    Color phosphor = C(66e3d9);
    float roll = bank * 6;
    for (int side = -1; side <= 1; side += 2) {
        float x = 400 + side * 222;
        Vector2 strut = V(400 + side * 365, 405 + side * roll);
        Vector2 top = V(400 + side * 270, -17);
        line(top, strut, 35, C(080916));
        line(Vector2Add(top, V(-side * 15, 0)), Vector2Add(strut, V(-side * 15, 0)), 2, C(555a73));
        line(top, strut, 2, Fade(phosphor, .32f));
        line(strut, V(x, 392), 33, C(080d1a));
        pill(x - 83, 354, 166, 123, C(0b1422));
        pill(x - 79, 359, 158, 115, C(26314a));
        pill(x - 77, 361, 154, 114, C(050c19));
        Vector2 c = V(x + side * 27, 405);
        int r = 34;
        for (int i = 0; i < 3; i++)
            DrawCircleLinesV(c, r - i * 10, Fade(phosphor, .44f));
        for (int i = 0; i < 12; i++) {
            float a = PI * i / 6;
            line(Vector2Add(c, V(31 * cosf(a), 31 * sinf(a))),
                 Vector2Add(c, V(35 * cosf(a), 35 * sinf(a))), 1, phosphor);
        }
        if (side < 0) {
            for (int i = 0; i < count(); i++)
                if (bots[i].hp) {
                    Vector3 p = bots[i].p;
                    DrawCircleV(Vector2Add(c, V(1.5f * (p.x - ship.x), -2 * (p.y - ship.y))),
                                i == lock ? 4 : 2.5f, i == lock ? WHITE : ROSE);
                }
            line(c, Vector2Add(c, V(33 * sinf(t * .04f), 33 * cosf(t * .04f))), 1, phosphor);
        } else {
            Vector2 d = V(29 * cosf(bank), 29 * sinf(bank));
            line(Vector2Subtract(c, d), Vector2Add(c, d), 2, SUN);
            line(V(c.x - 8, c.y), V(c.x + 8, c.y), 2, MILK);
        }
        float sx = x - side * 43;
        for (int i = 0; i < 6; i++) {
            DrawRectangle(sx - 20, 373 + 10 * i, 40, 5, C(172e45));
            DrawRectangle(sx - 20, 373 + 10 * i, 11 + 22 * (.5f + .5f * sinf(t * .07f + i * 33)), 5,
                          i == 5 ? SUN : phosphor);
        }
        for (int k = 0; k < 3; k++) {
            float y = 220 + ship.y * 3 + 27 * k;
            line(V(400 + side * 138, y), V(400 + side * 165, y), 1, Fade(phosphor, .65f));
        }
        line(V(400 + side * 127, 455), V(400 + side * 186, 329), 16, C(060c15));
        line(V(400 + side * 122, 452), V(400 + side * 180, 327), 2, C(566573));
    }
    pill(269, 398, 262, 71, C(030810));
    line(V(288, 398), V(512, 398), 2, Fade(phosphor, .74f));
}
