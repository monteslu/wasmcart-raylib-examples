static void island(float cx, float z, float s, int i) {
    float h = (i % 5 + 1) * 1.2f;
    DrawCylinderEx(P(cx, -2, z), P(cx, h, z), s * .45f, s, 7, C(97516a));
    DrawCylinderEx(P(cx, h, z), P(cx, h + 1, z), s, s * .88f, 7, C(ffb55d));
    DrawCylinderEx(P(cx, h + 1, z), P(cx, h + 1.5f, z), s * .88f, s * .81f, 7, C(68c692));
    for (int j = 0; j < 3; j++) {
        float a = cx + s * .45f * cosf(j * 2), b = z + s * .45f * sinf(j * 2), top = h + 4 + j * 1.5f;
        DrawCylinderEx(P(a, h + 1, b), P(a, top, b), .3f, .16f, 5, C(5a4763));
        DrawCylinderEx(P(a, h + 2, b), P(a, top + 2, b), 1.6f, 0, 6, j == 0 ? C(1e737a) : C(329c83));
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
    float params[4] = {w, h, distance, altitude};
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
        DrawCylinderEx(tip, P(tip.x - .26f * bank, tip.y - .25f, tip.z + (boosting ? 3.8f : 1.6f)),
                       .055f, .012f, 5, boosting ? SUN : WHITE);
    }
    DrawCylinderEx(keel, nose, .31f, .09f, 8, INK);
    DrawSphereEx(P(x, y + .3f, -path - .29f), .30f, 6, 9, C(2c687d));
    DrawCylinderEx(keel, P(x, y - .18f, keel.z + (boosting ? 1.7f : .32f)), .23f, .065f, 7,
                   boosting ? SUN : SEA);
}
