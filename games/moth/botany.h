static const char *gardenName[12] = {
    "Honeybank", "Bluebell Reach", "Silk Orchard", "Peachmere",     "Lotus Shore", "Wildfire Fen",
    "Starwater", "Foxglove Rise",  "Amber Vale",   "Snowdrop Lake", "Winterglass", "Dawn Chorus"};
static Color cultivar(void) {
    static const unsigned tint[12] = {0xff8056ff, 0xa799ffff, 0xff81b8ff, 0xffb385ff,
                                      0x76ffe1ff, 0xff523aff, 0x77c5ffff, 0xeb86ffff,
                                      0xffb83bff, 0xceffffff, 0x8fafffff, 0xff998aff};
    return GetColor(tint[stage]);
}
// A folded leaf with a bowed rim. Paired fans share one raised central vein.
static void petal(Vector2 p, float a, float len, float w, Color c) {
    Vector2 axis = V(len * cosf(a), len * sinf(a));
    Vector2 edge = V(w * sinf(a), -w * cosf(a));
    Vector2 mid = Vector2Add(p, Vector2Scale(axis, .62f)), tip = Vector2Add(p, axis);
    Color light = ColorLerp(c, MILK, .46f), shade = ColorLerp(c, INK, .45f);
    for (int j = -1; j <= 1; j += 2) {
        Vector2 l = Vector2Add(mid, Vector2Scale(edge, j)),
                r = Vector2Add(Vector2Lerp(mid, tip, .65f), Vector2Scale(edge, j * .72f));
        Color outer = j == 1 ? c : shade;
        DrawTriangleGradient(p, j > 0 ? mid : l, j > 0 ? l : mid, shade, j > 0 ? light : outer,
                             j > 0 ? outer : light);
        DrawTriangleGradient(mid, j > 0 ? r : l, j > 0 ? l : r, light, outer, outer);
        DrawTriangleGradient(mid, j > 0 ? tip : r, j > 0 ? r : tip, light, j > 0 ? light : outer,
                             j > 0 ? outer : light);
    }
}
static void blossom(Vector2 p, unsigned id, float reach, float a, bool active, Color c) {
    int family = (int)(pollen(id * 317 + stage * 47 + 111) * 4);
    int n = (int[]){5, 8, 4, 6}[family];
    Color inner = active ? ColorLerp(SUN, MILK, .45f) : C(afd3db);
    for (int i = 0; i < n; i++) {
        float th = a + i * (2 * PI / n);
        float r = reach * (.83f + .22f * pollen(id + i * 41));
        float w = reach * (float[]){.45f, .21f, .49f, .34f}[family];
        if (family == 2) {
            petal(p, th - .17f, r, w * .72f, c);
            petal(p, th + .17f, r, w * .72f, c);
        } else
            petal(p, th, r, w, c);
    }
    for (int i = 0; i < n; i++) {
        float th = a + (i + .5f) * (2 * PI / n);
        if (family != 1)
            petal(p, th, reach * (family == 3 ? .78f : .58f), reach * .21f, inner);
        DrawCircleV(Vector2Add(p, V(.51f * reach * cosf(th), .51f * reach * sinf(th))),
                    reach * .073f, inner);
    }
    DrawCircleV(p, reach * .29f, INK);
    DrawCircleV(p, reach * .17f, active ? MILK : C(73a5bd));
}
// Mirrored forewing and swallowtail outlines in local space. The trailing
// lobe beats out of phase and the cream edging follows every scallop.
static void mothAt(Vector2 p, float t, float scale, Color accent) {
    static const Vector2 fore[] = {{1, -3},  {6, -9}, {15, -14}, {21, -15}, {20, -9}, {18, -5},
                                   {19, -4}, {16, 0}, {12, 2},   {6, 3},    {1, 1}};
    static const Vector2 hind[] = {{1, 0},   {13, -1}, {16, 4}, {15, 8}, {11, 11}, {12, 16},
                                   {16, 19}, {12, 19}, {7, 12}, {4, 11}, {1, 5}};
    float beat = 13 * t + sinf(6 * t) * .65f;
    for (int j = -1; j <= 1; j += 2) {
        for (int layer = 0; layer < 2; layer++) {
            float wing = (.69f + .29f * cosf(beat + .55f * layer)) * scale;
            const Vector2 *rim = layer ? fore : hind;
            Color field = layer ? accent : ColorLerp(accent, C(ff7044), .63f);
            Vector2 center = Vector2Add(p, V(j * 8 * wing, (layer ? -4 : 5) * scale));
            Vector2 prev = p;
            for (int i = 0; i < 11; i++) {
                Vector2 v = Vector2Add(p, V(j * wing * rim[i].x, scale * rim[i].y));
                if (i) {
                    DrawTriangleGradient(center, j > 0 ? v : prev, j > 0 ? prev : v, INK, field,
                                         field);
                    line(v, prev, 1.22f * scale, MILK);
                    if ((i & 1) && scale > .65f)
                        line(v, center, .47f * scale, Fade(MILK, .72f));
                }
                prev = v;
            }
            Vector2 eye = Vector2Add(p, V(10.6f * j * wing, (layer ? -6 : 5) * scale));
            DrawEllipseV(eye, 4.5f * wing, 4 * scale, layer ? SUN : accent);
            DrawEllipseV(eye, 3.4f * wing, 3 * scale, C(211737));
            DrawCircleV(Vector2Add(eye, V(j * wing, -scale)), 1.52f * wing, MILK);
            if (layer)
                DrawCircleV(Vector2Add(p, V(16 * wing * j, -10 * scale)), 1.38f * scale, MILK);
        }
        Vector2 base = Vector2Add(p, V(j * 2 * scale, -10 * scale)),
                end = Vector2Add(p, V(j * 7 * scale, -15 * scale));
        line(p, base, scale, SUN);
        line(base, end, scale, SUN);
        DrawCircleV(end, 1.4f * scale, MILK);
    }
    DrawEllipseV(p, 3.53f * scale, 9 * scale, C(291839));
    DrawEllipseV(p, 2.4f * scale, 6 * scale, SUN);
    DrawCircleV(Vector2Add(p, V(0, -4 * scale)), 3.75f * scale, INK);
    for (int j = -1; j <= 1; j += 2)
        DrawCircleV(Vector2Add(p, V(j * 1.65f * scale, -5 * scale)), scale, MILK);
}
