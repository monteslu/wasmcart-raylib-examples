static void beginFlight(Camera3D cam) {
    static Shader flight;
    static int loc, timeLoc;
    if (!flight.id) {
        flight = LoadShader("flight.vs", "flight.fs");
        loc = GetShaderLocation(flight, "eye");
        timeLoc = GetShaderLocation(flight, "time");
    }
    float time = GetTime();
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(flight);
    SetShaderValue(flight, timeLoc, &time, SHADER_UNIFORM_FLOAT);
    SetShaderValue(flight, loc, &cam.position, SHADER_UNIFORM_VEC3);
}
// Mirror the near shore across sea level. Slightly translucent reflected
// surfaces let the procedural water show through, with no extra framebuffer.
static bool reflectShore;
static void shore(Vector3 a, Vector3 b, float r, float top, int sides, Color c) {
    a.y = fmaxf(a.y, 0);
    if (reflectShore && b.y > .05f) {
        Vector3 m = P(a.x, -a.y - .012f, a.z), n = P(b.x, -b.y - .012f, b.z);
        DrawCylinderEx(n, m, top, r, sides, Fade(c, .61f));
    }
    DrawCylinderEx(a, b, r, top, sides, c);
}
static void beacon(float x, float y, float z) {
    for (int j = 0; j < 5; j++) {
        float base = y + j * 1.1f;
        shore(P(x, base, z), P(x, base + 1.12f, z), 1.14f - j * .1f, 1.04f - j * .1f, 8,
              j % 2 ? ROSE : MILK);
    }
    shore(P(x, y + 5.5f, z), P(x, y + 5.8f, z), 1.08f, 1.08f, 8, INK);
    shore(P(x, y + 5.8f, z), P(x, y + 7, z), .67f, .67f, 8, SUN);
    shore(P(x, y + 7, z), P(x, y + 8, z), 1.04f, 0, 8, ROSE);
}
static float coastalNoise(int seed) {
    unsigned h = (unsigned)(seed + 173) * 374761393u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return (h >> 8) / 16777216.f;
}
static void village(float x, float y, float z, int seed) {
    // An alpine fishing hut with a pitched roof and lit windows.
    float height = 1.25f + .87f * coastalNoise(seed);
    DrawCube(P(x, y + height * .5f, z), 2.7f, height, 2.2f, seed % 2 ? C(f5ac76) : MILK);
    for (int s = -1; s <= 1; s += 2) {
        Vector3 eave = P(x + 1.6f * s, y + height - .09f, z + 1.39f);
        Vector3 ridge = P(x, y + height + 1, z + 1.39f);
        Vector3 a = Vector3Add(eave, P(0, 0, -2.78f)), b = Vector3Add(ridge, P(0, 0, -2.78f));
        Color tile = seed % 2 ? C(9e4241) : C(305d72);
        DrawTriangle3D(eave, ridge, a, tile);
        DrawTriangle3D(a, ridge, eave, tile);
        DrawTriangle3D(ridge, b, a, tile);
        DrawTriangle3D(a, b, ridge, tile);
        DrawTriangle3D(P(x - 1.44f, y + height, z + 1.1f), P(x + 1.44f, y + height, z + 1.1f),
                       P(x, y + height + 1, z + 1.1f), C(ad6246));
        DrawCube(P(x + s * .67f, y + height * .52f, z + 1.14f), .49f, .63f, .13f, INK);
        DrawCube(P(x + s * .67f, y + height * .52f, z + 1.22f), .32f, .51f, .06f, SUN);
    }
    DrawCube(P(x + .76f, y + height + .51f, z - .52f), .35f, 1.14f, .36f, C(93414a));
}
static void island(float cx, float z, float s, int i, bool nearShore) {
    reflectShore = nearShore;
    float h = 1.5f + 9.4f * coastalNoise(i * 17);
    float richness = coastalNoise(i * 81);
    cx += 3.3f * (coastalNoise(i + 53) - .5f);
    z += 6.4f * (coastalNoise(i + 88) - .5f);
    // The central shelf and staggered columns meet the water at sea level.
    shore(P(cx, -1, z), P(cx, h, z), s * 1.04f, s * .79f, 9, C(714356));
    shore(P(cx, h, z), P(cx, h + .45f, z), s * .79f, s * .74f, 9, C(aed869));
    int columns = (matchMode ? 5 : 8);
    for (int k = 0; k < columns; k++) {
        float a = k * 2.4f + i;
        float x = cx + .77f * s * cosf(a), b = z + .77f * s * sinf(a),
              r = s * (.21f + .044f * (k % 3));
        float top = h * (.4f + .21f * ((i + k * 5) % 4));
        shore(P(x, -.5f, b), P(x, top, b), r * 1.32f, r, 5, k % 2 ? C(ae635f) : C(613b60));
        shore(P(x, top, b), P(x, top + .29f, b), r, r * .91f, 5, C(61b274));
        shore(P(x, .018f, b), P(x, .04f, b), r * 1.42f, r * 1.42f, 7, C(9ce2dc));
    }
    if (i == 2 || i == 23 || i == 61)
        beacon(cx, h + .4f, z);
    else if (richness > .56f && nearShore) {
        village(cx, h + .41f, z, i);
        if (s > 6)
            village(cx + (cx > 0 ? -2.9f : 2.9f), h + .36f, z - 1.37f, i + 1);
        float side = cx > 0 ? -1 : 1;
        float px = cx + side * (s + 1.1f);
        DrawCube(P(px, .41f, z + 1), 4.1f, .16f, 1.32f, C(94583c));
        for (int j = 0; j < 3; j++)
            shore(P(px + side * j, 0, z + 1.5f), P(px + side * j, 1.f, z + 1.5f), .083f, .071f, 5,
                  INK);
    }
    int trees = (matchMode ? 3 : 5) + (int)(5 * richness);
    for (int j = 0; j < trees; j++) {
        int key = i * 71 + j;
        float a = 2.41f * j + i, radius = s * (.37f + .31f * coastalNoise(key + 1));
        float x = cx + radius * cosf(a), b = z + radius * sinf(a);
        float top = h + 2.8f + 3.4f * coastalNoise(key + 113), r = .64f + coastalNoise(key + 77);
        shore(P(x, h, b), P(x, top, b), .19f, .08f, 4, C(522841));
        if (coastalNoise(key + 235) > .76f)
            shore(P(x, h + .83f, b), P(x, top, b), r, .05f, 7, C(f37b3e));
        else
            for (int tier = 0; tier < 3; tier++) {
                float y = h + .91f + (top - h) * tier * .255f;
                shore(P(x, y, b), P(x, top + .33f * tier, b), r * (1 - .21f * tier), 0, 6,
                      tier == 0   ? C(144357)
                      : tier == 1 ? C(147063)
                                  : C(6aab52));
            }
    }
    // A handful of hot-air balloons drifting along the headlands.
    if (i == 4 || i == 16 || i == 31 || i == 53 || i == 65) {
        float px = cx * .68f;
        float sky = h + 7.8f + 1.08f * sinf(.022f * tick + i);
        DrawSphereEx(P(px, sky, z), 2.52f, 10, 16, i % 2 ? C(28cdd9) : C(ff6c25));
        DrawCylinderEx(P(px, sky - 3.5f, z), P(px, sky - 1.3f, z), .61f, 2.21f, 12, C(ad364f));
        DrawCylinderEx(P(px, sky - .21f, z), P(px, sky + .28f, z), 2.55f, 2.54f, 16, MILK);
        DrawCube(P(px, sky - 4.2f, z), 1.14f, .79f, .93f, C(6c3a47));
        for (int s = -1; s <= 1; s += 2)
            DrawCylinderEx(P(px + s * .47f, sky - 4, z), P(px + s * .68f, sky - 3, z), .04f, .04f,
                           4, INK);
    }
}
static void horizon(int w, int h, float distance, float altitude, float lateral) {
    static Shader sky;
    static int cameraLoc, azLoc;
    if (!sky.id) {
        sky = LoadShader(NULL, "horizon.fs");
        cameraLoc = GetShaderLocation(sky, "camera");
        azLoc = GetShaderLocation(sky, "azimuth");
    }
    float params[4] = {pixels(w), pixels(h), distance, altitude};
    SetShaderValue(sky, cameraLoc, params, SHADER_UNIFORM_VEC4);
    SetShaderValue(sky, azLoc, &lateral, SHADER_UNIFORM_FLOAT);
    BeginShaderMode(sky);
    DrawRectangle(0, 0, w, h, WHITE);
    EndShaderMode();
}
static void face3(Vector3 a, Vector3 b, Vector3 c, Color color) {
    DrawTriangle3D(a, b, c, color);
    DrawTriangle3D(a, c, b, color);
}
static float jetX, jetY, jetZ, lean, attack;
static Vector3 jetPoint(float x, float y, float z) {
    return P(jetX + x + y * lean, jetY + y - x * lean - z * attack, jetZ + z + y * attack);
}
static void wingPanel(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color col) {
    face3(a, b, c, col);
    face3(c, d, a, col);
}
static void glider(float x, float y, float path, float bank, float climb, Color color,
                   bool boosting) {
    // Project the planform onto the water, opposite the setting sun.
    float sx = x - .67f * y, sz = -path + .41f * y;
    Color shade = Fade(C(082049), .58f - .023f * y);
    face3(P(sx, .026f, sz - 2.5f), P(sx - 2.6f, .026f, sz + 1), P(sx, .026f, sz + .3f), shade);
    face3(P(sx, .026f, sz - 2.5f), P(sx, .026f, sz + .3f), P(sx + 2.6f, .026f, sz + 1), shade);
    jetX = x;
    jetY = y;
    jetZ = -path;
    lean = bank * .41f;
    attack = climb * .18f;
    Color fire = boosting ? C(ff9326) : C(48f6f2);
    for (int s = -1; s <= 1; s += 2) {
        // Swept compound wing with cambered sections and a polished leading edge.
        static const float wing[][4] = {{.11f, .1f, -1.76f, 1.18f},
                                        {.75f, .14f, -1.05f, 1.24f},
                                        {1.31f, .12f, -.61f, 1.23f},
                                        {1.79f, .045f, -.13f, 1.11f},
                                        {2.81f, .32f, .76f, 1.48f}};
        Vector3 old[5] = {0};
        for (int k = 0; k < 5; k++) {
            const float *q = wing[k];
            float dx = s * q[0], dy = q[1], a = q[2], b = q[3];
            Vector3 row[] = {jetPoint(dx, dy, a), jetPoint(dx, dy + .06f, Lerp(a, b, .17f)),
                             jetPoint(dx, dy + .11f, Lerp(a, b, .62f)), jetPoint(dx, dy, b),
                             jetPoint(dx, dy - .13f, Lerp(a, b, .66f))};
            for (int j = 0; j < 5; j++) {
                Color shade = j > 2    ? INK
                              : j == 0 ? MILK
                              : j == 2 ? C(344660)
                              : k == 3 ? WHITE
                                       : color;
                if (k)
                    wingPanel(old[j], row[j], row[(j + 1) % 5], old[(j + 1) % 5], shade);
            }
            for (int j = 0; j < 5; j++)
                old[j] = row[j];
        }
        Vector3 tip = jetPoint(2.81f * s, .32f, 1.47f);
        Vector3 fin = jetPoint(2.92f * s, .88f, 1.56f);
        face3(tip, fin, jetPoint(2.81f * s, .32f, .76f), INK);
        DrawSphereEx(fin, .058f, 4, 5, s < 0 ? ROSE : SEA);
        // Twin canted tails, stabilisers, layered turbines and contrails.
        float dx = s * .91f;
        Vector3 tail = jetPoint(1.23f * s, 1.01f, 1.42f);
        wingPanel(jetPoint(dx, .21f, -.36f), jetPoint(1.11f * s, .98f, 1.04f), tail,
              jetPoint(dx, .18f, 1.32f), color);
        DrawCylinderEx(tail, jetPoint(1.11f * s, .98f, 1.04f), .04f, .06f, 6, WHITE);
        DrawCylinderEx(jetPoint(dx, .14f, -1.16f), jetPoint(dx, .16f, .88f), .092f, .353f, 10, INK);
        DrawCylinderEx(jetPoint(dx, .16f, .89f), jetPoint(dx, .16f, 1.42f), .355f, .274f, 10,
                       C(9cabc4));
        DrawCylinderEx(jetPoint(dx, .16f, 1.42f), jetPoint(dx, .16f, 1.49f), .261f, .26f, 10, INK);
        DrawCylinderEx(jetPoint(dx, .16f, 1.49f), jetPoint(dx, .16f, 1.57f), .202f, .191f, 10,
                       fire);
        DrawCylinderEx(jetPoint(dx, .16f, 1.57f), jetPoint(dx, .16f, boosting ? 3.8f : 2.05f), .14f,
                       .016f, 8, MILK);
        DrawCylinderEx(jetPoint(dx, .16f, 1.57f), jetPoint(dx, .16f, boosting ? 4.72f : 2.71f),
                       .22f, .028f, 9, Fade(fire, .53f));
        for (int i = 0; i < 6; i++) {
            Vector3 next = jetPoint(2.8f * s - bank * i * .13f, .32f - .066f * i,
                                    1.7f + i * (boosting ? .73f : .45f));
            DrawCylinderEx(tip, next, .038f - .005f * i, .031f - .005f * i, 4,
                           Fade(MILK, .74f - i * .12f));
            tip = next;
        }
        for (int i = 0; i < 5; i++)
            DrawCylinderEx(jetPoint(.24f * s, .42f, .28f + i * .13f),
                           jetPoint(.65f * s, .286f, .47f + i * .13f), .023f, .025f, 5, C(232741));
    }
    DrawCylinderEx(jetPoint(0, 0, 1.65f), jetPoint(0, 0, -.43f), .27f, .53f, 12, INK);
    DrawCylinderEx(jetPoint(0, 0, -.43f), jetPoint(0, .05f, -2.66f), .54f, .036f, 12, color);
    DrawCylinderEx(jetPoint(0, 0, 1.65f), jetPoint(0, 0, 1.71f), .24f, .23f, 12, C(9cabc4));
    DrawCylinderEx(jetPoint(0, 0, 1.71f), jetPoint(0, 0, 1.92f), .177f, .133f, 10, fire);
    // A continuous smoked acrylic canopy with silver hoops.
    for (int i = 0; i < 11; i++) {
        float a = i * PI / 11, b = (i + 1) * PI / 11;
        DrawCylinderEx(jetPoint(0, .34f, -.53f - .97f * cosf(a)),
                       jetPoint(0, .34f, -.53f - .97f * cosf(b)), .421f * sinf(a), .421f * sinf(b),
                       12, i == 7 || i == 2 ? C(afbbcd) : C(103c56));
    }
}
