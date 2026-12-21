#pragma once
// Screen-space emitters in logical pixels. xy is the source, zw depend on the scene.
static Vector4 sources[4], waves[4], hues[4];
static int sourcesLoc, wavesLoc, huesLoc;
static void emitter(int i, Vector2 p, float z, float w, Color c) {
    sources[i] = (Vector4){p.x, p.y, z, w};
    hues[i] = ColorNormalize(c);
}
static Shader optics, blur;
static RenderTexture2D world, highlights[2];
static Texture2D scenery;
static int clockLoc, deltaLoc, haloLoc;
// A reusable shaded sprite. Bake the diffuse band, rim and specular lobe only once.
static Texture2D enamelMap;
static void enamel(float x, float y, float w, float h, Color c) {
    if (!enamelMap.id) {
        Image img = GenImageColor(96, 96, BLANK);
        Color *px = img.data;
        for (int j = 0; j < 96; j++)
            for (int i = 0; i < 96; i++) {
                float u = (i - 47.5f) / 48.f, v = (j - 47.5f) / 48.f;
                float square = u * u + v * v;
                if (square >= 1)
                    continue;
                float z = sqrtf(1 - square);
                float diffuse = Clamp(.62f * z - .36f * u - .7f * v, 0, 1);
                int l = Clamp(108 + 148 * diffuse + 124 * powf(1 - z, 2), 0, 255);
                px[j * 96 + i] = (Color){l, l, Clamp(l + 22 - 30 * diffuse, 0, 255), 255};
            }
        enamelMap = LoadTextureFromImage(img);
        UnloadImage(img);
        SetTextureFilter(enamelMap, TEXTURE_FILTER_BILINEAR);
    }
    DrawTexturePro(enamelMap, (Rectangle){0, 0, 96, 96}, (Rectangle){x - w, y - h, 2 * w, 2 * h},
                   V(0, 0), 0, c);
    DrawEllipse(x - w * .35f, y - h * .52f, w * .26f, h * .115f, Fade(WHITE, .6f));
}
static void helmet(int x, int y, float radius, Color c) {
    DrawCircle(x, y, radius + 2, INK);
    enamel(x, y, radius, radius, c);
    for (int side = -1; side <= 1; side += 2) {
        float px = x + side * radius * .94f;
        pill(px - 3, y - 5, 6, 12, INK);
        DrawCircle(px, y + 1, 2, MILK);
    }
    DrawRing(V(x, y), radius * .79f, radius * .85f, 55, 126, 12, Fade(MILK, .7f));
}
static void lightInit(void) {
#if STYLE != 2
    scenery = LoadTexture("scene.jpg");
    SetTextureFilter(scenery, TEXTURE_FILTER_BILINEAR);
#endif
    blur = LoadShader(NULL, "bloom.fs");
    deltaLoc = GetShaderLocation(blur, "delta");
    optics = LoadShader(NULL, "light.fs");
    clockLoc = GetShaderLocation(optics, "clockTime");
    sourcesLoc = GetShaderLocation(optics, "sources[0]");
    wavesLoc = GetShaderLocation(optics, "waves[0]");
    huesLoc = GetShaderLocation(optics, "hues[0]");
    haloLoc = GetShaderLocation(optics, "halo");
    int style = STYLE;
#ifdef SHOWCASE
    style = 6; // no Sunskip screen-space ocean on land, skies or other water
#endif
    SetShaderValue(optics, GetShaderLocation(optics, "scene"), &style, SHADER_UNIFORM_INT);
    world = LoadRenderTexture(SCREEN_W, SCREEN_H);
    SetTextureFilter(world.texture, TEXTURE_FILTER_BILINEAR);
    for (int i = 0; i < 2; i++) {
        highlights[i] = LoadRenderTexture(SCREEN_W / 4, SCREEN_H / 4);
        SetTextureFilter(highlights[i].texture, TEXTURE_FILTER_BILINEAR);
    }
}
static void blit(Texture2D source, int w, int h) {
    DrawTexturePro(source, (Rectangle){0, 0, source.width, -source.height}, (Rectangle){0, 0, w, h},
                   V(0, 0), 0, WHITE);
}
static void composite(void) {
    for (int i = 0; i < 2; i++) {
        Vector2 delta = i ? V(0, .011f) : V(.006f, 0);
        BeginTextureMode(highlights[i]);
        BeginShaderMode(blur);
        SetShaderValue(blur, deltaLoc, &delta, SHADER_UNIFORM_VEC2);
        blit(i ? highlights[0].texture : world.texture, SCREEN_W / 4, SCREEN_H / 4);
        EndShaderMode();
        EndTextureMode();
    }
    float t = GetTime();
    BeginShaderMode(optics);
    SetShaderValue(optics, clockLoc, &t, SHADER_UNIFORM_FLOAT);
    SetShaderValueV(optics, sourcesLoc, sources, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueV(optics, wavesLoc, waves, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueV(optics, huesLoc, hues, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueTexture(optics, haloLoc, highlights[1].texture);
#if defined(CAPTURE_ART) && !defined(SHOWCASE)
    // Frame the action on a portrait crop, leaving the scoreboard outside.
    const float z=(float[]){1,2.12f,1.36f,1.66f,1.79f,1.43f}[STYLE];
    const float cy=(float[]){0,197,196,206,220,214}[STYLE];
    DrawTexturePro(world.texture,(Rectangle){0,0,SCREEN_W,-SCREEN_H},
                   (Rectangle){SCREEN_W*(1-z)*.5f,SCREEN_H*.5f-cy*z*2.4f,SCREEN_W*z,SCREEN_H*z},
                   V(0,0),0,WHITE);
#else
    blit(world.texture, SCREEN_W, SCREEN_H);
#endif
    EndShaderMode();
}
static void backdrop(void) {
    DrawTexturePro(scenery, (Rectangle){0, 0, scenery.width, scenery.height},
                   (Rectangle){0, 0, 800, 450}, V(0, 0), 0, WHITE);
}
static void ocean(void) {
    float t = GetTime();
    backdrop();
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
    backdrop();
    for (int i = 0; i < 49; i++) {
        float x = 129 + 47 * sinf(t * .45f + i * .7f), y = 272 + i * 1.42f;
        line(V(x - 9, y), V(x + 8, y), 1, Fade(SUN, .21f));
    }
    for (int i = 0; i < 34; i++) {
        float x = fmodf(i * 91 + 14 * t, 850) - 25 + 9 * sinf(i + t), y = fmodf(i * 55 + 8 * t, 450);
        DrawEllipse(x, y, 2 + 1.6f * cosf(t + i), 1.4f, Fade(ROSE, .73f));
    }
}
