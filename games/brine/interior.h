#pragma once
// The lower hull is cut away. The engineer moves to the ruptured bulkhead,
// while the pilot stays at the chart table and the rescued divers board aft.
static void sailor(int x, int y, int k, float t, Color coat) {
    int bounce = (int)(1.28f * sinf(t * 3 + k));
    y += bounce;
    line(V(x - 2, y + 3), V(x - 3, y + 9), 3, C(303745));
    line(V(x + 2, y + 3), V(x + 4, y + 9), 3, C(252e38));
    pill(x - 4, y - 4, 9, 10, coat);
    DrawCircle(x, y - 6, 4.51f, C(412633));
    DrawCircle(x, y - 6, 3.8f, C(d3966c));
    DrawEllipse(x, y - 8, 5, 2.73f, C(753439));
    line(V(x - 4, y), V(x - 7, y + 3), 2.1f, coat);
    line(V(x + 3, y), V(x + 6, y + 1 + 2 * sinf(t * 4 + k)), 2.6f, coat);
}
static void submersible(Vector2 p, float t) {
    Expedition *d = &dive;
    int s = d->facing, x = p.x, y = p.y;
    Color brass = C(ac6936), rust = C(6b3831), hatch = C(14202c), glint = C(ffc36e);
    Color lamp = d->quiet ? C(32596a) : d->alarm || d->damage > 53 ? C(ff4c34) : C(98effc);
    float speed = Vector2Length(d->v);
    for (int i = 0; i < 42; i++) {
        float u = fmodf(reefNoise(i + 89) + t * (.18f + .21f * reefNoise(i)), 1);
        float bx = x - s * (86 + u * (41 + speed * 29)),
              by = y + 36 * (reefNoise(i + 235) - .5f) - 23 * u * u;
        DrawCircleLinesV(V(bx, by), 1 + 2.56f * u, Fade(SEA, .29f * (1 - u)));
    }
    line(V(x - s * 63, y), V(x - s * 88, y), 8, hatch);
    for (int i = -1; i <= 1; i += 2) {
        line(V(x - s * 85, y), V(x - s * 91, y + i * 15 * cosf(t * (2 + speed * 3))), 4, brass);
        line(V(x - s * 57, y), V(x - s * 72, y + i * 24), 6, hatch);
    }
    line(V(x - 51, y + 25), V(x + 43, y + 25), 4, hatch);
    line(V(x - 40, y + 26), V(x + 28, y + 26), 1.4f, brass);
    // Conning tower and the antenna cluster.
    int mast = x + s * 16;
    pill(mast - 15, y - 36, 26, 21, hatch);
    pill(mast - 13, y - 35, 21, 16, brass);
    DrawRectangle(mast - 11, y - 31, 17, 3, hatch);
    line(V(mast - 5, y - 34), V(mast - 5, y - 49), 3.4f, C(4f5861));
    line(V(mast - 5, y - 48), V(mast + 6 * s, y - 48), 4.8f, brass);
    DrawCircle(mast + 6 * s, y - 48, 2.5f, lamp);
    line(V(mast + 7, y - 34), V(mast + 7, y - 45), 1.5f, hatch);
    DrawCircle(mast + 7, y - 45, 2.3f, ROSE);
    glow(mast + 7, y - 45, 8 + 4 * sinf(t * 5), ROSE);
    // Pressure shell, longitudinal ribs and a brass rim around the bridge.
    DrawEllipse(x, y, 82, 27, C(08121f));
    enamel(x, y, 79, 24, C(da8240));
    DrawEllipse(x, y + 5, 73, 17, rust);
    pill(x - 55, y - 15, 110, 34, hatch);
    for (int i = -3; i <= 3; i++) {
        int xx = x + i * 15;
        DrawRectangle(xx - 1, y - 19, 3, 38, C(352532));
        DrawCircle(xx, y - 18, 1.15f, glint);
        DrawCircle(xx, y + 18, 1.15f, glint);
    }
    int nose = x + s * 62;
    DrawCircle(nose, y, 16, C(172432));
    DrawCircle(nose, y, 13, brass);
    enamel(nose, y, 10, 10, d->quiet ? C(296378) : C(73cddd));
    DrawCircle(nose + 2 * s, y, 5, lamp);
    int hx = x + s * 77;
    DrawCircle(hx, y + 2, 4, lamp);
    if (!d->quiet)
        glow(hx, y + 2, 29, lamp);
    int back = x - s * 62;
    for (int k = -1; k <= 1; k++)
        line(V(back - 3, y + k * 6), V(back + 3, y + k * 6), 3, hatch);
    for (int i = -1; i <= 1; i += 2) {
        int cx = x + i * 25;
        pill(cx - 24, y - 13, 48, 27, C(3c2d35));
        DrawRectangle(cx - 20, y - 11, 40, 19, C(141d29));
        DrawRectangle(cx - 21, y + 10, 42, 2, brass);
        DrawRectangle(cx - 14, y - 12, 28, 2, lamp);
        for (int j = 0; j < 4; j++) {
            int ux = cx - 17 + 9 * j, h = 3 + 7 * reefNoise(i * 68 + j + 84);
            DrawRectangle(ux, y + 7 - h, 6, h, C(49455a));
            DrawRectangle(ux, y + 7 - h, 4, 1, j % 2 ? ROSE : SEA);
        }
        glow(cx, y - 11, 18, d->alarm ? ROSE : C(f8983a));
    }
    if (d->leak) {
        float height = 5 + 2 * sinf(t * 5);
        DrawRectangle(x - 50, y + 10 - height, 100, height, Fade(C(1385a8), .86f));
        for (int j = 0; j < 9; j++) {
            float u = fmodf(t * 1.67f + .14f * j, 1);
            DrawCircle(x - s * 42 + u * s * 11, y - 10 + u * u * 19, 1.25f, SEA);
        }
    }
    if (d->stage >= 2)
        for (int i = 0; i < 6; i++)
            sailor(x - s * (7 + i * 7), y + 1 + i % 2, i + 5, t, C(ac5346));
    int engineer = x - s * (d->repair ? 42 : 21 + 8 * cosf(t * 1.26f));
    sailor(engineer, y, 3, t, C(f0a841));
    sailor(x + s * 28, y, 2, t, C(2e8398));
    if (d->repair) {
        glow(engineer, y, 16, SUN);
        star(engineer - s * 6, y - 5, 3 + 3 * reefNoise(tick), WHITE);
    }
    if (d->damage > 53)
        glow(x, y, 97, ROSE);
}
static void wreck(Vector2 p, float t) {
    int x = p.x, y = p.y + 79;
    Color shell = C(132532), metal = C(24414e), reed = C(57838a);
    line(V(x - 216, y + 42), V(x + 132, y - 15), 64, shell);
    line(V(x - 235, y + 16), V(x + 166, y - 50), 8, metal);
    line(V(x - 217, y + 17), V(x + 165, y - 47), 2.5f, reed);
    for (int j = -5; j <= 4; j++) {
        int u = x + j * 32, v = y - 6 * j;
        DrawCircle(u, v, 9, C(0b1724));
        DrawCircleLinesV(V(u, v), 8.5f, metal);
        if (j == 3 || j == -1) {
            DrawCircle(u, v, 4, C(ff562c));
            glow(u, v, 19, C(ff572a));
        }
        line(V(u - 23, v - 23), V(u - 16, v + 18), 3, metal);
    }
    int tower = x + 66;
    line(V(tower, y - 41), V(tower - 8, y - 98), 62, shell);
    line(V(tower - 8, y - 98), V(tower - 12, y - 119), 76, metal);
    for (int j = 0; j < 4; j++)
        DrawRectangle(tower - 44 + j * 18, y - 127, 15, 11, j == 1 ? C(d57538) : shell);
    line(V(tower - 12, y - 126), V(tower - 31, y - 223), 5, shell);
    line(V(tower - 84, y - 169), V(tower + 39, y - 189), 4, shell);
    for (int i = 0; i < 3; i++)
        line(V(tower - 28, y - 204), V(x - 202 + i * 72, y + 3 - i * 10), 1.35f, metal);
    glow(tower - 31, y - 223, 13 + 6 * sinf(t * 4), ROSE);
    DrawCircle(tower - 31, y - 223, 2.8f, ROSE);
    text("SABLE", x - 80, y + 33, 14, reed);
}
static void outpost(Vector2 p, float t) {
    int x = p.x, y = p.y + 32;
    Color wall = C(273044), metal = C(465b65);
    for (int j = -1; j <= 1; j += 2) {
        int cx = x + j * 88;
        line(V(cx, y), V(cx, y + 226), 14, wall);
        line(V(cx, y), V(cx + 58 * j, y + 223), 5, metal);
        line(V(cx, y + 22), V(cx - 78 * j, y + 128), 4, metal);
        DrawCircle(cx, y, 45, wall);
        enamel(cx, y, 41, 41, metal);
        DrawCircle(cx, y, 33, C(0a1729));
        DrawCircleLinesV(V(cx, y), 32, C(d58040));
        for (int i = 0; i < 8; i++)
            DrawCircle(cx + 37 * cosf(PI * i / 4), y + 37 * sinf(PI * i / 4), 2, C(c88b55));
        if (dive.stage <= 1)
            for (int i = -1; i <= 1; i++)
                sailor(cx + i * 14, y + 6, i, t, C(f3a042));
        glow(cx, y - 9, 40, dive.stage <= 1 ? ROSE : SEA);
        line(V(cx, y - 43), V(cx + 21 * j, y - 89), 4, metal);
        DrawCircle(cx + 21 * j, y - 89, 3, ROSE);
    }
    pill(x - 51, y - 26, 102, 52, C(151f30));
    text("06", x, y - 19, 24, C(dba16d));
    line(V(x - 43, y + 14), V(x + 43, y + 14), 3, C(ff992e));
}
static void floodgate(Vector2 p) {
    float gap = dive.stage >= 3 ? 182 : 9;
    Color iron = C(243646);
    for (int j = -1; j <= 1; j += 2) {
        float y = p.y + j * gap;
        line(V(p.x, y), V(p.x, y + 364 * j), 92, C(0e1b2b));
        for (int s = -1; s <= 1; s += 2) {
            float x = p.x + s * 37;
            line(V(x, y), V(x, y + 360 * j), 6, C(586262));
            line(V(x + 4, y), V(x + 4, y + 360 * j), 2, C(995134));
            DrawCircle(x, y, 4, SUN);
            glow(x, y, 17, SUN);
        }
        for (int k = 0; k < 6; k++) {
            int u = y + k * j * 49;
            line(V(p.x - 29, u), V(p.x + 29, u + 46 * j), 7, iron);
            line(V(p.x - 29, u), V(p.x + 29, u), 4, iron);
        }
        DrawRectangle(p.x - 47, y - 6, 94, 12, iron);
    }
}
static void escapePod(Vector2 p, float t) {
    float y = p.y + 3 * sinf(t);
    line(V(p.x, y + 31), V(p.x, y - 350), 4, C(75847d));
    DrawEllipse(p.x, y + 27, 76, 14, C(29414b));
    DrawEllipse(p.x, y + 23, 64, 11, C(388080));
    for (int j = -1; j <= 1; j += 2) {
        line(V(p.x + 58 * j, y + 18), V(p.x + 39 * j, y - 52), 9, C(293949));
        glow(p.x + 39 * j, y - 52, 32, SEA);
        DrawCircle(p.x + 39 * j, y - 52, 5, SEA);
    }
    text("LIFT", p.x, y + 14, 14, MILK);
}
static void renderDive(void) {
    underwaterAudio();
    static Shader hadal, maw;
    if (!hadal.id) {
        hadal = LoadShader(NULL, "hadal.fs");
        maw = LoadShader(NULL, "leviathan.fs");
    }
    Expedition *d = &dive;
    float t = (mode == TITLE ? age : tick) / 60.f;
    Vector2 cam = d->camera;
    if (d->damage > 70)
        cam = Vector2Add(cam, V(sinf(t * 81) * 3, cosf(t * 153) * 2));
    Vector2 p = Vector2Subtract(d->p, cam), beast = Vector2Subtract(d->beast, cam);
    Vector2 echo = Vector2Subtract(d->echo, cam);
    Vector4 survey = {cam.x, cam.y, t, d->attack || d->alarm ? 1 : 0};
    Vector4 keel = {p.x, p.y, d->facing, d->quiet ? .045f : 1};
    Vector4 pingState = {echo.x, echo.y, (151 - d->pulse) * 8, Clamp(d->pulse / 53.f, 0, 1)};
    Vector2 contours[21];
    for (int i = 0; i <= 20; i++)
        contours[i] = channel(i * 40 + cam.x);
    SetShaderValue(hadal, GetShaderLocation(hadal, "survey"), &survey, SHADER_UNIFORM_VEC4);
    SetShaderValue(hadal, GetShaderLocation(hadal, "keel"), &keel, SHADER_UNIFORM_VEC4);
    SetShaderValue(hadal, GetShaderLocation(hadal, "sonar"), &pingState, SHADER_UNIFORM_VEC4);
    SetShaderValueV(hadal, GetShaderLocation(hadal, "contours[0]"), contours, SHADER_UNIFORM_VEC2,
                    21);
    BeginShaderMode(hadal);
    DrawRectangle(0, 0, 800, 450, WHITE);
    EndShaderMode();
    for (int i = 0; i < 4; i++) {
        Vector2 q = Vector2Subtract(station[i], cam);
        if (q.x < -290 || q.x > 1080)
            continue;
        if (!i)
            wreck(q, t);
        else if (i == 1)
            outpost(q, t);
        else if (i == 2)
            floodgate(Vector2Add(q, V(151, 0)));
        else
            escapePod(q, t);
        if (i != d->stage)
            continue;
        if (d->scanned || moored()) {
            Color c = d->scanned ? SUN : SEA;
            glow(q.x, q.y, 42, c);
            for (int j = 0; j < 4; j++)
                DrawRing(q, 27, 29, t * 48 + j * 90, t * 48 + j * 90 + 46, 11, c);
            DrawCircleV(q, 4, c);
        }
    }
    for (int i = 0; i < 84; i++) {
        int key = i * 17 + 148;
        float x = fmodf(reefNoise(key) * 4400 + t * 17 - cam.x * .66f + 9000, 930) - 65;
        float y =
            fmodf(reefNoise(key + 5) * 2200 + 10 * sinf(i + t) - cam.y * .27f + 1800, 510) - 22;
        float r = 2.1f + 4.42f * reefNoise(key + 8);
        Color c = Fade(C(071f2a), .64f);
        DrawEllipse(x, y, r, .42f * r, c);
        line(V(x - r * .5f, y), V(x - r * 1.6f, y + 1.8f * sinf(t * 7 + i)), 1.74f, c);
    }
    bool title = mode == TITLE;
    if (title)
        beast = V(510 + 8 * sinf(t), 221 + 9 * cosf(t * .66f));
    Vector4 animal = {beast.x, beast.y, d->heading, t};
    Vector4 intent = {d->attack  ? .97f
                      : title    ? .7f
                      : d->alarm ? .24f + (114 - d->alarm) * .005f
                                 : .09f,
                      title || d->attack ? 1
                      : d->alarm         ? .9f
                      : d->safety        ? .59f
                                         : .19f,
                      d->pulse / 151.f, d->quiet ? 0 : .91f};
    SetShaderValue(maw, GetShaderLocation(maw, "animal"), &animal, SHADER_UNIFORM_VEC4);
    SetShaderValue(maw, GetShaderLocation(maw, "attack"), &intent, SHADER_UNIFORM_VEC4);
    BeginShaderMode(maw);
    DrawRectangle(0, 0, 800, 450, WHITE);
    EndShaderMode();
    if (d->decoy) {
        Vector2 q = Vector2Subtract(d->lure, cam);
        DrawCircleV(q, 5, ROSE);
        DrawRing(q, 8 + tick % 32, 10 + tick % 32, 0, 360, 28, ROSE);
        glow(q.x, q.y, 38, ROSE);
    }
    submersible(p, t);
    if (hideHud())
        return;
    Vector2 q = Vector2Subtract(station[d->stage], cam);
    Vector2 dir = Vector2Subtract(q, p);
    float dist = Vector2Length(dir);
    Vector2 mark = V(Clamp(q.x, 57, 743), Clamp(q.y, 116, 351));
    bool dock = moored() && d->scanned;
    pill(13, 13, 185, 46, Fade(C(071320), .91f));
    text("HULL", 48, 19, 14, MILK);
    for (int j = 0; j < d->maximum; j++)
        DrawRectangle(79 + 21 * j, 21, 18, 10, j < d->hull ? SUN : C(453144));
    text("AIR", 42, 37, 13, SEA);
    DrawRectangle(78, 42, 107, 5, C(233848));
    DrawRectangle(78, 42, 107 * d->air / d->tank, 5, d->leak ? ROSE : SEA);
    pill(600, 13, 187, 46, Fade(C(071320), .91f));
    text(d->quiet ? "SILENT" : d->alarm ? "HUNTED" : "NOISE", 639, 19, 13, d->alarm ? ROSE : MILK);
    DrawRectangle(681, 23, 92, 7, C(313751));
    DrawRectangle(681, 23, d->noise * .92f, 7, d->noise > 60 ? ROSE : SUN);
    text("CELL", 639, 38, 13, SEA);
    DrawRectangle(681, 42, 92 * d->charge / 260, 5, d->lockout ? ROSE : SEA);
    pill(210, 13, 380, 32, Fade(C(071320), .86f));
    text(taskName[d->stage], 400, 20, 17, MILK);
    if (!dock) {
        Vector2 u = Vector2Normalize(dir), v = V(-u.y, u.x);
        Vector2 point = Vector2Add(mark, Vector2Scale(u, 18));
        line(point, Vector2Add(mark, Vector2Scale(v, 6)), 2, SUN);
        line(point, Vector2Subtract(mark, Vector2Scale(v, 6)), 2, SUN);
        text(TextFormat("%d M", (int)dist), mark.x, mark.y - 22, 13, SUN);
    }
    const char *msg = d->attack                   ? "DIVE OR CLIMB"
                      : d->alarm                  ? "GO SILENT OR LAUNCH DECOY"
                      : d->repelled               ? "CONTACT LOST"
                      : d->service                ? "DOCKING"
                      : d->repair                 ? "SEALING HULL"
                      : dock                      ? d->stage==3 ? "HOLD TO SURFACE" : "HOLD TO DOCK AND SWIM"
                      : d->leak                   ? "FLOODING   /   HOLD TO REPAIR"
                      : !d->scanned && dist < 489 ? "PING TO LOCATE"
                      : d->hail                   ? radio[d->stage]
                                                  : "";
    if (msg[0]) {
        pill(123, 69, 554, 28, Fade(INK, .83f));
        text(msg, 400, 74, 15, d->alarm || d->attack || d->leak ? C(ff765b) : MILK);
    }
    if (d->service || d->repair)
        DrawRectangle(333, 97, 135 * (d->service ? d->service / 66.f : d->repair / 94.f), 4, SEA);
    pill(9, 400, 782, 43, Fade(C(04101e), .91f));
    wcHint(94, 421, 23, WC_SOUTH, "", d->pulse ? "Charging" : "Sonar");
    wcHint(281, 421, 23, WC_EAST, "", d->lockout ? "Drained" : "Silent");
    wcHint(493, 421, 23, WC_WEST, "", dock ? "Dock" : TextFormat("Fix x%d", d->parts));
    wcHint(687, 421, 23, WC_NORTH, "", TextFormat("Lure x%d", d->darts));
}
