#pragma once
static Shader optics;
static RenderTexture2D world;
static void lightInit(void) {
    optics = LoadShader(NULL, "light.fs");
    int style = STYLE;
    SetShaderValue(optics, GetShaderLocation(optics, "scene"), &style, SHADER_UNIFORM_INT);
    world = LoadRenderTexture(800, 450);
    SetTextureFilter(world.texture, TEXTURE_FILTER_BILINEAR);
}
static void composite(void) {
    float t = GetTime();
    SetShaderValue(optics, GetShaderLocation(optics, "clockTime"), &t, SHADER_UNIFORM_FLOAT);
    BeginShaderMode(optics);
    DrawTextureRec(world.texture, (Rectangle){0, 0, 800, -450}, V(0, 0), WHITE);
    EndShaderMode();
}
static void ocean(void) {
    float t = GetTime();
    DrawRectangleGradientV(0, 0, 800, 450, C(07889e), C(0d1133));
    // Three layers of basalt, gorgonians and drifting shoals.
    for (int i = 0; i < 58; i++) {
        int x = i * 151 % 860 - 24, y = 435 - (i * i * 37 % 190);
        Color rock = i % 2 ? C(11304c) : C(102742);
        DrawTriangle(V(x - 75, 450), V(x + 64, 450), V(x + 13, y), rock);
        for (int j = -1; j < 2; j++) {
            Vector2 base = V(x, 452);
            for (int k = 0; k < 6; k++) {
                Vector2 tip =
                    V(x + j * 4 * k + 7 * sinf(t * .72f + i + k * .6f), 432 - k * (12 + i % 13));
                line(base, tip, 9 - k, rock);
                base = tip;
            }
        }
    }
    for (int i = 0; i < 49; i++) {
        float x = fmodf(893 + i * 81 - t * (6 + i % 5), 900) - 40,
              y = 82 + i * 145 % 280 + 10 * sinf(t + i);
        DrawCircleLines(x, y, 1 + i % 4, Fade(SEA, .38f));
    }
    for (int i = 0; i < 32; i++) {
        float x = fmodf(t * (20 + i % 4) + i * 51, 900) - 60,
              y = 102 + (i % 3) * 103 + 28 * sinf(i * 71 + t * .7f);
        Color c = Fade(INK, .37f);
        DrawEllipse(x, y, 9, 3, c);
        DrawTriangle(V(x - 7, y), V(x - 15, y - 5), V(x - 15, y + 5), c);
    }
}
static void gardenSky(float t) {
    DrawRectangleGradientV(0, 0, 800, 450, C(181437), C(055356));
    glow(127, 120, 123, C(f8bd81));
    DrawCircle(127, 120, 46, C(ffe8b5));
    for (int layer = 0; layer < 3; layer++) {
        Color c = layer == 0 ? C(38526a) : layer == 1 ? C(19334d) : C(0c2137);
        for (int j = 0; j < 32; j++) {
            int x = j * 28, y = 223 + layer * 69 + 31 * sinf(j * .52f + layer) + 17 * cosf(j * .86f);
            DrawTriangle(V(x - 82, 450), V(x + 89, 450), V(x, y), c);
            for (int k = 0; k < 4; k++)
                DrawTriangle(V(x - 17, y + 18 * k), V(x + 17, y + 18 * k), V(x, y - 52 + 18 * k), c);
        }
    }
    for (int side = -1; side <= 1; side += 2)
        for (int i = 0; i < 9; i++) {
            Vector2 base = V(400 + side * (395 - i * 17), 460);
            for (int k = 0; k < 11; k++) {
                Vector2 tip = V(base.x + side * (4 * cosf(k * .54f + i) - 2), base.y - 11 - i % 4 * 5);
                Color c = ColorLerp(C(07504c), C(52b99c), k * .07f);
                line(base, tip, 3, c);
                Vector2 leaf =
                    V(tip.x + (k % 2 ? 1 : -1) * (18 - k * .6f) + 3 * sinf(t + i), tip.y - 13);
                DrawTriangle(base, tip, leaf, c);
                DrawTriangle(tip, base, leaf, c);
                base = tip;
            }
            if (i % 3 == 0) {
                glow(base.x, base.y, 34, SUN);
                DrawCircleV(base, 5, SUN);
            }
        }
}
