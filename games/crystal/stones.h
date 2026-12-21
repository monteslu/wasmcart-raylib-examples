#pragma once
// Each slab is a separate, worn piece of the city's former thoroughfares.
// Rendering and foot placement share the same raised polygons.
typedef struct {
    Vector2 center;
    float width, depth, angle, top;
    int kind;
    unsigned seed;
} Flagstone;
static Flagstone tiles[256];
static int tileCount;
static void pave(Vector2 p, float w, float d, float a, float h, int kind, unsigned seed) {
    if (tileCount < 256)
        tiles[tileCount++] = (Flagstone){p, w, d, a, h, kind, seed};
}
static void foundations(void) {
    if (tileCount)
        return;
    for (int i = 0; i < CHANNELS; i++) {
        Vector2 axis = delta(i), dir = Vector2Normalize(axis), side = V(-dir.y, dir.x);
        float angle = atan2f(dir.y, dir.x);
        float begin = radius[routes[i][0]] * .55f;
        float end = Vector2Length(axis) - radius[routes[i][1]] * .48f;
        for (int j = 0; begin < end && j < 14; j++) {
            unsigned k = 77 + i * 547 + j * 9761;
            float width = .83f + fraction(k) * 1.37f;
            float h = .097f + .27f * fraction(k + 83);
            float offset = .49f * sinf(i + j * .32f) + fraction(k + 48) * .29f;
            Vector2 p =
                Vector2Add(lake[routes[i][0]], Vector2Add(Vector2Scale(dir, begin + width * .5f),
                                                          Vector2Scale(side, offset)));
            if (fraction(k + 5) > .17f)
                pave(p, width * .5f, 1.07f + fraction(k + 6) * .94f,
                     angle + .075f * (fraction(k + 2) - .5f), h, i % 3, k);
            begin += width + .039f + fraction(k + 4) * .15f;
        }
    }
    // The round central rostrum, the garden's jutting terraces and
    // scattered upper cloister are separate from the disused bridges.
    static const float sites[][6] = {{0, .7f, 3.7f, 2.87f, .1f, .49f},
                                     {-4.4f, 1.45f, 1.1f, 2.8f, .16f, .23f},
                                     {4.48f, -.21f, 1.17f, 1.83f, -.17f, .26f},
                                     {-.39f, 4, 2.31f, .79f, .1f, .19f},
                                     {-21, -18, 2.99f, 1.93f, .22f, .3f},
                                     {-17, -14, 1.52f, 1.37f, -.11f, .2f},
                                     {18, -16.67f, 2.71f, 2.72f, .78f, .39f},
                                     {15.1f, -14, 1.34f, 2.34f, .78f, .18f},
                                     {22, -13.25f, 1.66f, 1.96f, .008f, .23f},
                                     {-19, 16, 2.78f, 2.1f, -.58f, .24f},
                                     {-24.6f, 13.5f, 1.48f, 1.86f, .21f, .11f},
                                     {-16, 19.7f, 1.47f, .9f, .32f, .17f},
                                     {21.26f, 14.56f, 4.52f, 1.45f, -.015f, .37f},
                                     {15, 15.47f, 1.14f, 1.49f, .04f, .2f},
                                     {22.49f, 18.35f, 1.54f, 1.03f, -.12f, .1f},
                                     {-39, 0, 3.9f, 3.1f, -.23f, .38f},
                                     {39, 0, 3.5f, 3.5f, .68f, .44f},
                                     {-3, -31, 3.1f, 1.1f, .29f, .18f},
                                     {5, -39, 1.45f, 2.16f, .93f, .26f},
                                     {-8, -36, 2.04f, 3.81f, .079f, .29f}};
    for (unsigned i = 0; i < sizeof sites / sizeof *sites; i++) {
        const float *p = sites[i];
        pave(V(p[0], p[1]), p[2], p[3], p[4], p[5], 3 + i % 3, i * 1777 + 124);
    }
}
static float groundLevel(Vector2 p) {
    float y = -.17f;
    for (int i = 0; i < tileCount; i++) {
        Flagstone *f = tiles + i;
        Vector2 v = Vector2Subtract(p, f->center);
        if (fabsf(v.x) > 6 || fabsf(v.y) > 6)
            continue;
        float c = cosf(f->angle), s = sinf(f->angle);
        float dx = fabsf(v.x * c + v.y * s) - f->width;
        float dz = fabsf(v.y * c - v.x * s) - f->depth;
        float edge = fmaxf(fmaxf(dx, dz), .707f * (dx + dz + .27f));
        y = fmaxf(y, Lerp(-.17f, f->top, Clamp(.54f - edge * 2.6f, 0, 1)));
    }
    return y;
}
static void tablet(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color tint) {
    DrawTriangle3D(a, b, c, tint);
    DrawTriangle3D(a, c, d, tint);
    DrawTriangle3D(c, b, a, tint);
    DrawTriangle3D(d, c, a, tint);
}
static Vector3 flagPoint(Flagstone f, float x, float z, float height) {
    return P(f.center.x + x * cosf(f.angle) - z * sinf(f.angle), height,
             f.center.y + x * sinf(f.angle) + z * cosf(f.angle));
}
static void streets(void) {
    Color slate[] = {C(6d6b83), C(697979), C(836c66), C(65859a), C(856f7d), C(417472)};
    for (int i = 0; i < tileCount; i++) {
        Flagstone f = tiles[i];
        if (Vector2DistanceSqr(hull, f.center) > (mode == TITLE ? 40 : 890))
            continue;
        Color c = Fade(ColorLerp(slate[f.kind], C(353455), fraction(f.seed + 4) * .3f), .947f);
        float a = f.width, b = f.depth, h = f.top;
        float chip = fminf(a * .51f, .19f + .29f * fraction(f.seed + 13));
        float pts[8][2] = {{-a, -b + chip}, {-a, b - .144f}, {-a + .134f, b}, {a - chip, b},
                           {a, b - chip},   {a, -b + .143f}, {a - .17f, -b},  {-a + chip, -b}};
        Vector3 hub = flagPoint(f, 0, 0, h);
        for (int j = 0; j < 8; j++) {
            float *u = pts[j], *v = pts[(j + 1) % 8];
            Vector3 p = flagPoint(f, u[0], u[1], h), q = flagPoint(f, v[0], v[1], h);
            Vector3 edge = flagPoint(f, 1.04f * u[0], 1.036f * u[1], h - .084f);
            Vector3 next = flagPoint(f, 1.04f * v[0], 1.036f * v[1], h - .084f);
            DrawTriangle3D(hub, p, q, c);
            tablet(p, q, next, edge, Fade(C(9293a1), .947f));
            tablet(edge, next, P(next.x, -.45f, next.z), P(edge.x, -.45f, edge.z),
                   Fade(C(3d3954), .947f));
        }
        if (f.kind < 3)
            continue;
        // Inlaid bronze compass, only at the first landing.
        if (f.seed == 124) {
            for (int j = 0; j < 48; j++) {
                float u = j * PI / 24, v = (j + 1) * PI / 24;
                float r = 2.39f;
                Vector3 p = flagPoint(f, r * cosf(u), r * sinf(u), h + .016f);
                Vector3 q = flagPoint(f, r * cosf(v), r * sinf(v), h + .016f);
                link3(p, q, .029f, .029f, C(d49142));
                if (j % 6 == 0) {
                    Vector3 tip = flagPoint(f, (j % 12 ? .93f : .45f) * cosf(u),
                                            (j % 12 ? .93f : .45f) * sinf(u), h + .016f);
                    Vector3 right =
                        flagPoint(f, 1.36f * cosf(u - .166f), 1.36f * sinf(u - .166f), h + .016f);
                    Vector3 left =
                        flagPoint(f, 1.36f * cosf(u + .166f), 1.36f * sinf(u + .166f), h + .016f);
                    tablet(p, left, tip, right, Fade(C(d59d5f), .947f));
                }
            }
        }
    }
}
