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
static int clockLoc, deltaLoc, haloLoc, sceneLoc;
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
#if STYLE != 2 && STYLE != 5 && !defined(REEF_GAME) && !defined(COURT_GAME)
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
    sceneLoc=GetShaderLocation(optics,"scene");
    int style = STYLE;
#ifdef SHOWCASE
    style = 5 + SHOWCASE;
#endif
    SetShaderValue(optics, sceneLoc, &style, SHADER_UNIFORM_INT);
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
#ifdef STORY_ACTIVE
    int scene=STORY_ACTIVE ? (STYLE==1?9:6) : STYLE;
    SetShaderValue(optics, sceneLoc, &scene, SHADER_UNIFORM_INT);
#endif
    SetShaderValue(optics, clockLoc, &t, SHADER_UNIFORM_FLOAT);
    SetShaderValueV(optics, sourcesLoc, sources, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueV(optics, wavesLoc, waves, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueV(optics, huesLoc, hues, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueTexture(optics, haloLoc, highlights[1].texture);
#if defined(CAPTURE_ART) && !defined(SHOWCASE) && !defined(STORY_ACTIVE)
    // Frame the action on a portrait crop, leaving the scoreboard outside.
    const float z=(float[]){1,2.12f,1.36f,1.66f,1.24f,1.24f}[STYLE];
    const float cy=(float[]){0,197,196,206,245,217}[STYLE];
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
static float reefNoise(unsigned k) {
    k ^= k >> 16;
    k *= 0x7feb352du;
    k ^= k >> 15;
    k *= 0x846ca68bu;
    k ^= k >> 16;
    return (k >> 8) * (1.f / 16777216.f);
}
static void seaFan(Vector2 p, unsigned seed, float h, float t) {
    Color hue = ColorLerp(C(38cbb2), C(88ccf5), reefNoise(seed + 17));
    if (reefNoise(seed + 43) > .44f)
        hue = ColorLerp(C(af509e), C(ff9956), reefNoise(seed + 57));
    int branches = 3 + seed % 6;
    for (int i = 0; i < branches; i++) {
        unsigned a = seed + i * 813;
        float bend = (i / (float)(branches - 1) - .5f) * 1.69f;
        float len = h * (.43f + .64f * reefNoise(a + 123));
        Vector2 prev = p;
        for (int j = 1; j <= 5; j++) {
            float u = j * .2f;
            float sway = .19f * sinf(t * 1.3f + seed * .18f + u * 1.77f);
            Vector2 end =
                V(p.x + len * u * (bend + sway), p.y - len * u * (1 - .46f * fabsf(bend)));
            Color c = ColorLerp(C(183451), hue, u);
            line(prev, end, 3.2f - 1.9f * u, c);
            if (j >= 2 && reefNoise(a + j) > .35f) {
                Vector2 bud = Vector2Add(end, V((j % 2 ? 1 : -1) * len * .18f, -.12f * len));
                line(end, bud, 1.27f, c);
                DrawCircleV(bud, 1.17f, hue);
            }
            prev = end;
        }
        DrawCircleV(prev, 1.46f, hue);
        if (i % 3 == 0) {
            glow(prev.x, prev.y, 7, hue);
            DrawCircleV(prev, .88f, MILK);
        }
    }
}
static void ocean(void) {
    float t = GetTime();
#ifdef REEF_GAME
    reefWater(t);
#else
    backdrop();
#endif
    // Light shafts break into different widths as surface ripples drift across them.
    for (int i = 1; i < 16; i++) {
        float x = reefNoise(i * 719) * 905 + 32 * sinf(t * .23f + i);
        float w = 12 + reefNoise(i + 72) * 71;
        DrawTriangleGradient(V(x, 37), V(x - 158, 390), V(x + w, 37), Fade(SEA, .12f), BLANK,
                             Fade(MILK, .048f));
    }
    for (int i = 0; i < 102; i++) {
        unsigned id = 401 * i + 19;
        float y = 460 - fmodf(448 * reefNoise(id) + t * (5 + 17 * reefNoise(id + 2)), 429);
        float x = 800 * reefNoise(id + 11) + 14 * sinf(t + i + y * .08f);
        float r = .76f + reefNoise(id + 29) * 3;
        if (i % 3) {
            DrawCircleLines(x, y, r, Fade(SEA, .43f));
            DrawCircle(x - r * .43f, y - r * .51f, .27f * r, Fade(MILK, .76f));
        } else {
            DrawCircleGradient(V(x, y), r * 3.5f, Fade(SEA, .38f), Fade(SEA, 0));
            DrawCircle(x, y, .5f * r, SEA);
        }
    }
    // Flocks pass each other at different depths. Each fish banks into its turn.
    for (int i = 1; i < 7; i++) {
        float dir = i % 2 ? -1 : 1;
        float phase = t * (14 + reefNoise(137 * i) * 16) + 1361 * reefNoise(87 * i);
        float center = 400 + dir * (fmodf(phase, 1200) - 600);
        float y = 94 + 224 * reefNoise(149 * i) + 16 * sinf(t * .46f + i);
        for (int k = 0; k < 5 + i; k++) {
            unsigned id = i * 914 + k * 23;
            float x = center + dir * (110 * reefNoise(id) - 51 + 8 * sinf(t * .68f + k));
            float z = y + 57 * reefNoise(id + 32) + 5 * sinf(t * 1.72f + k);
            float w = 3 + 8 * reefNoise(id + 64);
            float wave = cosf(t * 7 + k);
            Color c = Fade(C(0c2445), .48f);
            DrawEllipse(x, z, w, .43f * w, c);
            float tail = x - dir * w * 1.46f;
            line(V(tail, z + w * (.36f + .21f * wave)), V(x - dir * w * .7f, z), w * .27f, c);
            line(V(tail, z - w * (.36f - .21f * wave)), V(x - dir * w * .7f, z), w * .27f, c);
            DrawEllipse(x, z - .19f * w, .78f * w, .08f * w, Fade(SEA, .48f));
            DrawCircle(x + dir * .63f * w, z - .06f * w, .1f * w, Fade(SUN, .54f));
        }
    }
    // A slow sea turtle glides behind the playfield.
    float x = 891 - fmodf(t * 13.7f + 231, 977), y = 111 + 18 * sinf(t * .43f);
    Color jade = Fade(C(0c4853), .65f);
    for (int dir = -1; dir <= 1; dir += 2) {
        Vector2 tip = V(x - 16 + 9 * sinf(t * 2), y + dir * (18 + 7 * cosf(t * 2)));
        line(V(x - 6, y), tip, 6, jade);
        line(V(x + 8, y), V(x + 21, y + dir * 11), 4, jade);
    }
    DrawEllipse(x, y, 17, 11, jade);
    DrawEllipse(x - 18, y, 6, 4, jade);
    for (int i = 0; i < 6; i++)
        DrawPoly(V(x + 9 * cosf(i * 1.05f), y + 5 * sinf(i * 1.05f)), 6, 4.1f, 21, Fade(SEA, .23f));
    DrawCircle(x - 20, y - 1, 1, SUN);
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
