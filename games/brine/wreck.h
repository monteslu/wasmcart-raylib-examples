#pragma once
// In the flooded decks the coldest values belong to distant scenery. Broken
// shafts of light, marine snow and shoals move independently of the diver.
static Vector2 navePoint(Vector2 p, float radius, float angle) {
    return V(p.x + radius * cosf(angle), p.y + radius * sinf(angle));
}
static void pane(Vector2 a, Vector2 b, Vector2 c, Color tint) {
    if ((b.x - a.x) * (c.y - a.y) > (c.x - a.x) * (b.y - a.y))
        DrawTriangle(a, c, b, tint);
    else
        DrawTriangle(a, b, c, tint);
}
static void plate(Vector2 a, Vector2 b, Vector2 c, Vector2 d, Color tint) {
    pane(a, b, c, tint);
    pane(a, c, d, tint);
}
static void ghostLight(Vector2 p, float r, Color c, float strength) {
    DrawCircleGradient(p, r, Fade(c, strength), Fade(c, 0));
}
static void conduit(Vector2 a, Vector2 b, float w, Color c) {
    line(a, b, w + 3, C(061525));
    line(a, b, w, c);
    Vector2 v = Vector2Scale(Vector2Normalize(Vector2Subtract(b, a)), .27f * w);
    Vector2 d = V(v.y, -v.x);
    line(Vector2Add(a, d), Vector2Add(b, d), .139f * w, ColorLerp(c, C(76acac), .34f));
}
static void tow(Vector2 a, Vector2 b, float sag, float w, Color c) {
    Vector2 last = a;
    for (int i = 1; i <= 18; i++) {
        float f = i / 18.f;
        Vector2 p = Vector2Lerp(a, b, f);
        p.y += 4 * sag * f * (1 - f);
        line(last, p, w, c);
        last = p;
    }
}
static void driftShoal(float t, Vector2 origin, float radius, int count, unsigned key, Color c) {
    for (int i = 0; i < count; i++) {
        int k = i * 1157 + key;
        float x = origin.x + radius * (reefNoise(k) - .52f) + 12 * cosf(t * .44f + k);
        float y = origin.y + radius * (reefNoise(k + 6) - .5f) * .43f + 7 * sinf(1.31f * t + k) +
                  x * .054f;
        float size = 2 + reefNoise(k + 77) * 5;
        float beat = sinf(t * 8 + k);
        DrawEllipse(x, y, size, size * .48f, c);
        pane(V(x - .67f * size, y), V(x - size * 1.57f, y - size * (.4f + beat * .28f)),
             V(x - size * 1.62f, y + size * (.59f - beat * .16f)), c);
        line(V(x - size * .39f, y - .21f * size), V(x + size * .54f, y - .14f * size), .87f,
             Fade(C(9feecf), .34f));
    }
}
static void wireless(float t) {
    Color bakelite = C(2a2431), brass = C(9a6943);
    // An abandoned receiver with an arched grille, tuning indicator and
    // long, snapped aerial sits half buried in the port corner.
    Vector2 c = V(79, 370);
    line(V(56, 361), V(24, 280), 3, C(53717c));
    line(V(24, 280), V(12, 278), 2, C(53717c));
    DrawCircleV(c, 48, C(121c29));
    DrawCircleV(c, 45, brass);
    DrawCircleV(c, 43, bakelite);
    DrawRectangle(32, 369, 94, 52, bakelite);
    DrawCircleV(c, 37, C(563131));
    DrawCircleV(c, 34, C(0e1724));
    for (int i = -4; i <= 4; i++) {
        int h = sqrtf(31 * 31 - i * i * 49);
        DrawRectangle(77 + i * 7, 370 - h, 4, h + 4, C(704134));
        DrawRectangle(77 + i * 7, 370 - h, 1, h + 4, brass);
    }
    DrawRectangle(37, 375, 84, 39, bakelite);
    DrawRectangle(57, 380, 44, 19, brass);
    DrawRectangle(59, 382, 40, 15, C(141526));
    float strength = .32f + .14f * sinf(t * 3) + .11f * sinf(12 * t);
    DrawRectangleGradientV(61, 384, 36, 11, Fade(C(ff944e), strength), C(481f2b));
    for (int j = 0; j < 11; j++)
        DrawRectangle(63 + j * 3, 385, 1, 2 + !(j % 5) * 4, C(c78141));
    DrawRectangle(86, 383, 1, 12, C(ff9842));
    ghostLight(V(80, 390), 37, C(ff5d2d), strength * .71f);
    for (int side = -1; side <= 1; side += 2) {
        Vector2 dial = V(79 + side * 31, 397);
        DrawCircleV(dial, 8, brass);
        DrawCircleV(dial, 6, C(151728));
        line(dial, navePoint(dial, 5, side * 1.2f), 1.6f, C(fbac55));
    }
}
static void salon(float t) {
    Color oak = C(281e32), bronze = C(74503c), gold = C(ad7646), metal = C(112537);
    DrawRectangleGradientV(0, 0, 800, 450, C(302437), C(0b1424));
    // Fanlight with chevron tracery and a breach on its starboard side.
    Vector2 o = V(488, 211);
    DrawCircleV(o, 194, oak);
    DrawCircleV(o, 187, bronze);
    DrawCircleV(o, 181, metal);
    DrawCircleGradient(o, 174, C(12517a), C(0e253f));
    ghostLight(V(530, 129), 122, C(3bdfd0), .36f);
    DrawRing(o, 146, 149, 0, 360, 86, C(14455a));
    for (int j = 0; j < 17; j++) {
        float a = j * 2 * PI / 17, b = (j + 1) * 2 * PI / 17;
        if (j >= 12 && j < 16)
            continue;
        Vector2 knee = navePoint(o, 122, a + PI / 17);
        Vector2 p = navePoint(o, 170, a), q = navePoint(o, 170, b);
        pane(knee, p, q, Fade(j % 2 ? C(8e4d78) : C(4db7af), .38f));
        line(knee, p, 3, metal);
        line(knee, q, 3, metal);
        line(navePoint(o, 49, a + .185f), knee, 1.6f, metal);
        line(navePoint(o, 157, a), q, .79f, C(956447));
    }
    DrawRing(o, 168, 175, 0, 360, 100, C(162436));
    DrawRing(o, 172, 174, 239, 285, 26, gold);
    DrawRing(o, 165, 166, 291, 354, 30, C(297783));
    DrawRing(o, 47, 51, 0, 360, 50, metal);
    for (int i = 0; i < 9; i++) {
        float a = i * 2.19f;
        line(navePoint(o, 19, a), navePoint(o, 43, a + .23f), 2, C(15506a));
    }
    Vector2 breach = V(555, 140);
    for (int i = 0; i < 13; i++) {
        float a = PI * 2 * i / 13;
        Vector2 p = navePoint(breach, 28 + 33 * reefNoise(i * 113), a);
        Vector2 q = navePoint(breach, 28 + 33 * reefNoise(((i + 1) % 13) * 113), a + PI * 2 / 13);
        pane(breach, p, q, C(0e3146));
        line(p, q, 1.2f, C(65b0b5));
        if (i % 4 == 2) {
            Vector2 shard = navePoint(q, 21 + 4 * sinf(1.61f * t + i), a);
            pane(shard, navePoint(shard, 12, a + 1), navePoint(shard, 8, a + 3),
                 Fade(C(91ffe4), .54f));
        }
        if (i % 3 == 0) {
            Vector2 end = navePoint(q, 39, a + .57f);
            line(q, end, 1.27f, C(519895));
            line(end, navePoint(end, 22, a - .23f), .83f, C(519895));
        }
    }
    driftShoal(t, V(448 + 57 * sinf(.49f * t), 119), 134, 14, 330, Fade(C(091b33), .81f));
    // Fluted posts, inlaid dado, sagging velvet theatre curtains.
    for (int side = -1; side <= 1; side += 2) {
        float x = side < 0 ? 239 : 719;
        for (int j = -2; j <= 2; j++) {
            float u = x + 7 * j;
            conduit(V(u, 32), V(u + side * 9, 381), 6, j ? C(452d3c) : bronze);
        }
        for (int j = 0; j < 4; j++) {
            DrawRectangle(x - 32 + 3 * j, 98 + 5 * j, 64 - 6 * j, 4, j % 2 ? bronze : oak);
            DrawRectangle(x - 24 - 4 * j, 346 + j * 7, 48 + 8 * j, 7, j % 2 ? oak : bronze);
        }
        for (int i = 0; i < 7; i++) {
            float u = x + side * (42 + i * 14);
            float h = 171 + 46 * sin(i * .82f) + 34 * reefNoise(i * 179 + side);
            plate(V(u - 14, 0), V(u + 21, 0), V(u + side * 34, h), V(u + side * 8, h + 18),
                  ColorLerp(C(50203d), C(1c1e35), reefNoise(313 * i + side)));
            line(V(u + side * 8, h + 18), V(u + side * 34, h), 2, bronze);
        }
    }
    // Collapsed gallery and shattered reading lamp.
    conduit(V(0, 211), V(208, 293), 17, bronze);
    conduit(V(721, 197), V(801, 124), 9, C(44313a));
    tow(V(2, 80), V(244, 31), 137, 3, C(0c1524));
    tow(V(203, 0), V(656, 52), 51, 3, C(0c192b));
    for (int i = 0; i < 3; i++)
        line(V(0, 342 + i * 6), V(800, 332 + i * 6), 3, i == 1 ? bronze : oak);
    float x = 632;
    DrawEllipse(x + 50, 364, 83, 41, C(281728));
    DrawEllipse(x + 50, 366, 78, 38, C(58263a));
    DrawEllipse(x + 50, 392, 84, 17, C(331729));
    DrawEllipse(x + 50, 389, 75, 11, C(823647));
    for (int s = -1; s <= 1; s += 2) {
        DrawCircle(x + 50 + 68 * s, 375, 19, bronze);
        DrawCircle(x + 50 + 68 * s, 375, 16, C(3a182c));
    }
    for (int i = 0; i < 7; i++) {
        Vector2 stud = V(629 + i * 18, 362 + (i % 2 ? 3 : -7));
        line(stud, Vector2Add(stud, V(-9, 12)), 1.45f, C(351c35));
        line(stud, Vector2Add(stud, V(8, 9)), 1.45f, C(753246));
        DrawCircleV(stud, 2.46f, bronze);
    }
    line(V(777, 403), V(745, 266), 5, gold);
    plate(V(722, 249), V(751, 243), V(777, 269), V(707, 289), C(754133));
    line(V(707, 289), V(777, 269), 4, gold);
    ghostLight(V(745, 281), 67, C(f57a43), .32f + .08f * cosf(5 * t));
    wireless(t);
}
// Leaf pairs are individually articulated from the stem. Width, hue,
// amount of curl, budding height and fruit vary from plant to plant.
static void orchid(Vector2 root, float h, float bias, float t, unsigned seed, bool near) {
    Vector2 last = root;
    float phase = t * (.72f + reefNoise(seed) * .37f) + seed;
    Color color = ColorLerp(C(1fb6a1), C(7857b5), reefNoise(seed + 5));
    if (!near)
        color = ColorLerp(color, C(082d35), .69f);
    int segments = 6 + 5 * reefNoise(seed + 1);
    for (int i = 1; i <= segments; i++) {
        float f = i / (float)segments;
        float w = sinf(f * 3.19f + phase) * h * f * .17f;
        Vector2 tip = V(root.x + w + bias * f * f, root.y - h * f);
        line(last, tip, 3.19f - f * 1.72f, C(1c7266));
        int side = i % 2 ? -1 : 1;
        float size = h * (.073f + .153f * reefNoise(seed + 43 * i));
        Vector2 leaf = V(tip.x + size * side, tip.y - size * (.34f + .53f * reefNoise(seed + i)));
        Vector2 mid = Vector2Lerp(leaf, last, .42f);
        Vector2 edge = V(mid.x + size * .12f * side, mid.y + size * .21f);
        Vector2 ridge = V(mid.x - size * .23f * side, mid.y - size * .17f);
        pane(last, leaf, edge, color);
        pane(last, leaf, ridge, ColorLerp(color, C(071228), .43f));
        line(last, leaf, .77f, Fade(C(94f1bd), near ? .55f : .16f));
        if (near && reefNoise(i * 37 + seed) > .69f)
            DrawCircleV(edge, 1.58f, C(9cf2a6));
        last = tip;
    }
    if (!near)
        return;
    Color flower = ColorLerp(C(ff7585), C(8f60f3), reefNoise(seed + 3));
    if (seed % 3 == 1) {
        for (int j = 0; j < 5; j++) {
            Vector2 pod = V(last.x + 4 * cosf(j * 2.399f + phase), last.y - 3 * j);
            DrawEllipseV(pod, 3.5f, 5, C(399293));
            DrawEllipseV(Vector2Add(pod, V(-1, -1)), 1.3f, 2, C(a7ffb8));
        }
        ghostLight(last, 31, C(6afbb3), .31f);
        return;
    }
    ghostLight(last, 23, flower, .31f);
    float r = 5 + 7 * reefNoise(seed + 8);
    for (int j = -2; j <= 2; j++) {
        float a = -1.54f + j * .64f + .37f * sinf(phase);
        Vector2 tip = navePoint(last, r * (j % 2 ? 1.22f : 1), a);
        pane(last, tip, navePoint(last, r * .63f, a + .42f), flower);
        line(last, tip, 1.27f, C(fdb2ae));
    }
    DrawCircleV(last, 2.11f, C(ffdc9d));
}
static void glasshouse(float t) {
    DrawRectangleGradientV(0, 0, 800, 450, C(0b8078), C(04152a));
    ghostLight(V(315, 80), 221, C(5ff5c2), .42f);
    // A shattered pressure dome, a handful of heavy curved ribs and a broken central rail.
    Vector2 dome = V(327, 392);
    DrawRing(dome, 345, 357, 185, 337, 72, C(105256));
    DrawRing(dome, 350, 352, 205, 336, 66, C(3e8c79));
    DrawRing(dome, 307, 316, 189, 257, 48, C(0c484e));
    DrawRing(dome, 309, 314, 281, 327, 38, C(12505c));
    for (int i = 0; i < 7; i++) {
        float a = 3.62f + i * .388f;
        Vector2 p = navePoint(dome, 367, a);
        Vector2 end = V(p.x + 190 * cosf(a), 373);
        conduit(p, end, i == 2 ? 9 : 5, C(0e4950));
    }
    tow(V(0, 187), V(498, 148), 68, 7, C(124047));
    tow(V(505, 169), V(791, 257), 51, 9, C(153b46));
    for (int i = 0; i < 15; i++) {
        float x = 833 * reefNoise(i * 13);
        float h = 81 + 121 * reefNoise(i * 501);
        orchid(V(x, 418), h, 31 * cosf(i), t, 1461 + i * 21, false);
    }
    DrawRectangleGradientV(0, 107, 800, 302, BLANK, Fade(C(061630), .74f));
    driftShoal(t, V(400 + 240 * sinf(.38f * t), 126 + 32 * cosf(t * .33f)), 193, 37, 3127,
               C(06333d));
    driftShoal(t, V(403 + 256 * sinf(.15f * t + 1.5f), 232), 140, 14, 43, C(126266));
    // Split nursery tanks with brass fittings and dangling roots.
    for (int s = -1; s <= 1; s += 2) {
        float x = s < 0 ? 38 : 766;
        float y = s < 0 ? 281 : 224;
        DrawRectangle(x - 49, y, 98, 406 - y, C(063440));
        DrawEllipse(x, y, 50, 12, C(357575));
        DrawEllipse(x, y - 2, 44, 8, C(092536));
        for (int j = 0; j < 6; j++) {
            float u = x + 22 * sinf(j * 4.19f);
            orchid(V(u, y + 1), 47 + 130 * reefNoise(43 * j + s), reefNoise(j * 111 + s) * 91 - 45,
                   t, 1081 + j * 159 + s, true);
        }
        for (int j = 0; j < 5; j++) {
            Vector2 g = V(x + j * 13 - 27, 0);
            int n = 5 + (int)(22 * reefNoise(j + 41 * s));
            for (int k = 0; k < n; k++) {
                Vector2 q = V(g.x + 5 * sinf(k * .48f + t + j), g.y + 7);
                line(g, q, 2, C(104a44));
                if (k % 4 == 2)
                    DrawCircleV(g, 2.27f, C(2b9969));
                g = q;
            }
        }
        for (int i = 0; i < 4; i++)
            orchid(V(x + i * 29 * (-s), 411), 61 + 77 * reefNoise(i * 33 + s), -s * 37, t,
                   i * 673 + s, true);
    }
    for (int i = 0; i < 7; i++)
        orchid(V(205 + 386 * reefNoise(701 + i * 178), 432), 34 + 59 * reefNoise(i * 31),
               29 * cosf(i * 1.78f), t, 2398 + i * 71, true);
}
static void turbine(float t) {
    Color rust = C(683d35), iron = C(231e32), bronze = C(9f5631), brass = C(d4974d);
    DrawRectangleGradientV(0, 0, 800, 450, C(42223d), C(101128));
    // Cathedral buttresses disappear behind the great counter-rotating dynamo.
    for (int j = -2; j <= 2; j++) {
        float x = 372 + j * 161;
        Vector2 apex = V(x, 27 + 17 * cosf(j));
        for (int s = -1; s <= 1; s += 2) {
            Vector2 shoulder = V(x + 68 * s, 119);
            conduit(apex, shoulder, 13, iron);
            conduit(shoulder, V(x + 68 * s, 400), 14, iron);
            line(V(x + s * 65, 118), V(x + s * 65, 387), 2, rust);
        }
    }
    conduit(V(0, 175), V(171, 67), 28, rust);
    conduit(V(671, 110), V(840, 306), 38, bronze);
    conduit(V(590, 392), V(790, 325), 41, rust);
    conduit(V(0, 377), V(260, 316), 29, C(573045));
    tow(V(59, 0), V(319, 52), 92, 6, C(14172a));
    tow(V(431, 15), V(764, 0), 63, 8, C(180f24));
    tow(V(500, -17), V(816, 123), 91, 3, C(18132a));
    Vector2 c = V(426, 219);
    DrawCircleV(c, 193, C(110f20));
    DrawRing(c, 182, 190, 0, 360, 100, rust);
    DrawRing(c, 177, 180, 0, 360, 97, brass);
    DrawRing(c, 149, 169, 0, 360, 93, C(633232));
    DrawRing(c, 149, 153, 0, 360, 94, C(b74325));
    for (int i = 0; i < 19; i++) {
        float a = t * .152f + i * 2 * PI / 19;
        Vector2 u = navePoint(c, 162, a), v = navePoint(c, 185, a);
        line(u, v, 13, C(2f2033));
        DrawCircleV(v, 2.49f, bronze);
        Vector2 inner = navePoint(c, 51, -a);
        Vector2 tip = navePoint(c, 143, -a + .47f);
        Vector2 throat = navePoint(c, 69, -a + .33f);
        Vector2 shoulder = navePoint(c, 132, -a + .117f);
        plate(inner, throat, tip, shoulder, ColorLerp(C(533141), rust, .54f + .45f * sinf(a)));
        pane(inner, shoulder, tip, C(362336));
        line(shoulder, inner, 2.1f, bronze);
        line(throat, tip, 2.67f, C(a65035));
    }
    for (int i = 0; i < 8; i++) {
        float a = i * PI / 4 - .17f;
        Vector2 support = navePoint(c, 174, a);
        line(navePoint(c, 59, a + .38f), support, 7, iron);
        line(navePoint(c, 61, a + .38f), support, 1.1f, brass);
        DrawCircleV(support, 9, iron);
        DrawPoly(support, 6, 5, a * 40, bronze);
    }
    DrawCircleV(c, 69, iron);
    DrawRing(c, 52, 64, 0, 360, 56, bronze);
    DrawRing(c, 57, 59, 0, 360, 56, iron);
    DrawRing(c, 39, 46, 0, 360, 48, brass);
    DrawCircleGradient(c, 38, C(ffc783), C(cf3523));
    for (int j = 0; j < 7; j++) {
        float a = j * 2 * PI / 7 + t * .38f;
        line(navePoint(c, 16, a), navePoint(c, 43, a + .42f), 7, iron);
    }
    DrawCircleV(c, 19, iron);
    DrawRing(c, 14, 17, 0, 360, 30, brass);
    DrawPoly(c, 6, 10, t * 18, bronze);
    DrawCircleV(c, 6, iron);
    for (int i = 0; i < 17; i++) {
        float a = i * 2 * PI / 17;
        Vector2 bolt = navePoint(c, 56, a);
        DrawCircleV(bolt, 3.44f, iron);
        DrawCircleV(bolt, 1.46f, brass);
    }
    ghostLight(c, 135, C(ff6435), .42f + .1f * sin(2.81f * t));
    DrawRectangle(0, 0, 800, 450, Fade(C(0a1731), .42f));
    // Bleed valves and an asymmetrical network of return channels.
    for (int side = -1; side <= 1; side += 2) {
        float x = side < 0 ? 37 : 757;
        float y = side < 0 ? 250 : 186;
        conduit(V(x, 0), V(x, 451), 31, C(723933));
        for (int j = 0; j < 5; j++) {
            float h = y - 144 + j * 68;
            DrawRectangle(x - 24, h, 48, 11, iron);
            DrawRectangle(x - 24, h + 2, 48, 3, bronze);
        }
        if (side < 0) {
            // Cracked oil gauge and static needle.
            DrawCircle(x, y, 34, iron);
            DrawCircle(x, y, 29, C(af8350));
            DrawCircle(x, y, 26, C(351e34));
            DrawRing(V(x, y), 21, 23, 129, 412, 28, bronze);
            for (int j = 0; j < 12; j++) {
                float a = 2.29f + .437f * j;
                line(navePoint(V(x, y), 16, a), navePoint(V(x, y), 20, a), 1.37f, brass);
            }
            line(V(x, y), navePoint(V(x, y), 22, -.86f + .056f * sinf(9 * t)), 2.7f, C(ef704d));
            DrawCircle(x, y, 5, rust);
        } else {
            // Condenser grille with an uneven backlight.
            DrawRectangle(x - 27, y - 24, 54, 57, iron);
            for (int i = 0; i < 5; i++) {
                float u = x - 17 + 8 * i;
                DrawRectangle(u, y - 19, 5, 45, C(873227));
                DrawRectangle(u, y - 11 + 6 * sinf(t * 4 + i), 4, 26, brass);
            }
            DrawRectangle(x - 30, y - 22, 60, 5, bronze);
            DrawRectangle(x - 30, y + 23, 60, 5, bronze);
        }
        for (int i = 0; i < 48; i++) {
            float f = fmodf(reefNoise(i * 79 + side) + t * (.51f + .56f * reefNoise(i)), 1);
            Vector2 p = V(x + f * (-side * (26 + 83 * reefNoise(i * 319 + side))),
                          y + 34 - 62 * f * (1 - f) + 93 * f * f * reefNoise(i * 37));
            line(p, Vector2Add(p, V(-2 * side, 3)), 1.4f, Fade(SUN, 1 - f));
        }
        ghostLight(V(x, y + 34), 51, C(ff6c17), .41f);
    }
}
static void wreckBackdrop(int stage, float t) {
    if (stage == 0)
        salon(t);
    else if (stage == 1)
        glasshouse(t);
    else
        turbine(t);
    Color shade = stage == 2 ? C(170f25) : C(030f24);
    Color wash = stage == 0 ? C(56d5ff) : stage == 1 ? C(60ffc4) : C(f49a65);
    DrawRectangleGradientV(0, 0, 800, 362, Fade(shade, .36f), Fade(shade, .22f));
    for (int i = 0; i < 10; i++) {
        float x = stage == 0 ? 529 + i * 6 : 810 * reefNoise(173 * i + 35),
              w = 6 + 54 * reefNoise(43 * i);
        float dx = stage == 0 ? -224 : -131;
        x += 11 * sinf(t * .37f + i);
        DrawTriangleGradient(V(x, 36), V(x + dx + 31 * cosf(i), 384), V(x + w, 36),
                             Fade(wash, .139f), Fade(wash, 0), Fade(wash, .046f));
    }
    for (int i = 0; i < 126; i++) {
        int key = 137 * i + stage * 101;
        float y = 411 - fmodf(380 * reefNoise(key) + t * (4 + 16 * reefNoise(key + 9)), 384);
        float x = 800 * reefNoise(key + 28) + 11 * sinf(t * .86f + i + y * .021f);
        if (i % 8 == 1)
            DrawCircleLines(x, y, 1.5f + 2 * reefNoise(key + 7), Fade(wash, .27f));
        else
            DrawCircle(x, y, .39f + .82f * reefNoise(key + 15), Fade(wash, .54f));
    }
    // Recessed lip indicates the perimeter's limits.
    DrawRectangleGradientV(0, 0, 800, 86, shade, Fade(shade, 0));
    DrawRectangleGradientV(0, 383, 800, 67, Fade(shade, 0), shade);
    for (int i = 0; i < 31; i++) {
        float x = 807 * reefNoise(511 * i + stage);
        DrawPoly(V(x, 419), 5 + i % 3, 8 + 21 * reefNoise(i + 7), i * 119, shade);
    }
    line(V(0, 396), V(800, 396), 3, Fade(wash, .43f));
}
static void wreckShelf(int stage, Rectangle r, float t) {
    Color edge = stage == 0 ? C(f3c281) : stage == 1 ? C(79e9bc) : C(f79959);
    Color dark = stage == 0 ? C(563340) : stage == 1 ? C(194952) : C(733731);
    bool vertical = r.width < r.height;
    float x = r.x, y = r.y, w = r.width, h = r.height;
    DrawRectangleRec(r, C(08101f));
    DrawRectangleGradientV(x + 2, y + 2, w - 4, h - 4, dark, C(11182c));
    DrawRectangle(x + 2, y + 2, w - 4, 2, edge);
    DrawRectangle(x + 2, y + h - 4, w - 4, 1, ColorLerp(edge, dark, .57f));
    if (vertical) {
        DrawRectangle(x + 1, y + 1, 2, h - 2, ColorLerp(edge, dark, .45f));
        DrawRectangle(x + w - 3, y + 3, 1, h - 6, ColorLerp(edge, dark, .56f));
    }
    unsigned seed = (int)(x * 91 + y * 131);
    for (int s = 0; s <= 1; s++) {
        float u = x + 6 + s * (w - 12), v = y + 6 + s * (h - 12);
        if (vertical)
            DrawRectangle(x + 1, v - 4, w - 2, 9, dark);
        else
            DrawRectangle(u - 4, y + 1, 9, h - 2, dark);
        DrawCircle(u, v, 3, edge);
        DrawCircle(u, v, 1.64f, INK);
    }
    for (int i = 0; i < 11; i++) {
        float u = x + 11 + (w - 22) * reefNoise(seed + i),
              v = y + 5 + (h - 10) * reefNoise(seed + i + 41);
        line(V(u, v), V(u + 2, v - 2), 1, Fade(edge, .4f));
    }
    if (vertical)
        DrawRectangle(x + 3, y < 110 ? y + h - 4 : y + 2, w - 6, 2, edge);
    Vector2 a = V(x + w * .5f, y + h * .5f);
    if (stage == 0) {
        for (int s = -1; s <= 1; s += 2) {
            float span = s * (vertical ? h : w) * .42f;
            line(a, Vector2Add(a, vertical ? V(0, span) : V(span, 0)), 1.17f, C(987552));
        }
        DrawPoly(a, 4, 6, 0, edge);
        DrawPoly(a, 4, 4, 0, dark);
    } else if (stage == 1) {
        for (int i = 0; i < 4; i++) {
            float u = x + 6 + reefNoise(seed + i * 119) * (w - 12);
            float end = y + h + 7 + 13 * reefNoise(seed + i * 211);
            line(V(u, y + h), V(u + 2 * cosf(i + t), end), 1.66f, C(2b8f7a));
            DrawCircle(u + 2 * cosf(i + t), end, 1.8f, C(9fe8bc));
        }
    } else {
        for (int i = -2; i <= 2; i++) {
            Vector2 p = Vector2Add(a, vertical ? V(0, i * 9) : V(i * 9, 0));
            line(Vector2Add(p, V(-3, 4)), Vector2Add(p, V(3, -4)), 4, C(c88343));
        }
    }
}
