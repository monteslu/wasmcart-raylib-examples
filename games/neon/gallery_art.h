#pragma once
static void galleryEntrance(void) {
    ShopSide s = {180, 83, 1, 0};
    trimBox(s, 0, 2.51f, 1.41f, 9.43f, 5.12f, .24f, C(130f23));
    trimBox(s, 0, 1.47f, 1.56f, 3.8f, 2.94f, .08f, C(472045));
    shopName(s, "ORCHID", 0, 4, 1.64f, C(ff7fc3));
    for (int i = -1; i <= 1; i += 2) {
        trimBox(s, i * 1.91f, 1.5f, 1.63f, .08f, 3, .1f, lit(SUN));
        trimBox(s, i * .14f, 1.34f, 1.64f, .04f, .78f, .11f, lit(SUN));
    }
    trimBox(s, 0, .11f, 1.71f, 4, .06f, .88f, lit(SEA));
}
static void gem(Vector2 at, bool gone, float t, bool small) {
    float x = at.x, z = at.y;
    DrawCylinder(P(x, 0, z), .64f, .95f, 1.08f, 24, C(272139));
    DrawCylinder(P(x, 1.08f, z), .66f, .67f, .07f, 24, lit(gone ? ROSE : SUN));
    DrawCylinder(P(x, 1.15f, z), .61f, .61f, .012f, 24, C(26192a));
    DrawCylinder(P(x, 8.4f, z), .37f, .23f, 1.6f, 16, C(b68955));
    DrawCylinder(P(x, 8.38f, z), .21f, .21f, .035f, 16, lit(small ? ROSE : SEA));
    if (gone)
        return;
    float r = small ? .45f : .72f;
    Vector3 center = P(x, 1.94f + .096f * sinf(t * 2), z);
    Vector3 crown = Vector3Add(center, P(0, r * .57f, 0)),
            base = Vector3Subtract(center, P(0, r, 0));
    for (int j = 0; j < 9; j++) {
        float a = t * .72f + j * 2 * PI / 9, b = a + 2 * PI / 9;
        Vector3 p = Vector3Add(center, P(cosf(a) * r, 0, sinf(a) * r));
        Vector3 q = Vector3Add(center, P(cosf(b) * r, 0, sinf(b) * r));
        Vector3 u = Vector3Lerp(crown, p, .49f), v = Vector3Lerp(crown, q, .49f);
        u.y = v.y = crown.y;
        Color c = small ? C(ff55de) : C(6dcfff);
        Vector3 cut = Vector3Add(Vector3Lerp(p, q, .5f), P(0, -.22f * r, 0));
        quad(p, cut, q, v, c);
        quad(p, v, u, p, c);
        DrawTriangle3D(crown, v, u, c);
        quad(p, base, cut, p, c);
        quad(q, base, cut, q, c);
        lamp(p, u, .009f, small ? ROSE : SEA);
    }
}
static void galleryScene(bool mirror) {
    static Shader sh;
    if (!sh.id)
        sh = LoadShader("metropolis.vs", "gallery.fs");
    Gallery h = hall;
    float t = h.clock / 60.f;
    float eye = 1.62f + h.height - .86f * h.crouch;
    Vector2 d = facing(h.yaw);
    Camera3D cam = {P(h.p.x, eye, h.p.y), P(h.p.x + d.x, eye + tanf(h.tilt), h.p.y + d.y),
                    P(0, 1, 0), 70, CAMERA_PERSPECTIVE};
    if (mirror) {
        cam.position.y *= -1;
        cam.target.y *= -1;
    } else
        EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(sh);
    Vector4 status = {t, gapCenter(), h.remaining / 60.f, h.hit / 42.f};
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "status"), &status, SHADER_UNIFORM_VEC4);
    if (!mirror) {
        SetShaderValueTexture(sh, GetShaderLocation(sh, "reflection"), wetMirror.texture);
        quad(P(-8, 0, -14), P(8, 0, -14), P(8, 0, 14), P(-8, 0, 14), C(ff00ff));
    }
    DrawCube(P(0, 10.2, 0), 16, .4f, 28, C(151021));
    for (int i = -1; i <= 1; i += 2) {
        DrawCube(P(8.14f * i, 5, 0), .28f, 10, 28, C(00ff00));
        DrawCube(P(0, 5, i * 14.13f), 16, 10, .26f, C(261336));
        lamp(P(7.96f * i, .18f, -14), P(7.96f * i, .18f, 14), .048f, SUN);
        lamp(P(7.96f * i, 7, -14), P(7.96f * i, 7, 14), .078f, C(ff9782));
        for (int j = 0; j < 4; j++) {
            float x = i * (7.85f - .2f * j), z = (float[]){-9.4f, -2.3f, 3.7f, 10.4f}[j];
            DrawCylinder(P(x, 0, z), .18f, .42f, 7, 12, C(905535));
            lamp(P(x - .25f * i, .3f, z), P(x - .25f * i, 6.6f, z), .035f, C(ffbb66));
        }
        float x = gapCenter() + i * 1.62f;
        for (int k = 0; k < 6; k++)
            lamp(P(x, .27f + k * .57f, -7), P(i * 8, .27f + k * .57f, -7), .024f, C(ff1745));
        lamp(P(x, 0, -7), P(x, 3.28f, -7), .046f, ROSE);
        lamp(P(i * 2.12f, 0, 13.87f), P(i * 2.12f, 3.85f, 13.87f), .05f, SEA);
    }
    for (int j = 0; j < 3; j++) {
        float radius = 4.35f + .29f * j;
        Color hue = j == 1 ? C(59233e) : C(d2864e);
        for (int k = 0; k < 60; k++) {
            float a = k * PI / 30, b = (k + 1) * PI / 30;
            lamp(P(radius * cosf(a), 4.48f + radius * sinf(a), -13.89f),
                 P(radius * cosf(b), 4.48f + radius * sinf(b), -13.89f), j == 1 ? .18f : .025f,
                 hue);
        }
    }
    // Slow, individually phased gold leaf particles above the display.
    for (int i = 0; i < 108; i++) {
        float a = seed(i + 50) * 6.28f + t * (.08f + .07f * seed(i + 425));
        float r = 1.28f + 4 * seed(i + 812);
        float y = 1.2f + 6.8f * seed(i + 347) + .24f * sinf(t + a);
        Vector3 q = P(cosf(a) * r, y, -10 + 2.7f * sinf(a));
        DrawCube(q, .015f + .046f * seed(i + 61), .04f, .026f, lit(SUN));
    }
    shopName((ShopSide){0, 14, 0, -1}, "EXIT", 0, 4.83f, .23f, SEA);
    DrawCube(P(0, 1.92f, 13.97f), 4.15f, 3.84f, .1f, C(176774));
    if (h.taken) {
        float drop = 3.83f * (1 - Clamp(h.remaining / 360.f, 0, 1));
        if (drop > .01f) {
            DrawCube(P(0, 3.85f - drop * .5f, 13.81f), 4.23f, drop, .09f, C(7b5175));
            lamp(P(-2.12f, 3.85f - drop, 13.72f), P(2.12f, 3.85f - drop, 13.72f), .07f, ROSE);
        }
    }
    lamp(P(-8, .46f, 6), P(8, .46f, 6), .038f, C(ff8217));
    lamp(P(-8, 1.28f, 1), P(8, 1.28f, 1), .043f, C(23bbff));
    // An illuminated kinetic sculpture of a flower behind the main case.
    for (int i = 0; i < 13; i++) {
        float a = i * 2.4f + t * .092f, r = 1.64f + .16f * i;
        Vector3 prev = P(0, 4.5f, -13);
        for (int j = 1; j <= 21; j++) {
            float u = j * PI / 21, dr = r * sinf(u), b = a + .48f * cosf(u);
            Vector3 p = P(dr * cosf(b), 4.5f + dr * sinf(b), -13 + .88f * sinf(u * 2 + a));
            lamp(prev, p, .046f, i < 6 ? SUN : i < 10 ? C(ff339a) : C(8948ff));
            prev = p;
        }
    }
    gem(jewel, h.taken, t, false);
    gem(ruby, h.extra, t, true);
    EndShaderMode();
    EndMode3D();
    if (mirror)
        return;
    beginLayout();
    driveLevel = 0;
    if (mode != PLAY)
        return;
    pill(18, 17, 226, 61, Fade(INK, .91f));
    seriesLeft("ORCHID  /  07", 32, 27, 16, 2, SUN);
    seriesLeft(h.taken ? TextFormat("EXIT    %.1f S", h.remaining / 60.f) : "LIFT THE DIAMOND", 32,
               49, 16, 1, WHITE);
    pill(584, 17, 198, 60, Fade(INK, .91f));
    text(TextFormat("ALARMS   %d / 3", h.strikes), 683, 26, 16, h.strikes ? ROSE : WHITE);
    text(TextFormat("$%d", galleryValue()), 683, 48, 16, SEA);
    bool take = !h.taken && Vector2Distance(h.p, jewel) < 3.35f;
    bool bonus = h.taken && !h.extra && Vector2Distance(h.p, ruby) < 3.25f;
    bool exit = atExit();
    float z = h.p.y;
    bool leaving = exit && (h.taken || cosf(h.yaw) < 0);
    bool gap = h.taken ? z < -6.55f : z < -1.5f && z > -7.45f;
    bool duck = h.taken ? z < 1.48f : z <= 5.54f;
    pill(220, 385, 360, 40, Fade(INK, .88f));
    if (h.hit)
        text("BEAM TRIPPED", 400, 396, 16, ROSE);
    else if (take || bonus || leaving)
        cartHint(400, 405, 23, WC_KEY, "R/F",
                 take      ? "Take diamond"
                 : bonus   ? "Take ruby  +$2800"
                 : h.taken ? "Escape"
                           : "Leave");
    else if (h.notice)
        text("Move closer to the case", 400, 396, 16, WHITE);
    else if (gap)
        text("Pass through the moving gap", 400, 396, 16, WHITE);
    else if (!h.taken && z < -7.45f)
        text("Approach the diamond", 400, 396, 16, SEA);
    else if (h.taken && z > 6.5f)
        text("Reach the exit doors", 400, 396, 16, SEA);
    else if (h.taken && !h.extra && z < -2.4f)
        text("Ruby on the west wall   +$2800", 400, 396, 16, SUN);
    else
        cartHint(400, 405, 23, duck ? WC_WEST : WC_EAST, "",
                 duck ? "C   Hold to duck under blue" : "X   Jump the amber beam");
}
