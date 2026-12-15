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
static void island(float cx, float z, float s, int i, bool nearShore) {
    reflectShore = nearShore;
    float h = 1.3f + (i * 17 % 6) * 1.15f;
    // The central shelf and staggered columns meet the water at sea level.
    shore(P(cx, -1, z), P(cx, h, z), s * 1.04f, s * .79f, 9, C(714356));
    shore(P(cx, h, z), P(cx, h + .45f, z), s * .79f, s * .74f, 9, C(aed869));
    int columns = (matchMode ? 5 : 8);
    for (int k = 0; k < columns; k++) {
        float a = k * 2.4f + i;
        float x = cx + .77f * s * cosf(a), b = z + .77f * s * sinf(a), r = s * (.21f + .044f * (k % 3));
        float top = h * (.4f + .21f * ((i + k * 5) % 4));
        shore(P(x, -.5f, b), P(x, top, b), r * 1.32f, r, 5, k % 2 ? C(ae635f) : C(613b60));
        shore(P(x, top, b), P(x, top + .29f, b), r, r * .91f, 5, C(61b274));
        shore(P(x, .018f, b), P(x, .04f, b), r * 1.42f, r * 1.42f, 7, C(9ce2dc));
    }
    if (i % 4 == 1)
        beacon(cx, h + .4f, z);
    for (int j = 0; j < 5; j++) {
        float x = cx + s * .52f * cosf(j * 2.4f + i), b = z + s * .52f * sinf(j * 2.4f + i);
        float top = h + 2.5f + (i * 2 + j) % 4;
        shore(P(x, h, b), P(x, top, b), .24f, .13f, 4, C(522841));
        shore(P(x, h + 1, b), P(x, top + .5f, b), 1.4f, 0, 6, C(116363));
        shore(P(x, h + 1.9f, b), P(x, top + 1.6f, b), 1.03f, 0, 6, j % 2 ? C(1f9876) : C(6fb24c));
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
static void glider(float x, float y, float path, float bank, float climb, Color color, bool boosting) {
    // Project the planform onto the water, opposite the setting sun.
    float sx = x - .67f * y, sz = -path + .41f * y;
    Color shade = Fade(C(082049), .58f - .023f * y);
    face3(P(sx, .026f, sz - 2.5f), P(sx - 2.6f, .026f, sz + 1), P(sx, .026f, sz + .3f), shade);
    face3(P(sx, .026f, sz - 2.5f), P(sx, .026f, sz + .3f), P(sx + 2.6f, .026f, sz + 1), shade);
    Vector3 nose = P(x, y + .3f * climb, -path - 2.5f), keel = P(x, y - .18f, -path + 1.1f);
    Vector3 spine = P(x, y + .34f, -path + .3f);
    for (int j = -1; j <= 1; j += 2) {
        Vector3 tip = P(x + j * 2.48f, y + .22f - j * .84f * bank, -path + .98f);
        Vector3 rear = P(x + j * .65f, y - j * .23f * bank, -path + .64f);
        Vector3 edge = Vector3Lerp(nose, tip, .66f);
        face3(nose, spine, rear, ColorLerp(color, WHITE, .32f));
        face3(nose, edge, rear, MILK);
        face3(edge, tip, rear, color);
        face3(keel, spine, rear, ColorLerp(color, INK, .32f));
        face3(tip, Vector3Add(tip, P(.13f * j, .42f, .1f)), edge, INK);
        Vector3 nacelle = Vector3Lerp(tip, rear, .75f);
        DrawCylinderEx(Vector3Add(nacelle, P(0, 0, -1.2f)), Vector3Add(nacelle, P(0, .1f, .25f)), .09f,
                       .19f, 7, INK);
        DrawCylinderEx(Vector3Add(nacelle, P(0, .1f, .26f)),
                       Vector3Add(nacelle, P(0, .1f, boosting ? 3.5f : 1.3f)), .16f, .01f, 7,
                       boosting ? SUN : SEA);
        face3(nacelle, Vector3Add(nacelle, P(.21f * j, .75f, .4f)), Vector3Add(nacelle, P(0, 0, -1.4f)),
              MILK);
        DrawCylinderEx(tip, P(tip.x - .26f * bank, tip.y - .25f, tip.z + (boosting ? 3.8f : 1.6f)),
                       .055f, .012f, 5, boosting ? SUN : WHITE);
    }
    DrawCylinderEx(keel, nose, .31f, .09f, 8, INK);
    DrawSphereEx(P(x, y + .3f, -path - .29f), .30f, 6, 9, C(2c687d));
    DrawCylinderEx(keel, P(x, y - .18f, keel.z + (boosting ? 1.7f : .32f)), .23f, .065f, 7,
                   boosting ? SUN : SEA);
}
