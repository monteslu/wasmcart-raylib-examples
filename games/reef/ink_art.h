#pragma once
static void reefWater(float t) {
    static Shader sh;
    static Texture2D stain;
    static Color pixels[ROWS][COLS];
    if (!sh.id) {
        sh = LoadShader(NULL, "ink.fs");
        Image img = {pixels, COLS, ROWS, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        stain = LoadTextureFromImage(img);
        SetTextureFilter(stain, TEXTURE_FILTER_BILINEAR);
        SetTextureWrap(stain, TEXTURE_WRAP_CLAMP);
    }
    float active = inkTide && mode != TITLE;
    if (active) {
        Color palette[] = {BLANK, wcColor(0), wcColor(1), wcColor(2), wcColor(3)};
        for (int y = 0; y < ROWS; y++)
            for (int x = 0; x < COLS; x++)
                pixels[y][x] = palette[pigment[y][x]];
        UpdateTexture(stain, pixels);
    }
    SetShaderValue(sh, GetShaderLocation(sh, "seconds"), &t, SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "coverage"), &active, SHADER_UNIFORM_FLOAT);
    BeginShaderMode(sh);
    DrawTexturePro(stain, (Rectangle){0, 0, COLS, ROWS}, (Rectangle){0, 0, 800, 450}, V(0, 0), 0,
                   WHITE);
    EndShaderMode();
}
static void tideView(float t) {
    for (int k = 0; k < 64; k++) {
        Spore s = spores[k];
        if (!s.age)
            continue;
        Color c = wcColor(s.owner);
        fluke(Vector2Subtract(s.p, Vector2Scale(s.v, 4)), s.p, s.size * .49f, c);
        bead(s.p, s.size * .45f, c);
    }
    for (int i = 0; i < 4; i++) {
        Diver d = divers[i];
        Color c = wcColor(i);
        emitter(i, d.p, 0, 0, c);
        waves[i] = (Vector4){d.origin.x, d.origin.y, (175 - d.charge) * 4, d.charge > 150};
        if (d.charge > 150) {
            float r = (175 - d.charge) * 4;
            DrawRing(d.origin, r - 2, r, 0, 360, 64, WHITE);
            DrawRing(d.origin, r * .85, r * .85 + 4, 0, 360, 56, Fade(c, .82f));
        }
        for (int j = 1; j < 6; j++) {
            Vector2 p = Vector2Subtract(d.p, Vector2Scale(d.v, j * 1.8f));
            DrawCircleV(p, 11 - j, Fade(c, .48f - j * .07f));
        }
        DrawEllipse(d.p.x, d.p.y + 15, 22, 12, Fade(INK, .54f));
        DrawCircleGradient(d.p, 37, Fade(INK, .98f), BLANK);
        DrawRing(d.p, 24, 25.2f, 0, 360, 44, Fade(MILK, .64f));
        if (human(i) && !hideHud()) {
            float y = d.p.y < 110 ? d.p.y + 35 : d.p.y - 36;
            float sign = y < d.p.y ? 1 : -1;
            DrawPoly(V(d.p.x, y), 3, 8, 90 * sign, INK);
            DrawPoly(V(d.p.x, y), 3, 5, 90 * sign, WHITE);
        }
        raider(i, t);
        if (!hideHud() && bloom[i]) {
            int y = d.p.y < 115 ? d.p.y + 28 : d.p.y - 50;
            int x = Clamp(d.p.x, 43, 757);
            pill(x - 41, y, 82, 18, INK);
            text(moves[i], x, y + 1, 13, c);
        }
    }
    if (hideHud())
        return;
    DrawRectangle(0, 0, 800, 58, Fade(INK, .94f));
    int leader = 0;
    for (int i = 1; i < 4; i++)
        if (divers[i].bank > divers[leader].bank)
            leader = i;
    for (int i = 0; i < 4; i++) {
        Diver d = divers[i];
        Color c = wcColor(i);
        int x = 92 + (i % 2) * 168 + (i / 2) * 448;
        text(TextFormat("P%d   %.1f%%", i + 1, d.bank * 100.f / (COLS * ROWS)), x - 10, 5, 18, c);
        if (leader == i && d.bank)
            DrawPoly(V(x - 69, 15), 4, 5, 0, SUN);
        pill(x - 69, 28, 63, 4, C(37415e));
        pill(x + 1, 28, 63, 4, C(37415e));
        if (d.dash < 81)
            pill(x - 69, 28, 63 * (81 - d.dash) / 81, 4, c);
        if (d.charge < 174)
            pill(x + 1, 28, 63 * (174 - d.charge) / 174, 4, WHITE);
        if (special[i]) {
            pill(x - 68, 40, 134, 9, C(343859));
            if (special[i] < RELOAD - 3)
                pill(x - 68, 40, 134 * (RELOAD - special[i]) / RELOAD, 9, c);
        } else
            cartHint(x, 44, 19, WC_WEST, "", moves[i]);
    }
    text(TextFormat("%02d", (timeLeft + 59) / 60), 400, 5, 29, timeLeft < 360 ? ROSE : WHITE);
    text("INK TIDE", 400, 38, 11, SEA);
}
