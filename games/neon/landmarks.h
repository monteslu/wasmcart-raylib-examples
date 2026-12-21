#pragma once

// Each landmark has a different silhouette and an identifying color, giving
// drivers something to navigate by even when the road is out of view.
static Color marinaGlass(unsigned char id) { return (Color){id, 0, 94, 255}; }

static void drum(float x, float z, float y, float h, float bottom, float top, Color c) {
    DrawCylinderEx(P(x, y, z), P(x, y + h, z), bottom, top, 16, c);
}

// The hotel marquee sits at the corner nearest the coastal highway. The letters
// read down the blade from either approach. Each stroke has a luminous core.
static void bladeSign(float x, float z, float t) {
    Color glow = lit(C(ff317d));
    DrawCube(P(x, 12, z), 5, 20, .81f, C(241330));
    for (int i = -1; i <= 1; i += 2) {
        DrawCube(P(x + 2.45f * i, 12, z), .18f, 20, .9f, glow);
        DrawCube(P(x, 12 + 10 * i, z), 5, .15f, .9f, glow);
    }
    static const char *glyphs[] = {"30000333", "000333", "00033330", "00033330000131"};
    for (int i = 0; i < 4; i++) {
        const char *g = glyphs[i];
        float y = 20.9f - 4.93f * i;
        Color c = lit(i == (int)(t * 2) % 6 ? C(ffe780) : C(56ecfa));
        for (int a = 2; g[a]; a += 2) {
            float u = ((g[a - 2] + g[a]) * .5f - '0') - .5f;
            float v = ((g[a - 1] + g[a + 1]) * .5f - '0');
            float w = abs(g[a] - g[a - 2]), h = abs(g[a + 1] - g[a - 1]);
            for (int side = -1; side <= 1; side += 2)
                DrawCube(P(x + side * (u - 1), y - v, z + .44f * side), w + .31f, h + .31f, .12f,
                         c);
        }
    }
}
static void nightClub(float x, float z, float t, bool close) {
    Color rose = lit(C(ff2779)), gold = lit(C(ffae46)), ink = C(191333);
    DrawCube(P(x, 2.5f, z), 39.7f, 5, 39.7f, marinaGlass(41));
    DrawCube(P(x, 5, z), 40, .38f, 40, rose);
    DrawCube(P(x - 3, 16, z - 2), 27, 22, 28, marinaGlass(143));
    DrawCube(P(x - 5, 32, z - 5), 20, 10, 21, marinaGlass(72));
    for (int i = 0; i < 5; i++) {
        float h = 8 + i * 4.53f;
        DrawCube(P(x - 3, h, z - 2), 28.41f, .52f, 29.1f, ink);
        DrawCube(P(x - 3, h + .3f, z - 2), 28.52f, .11f, 29.25f, i == 2 ? gold : rose);
    }
    drum(x - 5, z - 4, 37, 5, 6, 6, ink);
    drum(x - 5, z - 4, 42, 2, 6, 12, rose);
    drum(x - 5, z - 4, 44, 3.5f, 12, 11, marinaGlass(66));
    drum(x - 5, z - 4, 47.5f, 1.3f, 11, 6, gold);
    drum(x - 5, z - 4, 48.8f, 5, 6, 0, ink);
    lamp(P(x - 5, 51, z - 4), P(x - 5, 66, z - 4), .22f, SEA);
    DrawCube(P(x + 14, 6, z + 4), 10.6f, 12, 22, marinaGlass(208));
    if (!close)
        return;
    for (int i = 0; i < 3; i++) {
        DrawCube(P(x + 14, 11.2f + .54f * i, z + 4), 11.4f, .2f, 23.8f, i == 1 ? gold : rose);
        DrawCube(P(x + 14, 4.8f - .42f * i, z + 4), 11.8f, .2f, 23.95f, rose);
    }
    for (int i = 0; i < 6; i++) {
        DrawCube(P(x + 19.41f, 2.1f, z - 5 + 3.4f * i), .56f, 4, .6f, C(342132));
        DrawCube(P(x + 19.71f, 2.1f, z - 5 + 3.4f * i), .08f, 4, .18f, gold);
    }
    bladeSign(x + 16, z + 17.3f, t);
    for (int i = 0; i < 12; i++) {
        float a = i * PI / 6 + t * .56f;
        Vector3 point = P(x - 5 + 12 * cosf(a), 45.5f, z - 4 + 12 * sinf(a));
        DrawSphereEx(point, .41f, 4, 5, lit(i % 2 ? SEA : ROSE));
    }
    // Art deco rays over the entrance.
    for (int i = -4; i <= 4; i++)
        lamp(P(x + 19.6f, 5.5f, z + 3), P(x + 19.6f, 10.8f - .17f * i * i, z + 3 + 2.05f * i),
             .094f, i % 2 ? SUN : ROSE);
}
static void gardenDome(float x, float z, bool close) {
    Color mint = lit(C(26ffb9)), brass = C(d2864f);
    DrawCube(P(x, 1.1f, z), 39, 2.2f, 39, C(143536));
    drum(x, z, 2, 5, 19, 17, marinaGlass(104));
    drum(x, z, 6.94f, .42f, 17.5f, 17.5f, mint);
    DrawSphereEx(P(x, 6, z), 16.84f, 10, 20, C(095e68));
    for (int i = 0; i < 10; i++) {
        float a = i * PI / 5;
        Vector3 prev = P(x + 17 * cosf(a), 6, z + 17 * sinf(a));
        for (int k = 1; k <= 5; k++) {
            float b = k * PI * .1f;
            Vector3 p = P(x + 17 * cosf(a) * cosf(b), 6 + 17 * sinf(b), z + 17 * sinf(a) * cosf(b));
            if (i % 2 == 0)
                lamp(prev, p, .155f, SEA);
            else if (close)
                DrawCylinderEx(prev, p, .24f, .24f, 5, brass);
            prev = p;
        }
    }
    if (close)
        for (int i = -1; i <= 1; i += 2)
            for (int j = -1; j <= 1; j += 2) {
                drum(x + i * 16, z + j * 16, 2, 5.6f, 2.5f, 2.5f, brass);
                DrawSphereEx(P(x + i * 16, 8, z + j * 16), 2.53f, 7, 9, mint);
            }
}
static void skyNeedle(float x, float z, bool close) {
    Color glass = marinaGlass(83), gold = lit(C(ffae38)), shadow = C(3a223d);
    for (int i = -2; i <= 2; i++) {
        float h = 97 - 18 * abs(i);
        DrawCube(P(x + 7 * i, h * .5f, z), 7, h, 29 - 6 * abs(i), glass);
        DrawCube(P(x + 7 * i, h - 1, z), 7.2f, .5f, 30 - 6 * abs(i), gold);
        for (int k = -1; k <= 1; k += 2) {
            DrawCube(P(x + 7 * i, h * .5f, z + k * (14.5f - 3 * abs(i))), .75f, h, .55f, shadow);
            if (close)
                DrawCube(P(x + 7 * i, h * .5f, z + k * (14.9f - 3 * abs(i))), .18f, h, .18f, gold);
        }
    }
    drum(x, z, 97, 14, 3.5f, .22f, shadow);
    lamp(P(x, 99, z), P(x, 119, z), .26f, SUN);
    DrawSphereEx(P(x, 119, z), .71f, 4, 6, lit(ROSE));
    DrawCube(P(x, 5, z), 38, 10, 39, marinaGlass(217));
    DrawCube(P(x, 10, z), 38.7f, .6f, 39.7f, gold);
}
static void arena(float x, float z, float t, bool close) {
    Color purple = lit(C(aa43ff)), dark = C(161b3b);
    drum(x, z, 0, 9, 16, 19.8f, marinaGlass(203));
    drum(x, z, 9, .5f, 19.8f, 20, purple);
    drum(x, z, 9.5f, 5, 20, 17, dark);
    drum(x, z, 14.5f, .45f, 17, 17, lit(C(f090ff)));
    for (int i = 0; i < 24; i++) {
        float a = i * PI / 12, u = cosf(a), v = sinf(a);
        Vector3 root = P(x + 19.75f * u, 10, z + 19.75f * v);
        float h = 2.5f + 2 * sinf(t * 4 + i * 1.7f) + 2.5f * seed(i + 545);
        lamp(root, P(x + 17.4f * u, 10 + h, z + 17.4f * v), .32f, i % 4 ? C(a066ff) : C(ff4cb7));
        if (close && i % 3 == 0)
            DrawCylinderEx(P(x + 16 * u, 0, z + 16 * v), root, .82f, .36f, 7, dark);
    }
    for (int j = -1; j <= 1; j += 2) {
        Vector3 last = P(x - 18, 11, z + j * 6);
        for (int i = 1; i <= 12; i++) {
            float a = i * PI / 12;
            Vector3 p = P(x - 18 * cosf(a), 11 + 19 * sinf(a), z + j * (6 + 4 * sinf(a)));
            DrawCylinderEx(last, p, .56f, .56f, 6, dark);
            lamp(Vector3Add(last, P(0, .52f, 0)), Vector3Add(p, P(0, .52f, 0)), .16f, ROSE);
            last = p;
        }
    }
}
static void steamPlant(float x, float z, bool close) {
    Color pipe = C(37243d), red = lit(C(ff553a));
    DrawCube(P(x, 4, z), 39, 8, 39, marinaGlass(95));
    DrawCube(P(x, 7.88f, z), 39.5f, .38f, 39.5f, red);
    for (int i = -1; i <= 1; i += 2) {
        float a = x + 9.6f * i, b = z + i * 7;
        drum(a, b, 8, 16, 9.5f, 5, C(422746));
        drum(a, b, 24, 9, 5, 6.3f, C(58335b));
        drum(a, b, 33, .52f, 6.4f, 6.4f, red);
        drum(a, b, 33.52f, .1f, 5.8f, 5.8f, pipe);
        for (int j = 0; j < 2; j++) {
            float u = a + 4 * j - 2, v = z - 13 * i, h = 45 + i * 5 + j * 5;
            drum(u, v, 8, h, 2, 1.2f, pipe);
            for (int k = 0; k < 3; k++)
                drum(u, v, h + 3 + 2 * k, .76f, 1.43f, 1.43f, k == 2 ? red : C(b5835b));
        }
        if (close)
            for (int j = 0; j < 4; j++) {
                Vector3 end = P(a - 3.6f + j * 2.4f, 10 + j * 1.2f, z - 16 * i);
                DrawCylinderEx(end, P(end.x, 8, end.z), .72f, .72f, 7, pipe);
                DrawCylinderEx(end, P(end.x, end.y, b), .72f, .72f, 7, C(9b563e));
            }
    }
}
static void skyBridge(float x, float z, bool close) {
    for (int j = -1; j <= 1; j += 2) {
        int h = 56 + 8 * j;
        float u = x + j * 11, v = z + j * 5;
        DrawCube(P(u, h * .5f, v), 15, h, 25, marinaGlass(176 + j * 16));
        DrawCube(P(u, h, v), 16, .7f, 26, lit(SEA));
        DrawCube(P(u, h + 3, v), 11, 6, 18, C(174051));
        for (int k = -1; k <= 1; k += 2) {
            lamp(P(u + 7.6f, 0, v + k * 12.5f), P(u + 7.6f, h, v + k * 12.5f), .21f, SEA);
            if (close)
                lamp(P(u - 7.6f, 0, v + k * 12.5f), P(u - 7.6f, h, v + k * 12.5f), .21f, SEA);
        }
    }
    DrawCube(P(x, 36, z), 14, 7, 11, marinaGlass(132));
    DrawCube(P(x, 32.5f, z), 14, .55f, 12, lit(SEA));
    DrawCube(P(x, 3, z), 39, 6, 39, marinaGlass(86));
}
static bool landmark(int ix, int iz, float time) {
    float x = 64 * ix + 32, z = 64 * iz + 32;
    bool close = Vector2Distance(driver, V(x, z)) < 120;
    if (ix == 2 && iz == 1)
        nightClub(x, z, time, close);
    else if (ix == 1 && iz == -1)
        skyNeedle(x, z, close);
    else if (ix == -2 && iz == -2)
        gardenDome(x, z, close);
    else if (ix == -2 && iz == 1)
        arena(x, z, time, close);
    else if (ix == 0 && iz == 2)
        steamPlant(x, z, close);
    else if (ix == -1 && iz == -3)
        skyBridge(x, z, close);
    else
        return false;
    return true;
}
// The pier is angled toward the starting boulevard. The cars on the rim hang
// vertically as the wheel turns. Only the lighting sequence outruns the axle.
static void pierWheel(float t, float distance) {
    Vector3 center = P(244, 26, -11), tangent = P(.87f, 0, .493f), normal = P(-.493f, 0, .87f);
    Color metal = C(523557), warm = C(ffb03b), pink = C(ff3287), blue = C(34deff);
    DrawCube(P(231, .75f, -13), 54, 1.5f, 10, metal);
    DrawCube(P(244, .75f, -11), 38, 1.56f, 28, metal);
    DrawCube(P(233, 1.44f, -8), 55, .18f, .42f, lit(pink));
    for (int i = -1; i <= 1; i += 2) {
        Vector3 hub = Vector3Add(center, Vector3Scale(normal, i * 2.9f));
        for (int j = -1; j <= 1; j += 2) {
            Vector3 foot = Vector3Add(P(hub.x, 1, hub.z), Vector3Scale(tangent, j * 12));
            DrawCylinderEx(foot, hub, 1.05f, .66f, 7, metal);
            lamp(Vector3Add(foot, Vector3Scale(normal, i)),
                 Vector3Add(hub, Vector3Scale(normal, i)), .19f, blue);
        }
        DrawCylinderEx(center, hub, 3.84f, 3.3f, 11, lit(warm));
        DrawCylinderEx(hub, Vector3Add(hub, Vector3Scale(normal, i * .84f)), 2.68f, 2, 11,
                       lit(pink));
    }
    bool detail = distance < 167;
    Vector3 previous = center;
    for (int i = 0; i <= 36; i++) {
        float a = t * .13f + i * PI / 18;
        Vector3 ray = P(cosf(a) * tangent.x, sinf(a), cosf(a) * tangent.z);
        Vector3 point = Vector3Add(center, Vector3Scale(ray, 21));
        if (i) {
            float phase = t * 2 - i * PI / 6;
            Color c = sinf(phase) > .41f ? blue : cosf(phase) > .3f ? warm : pink;
            lamp(previous, point, .395f, c);
            if (i % 2 == 0) {
                lamp(center, point, .115f, c);
                Vector3 pod = Vector3Add(point, P(0, -1.87f, 0));
                DrawCube(pod, 2.5f, 2.3f, 2.5f, metal);
                DrawCube(pod, 2.62f, 1.03f, 2.62f, lit(c));
                if (detail) {
                    DrawCube(Vector3Add(pod, P(0, 1.22f, 0)), 3.06f, .36f, 3.06f, lit(warm));
                    DrawCylinderEx(pod, point, .27f, .27f, 5, metal);
                }
            }
            if (detail)
                lamp(Vector3Lerp(center, previous, .86f), Vector3Lerp(center, point, .86f), .127f,
                     blue);
        }
        previous = point;
    }
}
static void beacon(float t) {
    float x = 231, z = -86;
    // Weathered basalt around the light. The longer reef reaches out to sea.
    for (int j = 0; j < 19; j++) {
        float a = j * 2.4f, width = 2 + seed(j + 58) * 4, h = 1 + seed(j + 823) * 4;
        float d = 10 + seed(j + 79) * 6;
        Vector3 foot = P(x + d * cosf(a) + 3, -2, z + 1.44f * d * sinf(a));
        Vector3 tip = Vector3Add(foot, P(cosf(a) * 2, h, sinf(a)));
        DrawCylinderEx(foot, tip, width, width * .43f, 4 + j % 3, j % 2 ? C(281b38) : C(43283f));
    }
    drum(x, z, -1, 3, 13, 9, C(381d44));
    drum(x, z, 2, 25, 5, 2.6f, C(dba2cd));
    for (int j = 0; j < 3; j++)
        drum(x, z, 5 + 8 * j, 3.4f, 4.81f - j * .76f, 4.48f - j * .76f, C(aa1841));
    drum(x, z, 27, 1, 3.5f, 4.4f, C(551944));
    drum(x, z, 28, .42f, 4.5f, 4.5f, lit(ROSE));
    drum(x, z, 28.42f, 4, 2.75f, 2.75f, lit(SUN));
    drum(x, z, 32.42f, 3, 4, .25f, C(542446));
    lamp(P(x, 35, z), P(x, 39, z), .15f, ROSE);
    for (int i = 0; i < 7; i++) {
        float a = i * 2 * PI / 7;
        Vector3 p = P(x + 2.9f * cosf(a), 28, z + 2.9f * sinf(a));
        DrawCylinderEx(p, Vector3Add(p, P(0, 5, 0)), .28f, .28f, 5, C(4f3145));
    }
    Vector3 ray = P(cosf(t), 0, sinf(t));
    Vector3 lens = P(x, 30.4f, z);
    DrawCylinderEx(lens, Vector3Add(lens, Vector3Scale(ray, 3.7f)), 1.51f, .96f, 8, lit(WHITE));
}
static void catamaran(float t) {
    float y = .22f * sinf(t * 1.65f), x = 242, z = 127 + 11 * sinf(t * .139f);
    // Twin hulls run across the viewer's sightline. The boom pivots as
    // the cat tacks and each sail bows between the mast and the clew.
    Vector3 mast = P(x, y + 22.7f, z);
    for (int i = -1; i <= 1; i += 2) {
        Vector3 stern = P(x + 7, y, z + 3 * i), bow = P(x - 13, y + .7f, z + 3 * i);
        DrawCylinderEx(stern, bow, 1.08f, .29f, 12, C(eaaed2));
        lamp(Vector3Add(stern, P(0, .87, 0)), Vector3Add(bow, P(0, .34, 0)), .105f, SEA);
        lamp(P(x + 6, y + 1, z + 3 * i), mast, .045f, C(f7ba87));
    }
    DrawCube(P(x, y + .42f, z), 12, .51f, 7, C(212141));
    DrawCube(P(x + 3, y + 1, z), 4.2f, 1.6f, 4, C(602b63));
    DrawCube(P(x + 3, y + 1.54f, z), 4.26f, .45f, 4.03f, lit(SUN));
    DrawCylinderEx(P(x, y, z), mast, .26f, .09f, 10, C(47334a));
    float tack = 1.6f * sinf(t * .8f);
    for (int i = 0; i < 2; i++) {
        Vector3 tip = i ? P(x - .48f, y + 19, z) : mast;
        Vector3 base = P(x - i * .7f, y + 2.2f, z);
        Vector3 clew = P(x + (i ? -12 : 10), y + (i ? 1 : 3), z + (i ? -1 : tack));
        lamp(base, clew, .11f, SUN);
        lamp(clew, tip, .055f, WHITE);
        Vector3 a = base;
        for (int j = 1; j <= 12; j++) {
            float u = j / 12.f;
            Vector3 b = Vector3Lerp(base, clew, u);
            b.z -= sinf(PI * u) * (3.4f + .48f * sinf(t + u * 4));
            Vector3 edge = Vector3Lerp(tip, b, .56);
            Vector3 last = Vector3Lerp(tip, a, .56);
            Color c = i ? C(42b9f4) : j < 5 ? C(ff5441) : j < 8 ? C(ffeaa6) : C(f01b63);
            quad(a, b, edge, last, c);
            quad(last, edge, tip, tip, i ? C(14a6bf) : C(f58222));
            lamp(edge, last, .065f, WHITE);
            a = b;
        }
    }
    lamp(mast, P(x, y + 23.4f, z), .135f, ROSE);
    quad(mast, P(x + 3, y + 22.3f, z + tack), P(x + 3, y + 21.3f, z + tack), P(x, y + 21.7f, z),
         lit(ROSE));
}
static void promenade(float t);
static void seaside(float time) {
    promenade(time);
    Vector2 eye = press.open ? V(flightX, press.coast) : driver;
    float d = Vector2Distance(eye, V(244, -11));
    if (d < 248)
        pierWheel(time, d);
    if (Vector2Distance(eye, V(231, -86)) < 245)
        beacon(time);
    if (Vector2Distance(eye, V(242, 127)) < 203)
        catamaran(time);
}
