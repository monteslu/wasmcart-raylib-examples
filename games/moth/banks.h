#pragma once
// The same shoreline is visible at close range on a board and at the edges
// of a flight. Keep the middle of the pond open for steering.
static void bankBranch(Vector2 base, float angle, float length, int level, unsigned id, float t) {
    if (level < 1)
        return;
    float wind = .034f * sinf(t * .67f + id);
    Vector2 tip = Vector2Add(base, V(cosf(angle + wind) * length, sinf(angle + wind) * length));
    line(base, tip, level * 1.72f, C(170f25));
    line(base, tip, level * .74f, ColorLerp(C(5f2947), C(b96f3e), pollen(id)));
    if (level < 3) {
        for (int j = 0; j < 4; j++) {
            float u = pollen(id + 33 * j), a = angle + (j % 2 ? 1 : -1) * (.42f + u);
            Vector2 p = Vector2Lerp(base, tip, .17f + j * .27f);
            petal(p, a, 12 + 8 * u, 5 + u * 3,
                  stage < 3 ? C(668993) : ColorLerp(C(8f2b1e), C(f5ab28), u));
            if (stage < 3 && u > .38f)
                blossom(p, id + j, 4 + 7 * u, a, true, ColorLerp(C(dd679c), MILK, u));
        }
    }
    bankBranch(tip, angle + .31f + pollen(id) * .42f, length * (.57f + .31f * pollen(id + 19)),
               level - 1, id * 37 + 13, t);
    bankBranch(tip, angle - .2f - .53f * pollen(id + 4), length * (.5f + .29f * pollen(id + 10)),
               level - 1, id * 53 + 25, t);
}
static void shore(float t) {
    int biome = stage / 3;
    float unit = nightFlight ? 1 : 1.52f;
    float side = biome % 2 ? -1 : 1;
    if (biome == 0 || biome == 2) {
        float a = biome == 0 ? 1.36f : 2.19f;
        bankBranch(V(biome == 0 ? -7 : 820, -3), a, 64 * unit, 5, 336 + stage * 51, t);
        bankBranch(V(biome == 0 ? 806 : -9, 457), biome == 0 ? -1.89f : -.77f, 51 * unit, 4,
                   211 + stage * 41, t);
    }
    // Separate clumps of reed mace in the fen and pink reeds at dawn.
    if (biome == 1 || biome == 3) {
        for (int j = 0; j < 26; j++) {
            int id = 987 * j + stage * 87;
            float z = pollen(id), f = pollen(id + 7);
            float x = 3 + f * 63 * unit;
            bool left = pollen(id * 83) > .6f;
            float a = left ? -.99f : -2.09f;
            Vector2 base = V(left ? x : 800 - x, 467);
            float h = (left ? 49 : 82) + 141 * z * (1 - f) * unit;
            Vector2 mid = V(base.x - 7 * cosf(j), base.y - h * .55f);
            Vector2 tip = V(mid.x + 12 * sinf(t * .61f + j), base.y - h);
            line(base, mid, 3, C(154249));
            line(mid, tip, 2, C(517e5b));
            petal(base, a + z * .41f, h * .87f, 4 + 5 * f, ColorLerp(C(185448), C(66a462), f));
            if (biome == 1) {
                line(tip, Vector2Add(tip, V(1, 16 + z * 12)), 6, C(9b5227));
                line(tip, Vector2Add(tip, V(0, -7)), 1.6f, SUN);
                glow(tip.x, tip.y, 13 + 11 * z, SUN);
            } else {
                blossom(tip, id, 8 + 11 * z, t * .05f + j, true, ColorLerp(C(e95b80), MILK, f));
            }
        }
    }
    for (int j = 0; j < 65; j++) {
        unsigned id = 1021 * j + stage * 19;
        float z = pollen(id), f = pollen(id + 6);
        float x =
            fmodf(900 + 811 * pollen(id + 3) + side * t * (2 + z * 3) + 7 * sinf(j + t), 900) - 50;
        float y = fmodf(500 * f + t * (8 + 16 * z), 500) - 25;
        float a = t * .76f + z * PI + j;
        if (biome == 1)
            y = 450 - y;
        Color hue = biome == 0 ? C(faaacd) : biome == 1 ? C(ff9f48) : biome == 2 ? SUN : C(fff4df);
        if (z > .72f && biome != 1) {
            Vector2 p = V(x, y);
            petal(p, a, 5 + 6 * f, 2 + 2 * f, hue);
            if (biome == 2)
                petal(p, a + .84f, 6, 2.5f, C(ef7741));
        } else {
            DrawCircle(x, y, .54f + z * 1.66f, Fade(hue, .6f + .38f * sinf(a * 2)));
            if (f > .6f)
                glow(x, y, 5 + 7 * z, hue);
        }
    }
}
