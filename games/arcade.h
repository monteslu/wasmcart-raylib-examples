#pragma once
#include "raylib.h"
#include "raymath.h"
#include <math.h>
#include <stdlib.h>

#define V(x, y) ((Vector2){x, y})
#define C(rgb) GetColor(0x##rgb##ff)
#define INK C(10152a)
#define MILK C(fff6da)
#define SUN C(ffca55)
#define SEA C(60f6df)
#define ROSE C(ff5677)
#define A GAMEPAD_BUTTON_RIGHT_FACE_DOWN
#define B GAMEPAD_BUTTON_RIGHT_FACE_RIGHT
#define START GAMEPAD_BUTTON_MIDDLE_RIGHT
#define L GAMEPAD_BUTTON_LEFT_FACE_LEFT
#define R GAMEPAD_BUTTON_LEFT_FACE_RIGHT
#define U GAMEPAD_BUTTON_LEFT_FACE_UP
#define D GAMEPAD_BUTTON_LEFT_FACE_DOWN

static Font font;
static Music music;
static Sound tones[12];
static int best, score, tick, age;
static enum { TITLE, PLAY, PAUSE, END } mode;
static const char *result;
static bool pressed(int button, int key) {
    return IsGamepadButtonPressed(0, button) || IsKeyPressed(key);
}
static int down(int button, int key) { return IsGamepadButtonDown(0, button) || IsKeyDown(key); }
static float axis(int vertical) {
    float stick = GetGamepadAxisMovement(0, vertical);
    int digital =
        vertical ? down(D, KEY_DOWN) - down(U, KEY_UP) : down(R, KEY_RIGHT) - down(L, KEY_LEFT);
    return digital ? digital : fabsf(stick) > .18f ? stick : 0;
}
static void text(const char *s, int x, int y, int size, Color c) {
    float w = MeasureTextEx(font, s, size, 1).x;
    DrawTextEx(font, s, V(roundf(x - w * .5f), y), size, 1, c);
}
static void pill(int x, int y, int w, int h, Color c) {
    DrawRectangleRounded((Rectangle){x, y, w, h}, .4f, 6, c);
}
static void glow(float x, float y, float size, Color c) {
    DrawCircleGradient(V(x, y), size, Fade(c, .44f), Fade(c, 0));
}
static void line(Vector2 a, Vector2 b, float w, Color c) { DrawLineEx(a, b, w, c); }
static void star(float x, float y, float r, Color c) {
    for (int i = 0; i < 4; i++) {
        float a = i * PI / 2;
        DrawTriangle(V(x + cosf(a) * r, y + sinf(a) * r), V(x + sinf(a) * r, y - cosf(a) * r), V(x, y),
                     c);
    }
}
static void ping(int note) { PlaySound(tones[note % 12]); }
typedef struct {
    Vector2 p, v;
    Color color;
    int life;
} Spark;
static Spark sparks[160];
static void spray(Vector2 p, Color c, int count) {
    static unsigned next;
    for (int i = 0; i < count; i++) {
        float a = i * 2.4f, s = 1 + i % 7 * .46f;
        sparks[next++ % 160] = (Spark){p, V(s * cosf(a), s * sinf(a)), c, 20 + i % 16};
    }
}
static void finish(const char *reason) {
    mode = END;
    result = reason;
    age = 0;
    if (score > best) {
        best = score;
        SaveFileData("record", &best, sizeof best);
    }
    ping(4);
}
static void reset(void);
static void step(void);
static void render(void);
int main(void) {
    InitWindow(800, 450, NAME);
    SetTargetFPS(60);
    InitAudioDevice();
    font = LoadFontEx("russo_one_regular.ttf", 64, NULL, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    music = LoadMusicStream("theme.ogg");
    PlayMusicStream(music);
    int bytes = 0;
    unsigned char *save = LoadFileData("record", &bytes);
    if (save && bytes == sizeof best)
        best = *(int *)save;
    if (save)
        UnloadFileData(save);
    short sample[6000];
    for (int i = 0; i < 12; i++) {
        for (int j = 0; j < 6000; j++) {
            float t = j / 24000.f;
            sample[j] =
                10500 * expf(-24 * t) * sinf(2 * PI * 330 * powf(2, i / 12.f) * t + 2 * expf(-65 * t));
        }
        tones[i] = LoadSoundFromWave((Wave){6000, 24000, 16, 1, sample});
    }
    reset();
    while (!WindowShouldClose()) {
        UpdateMusicStream(music);
        bool start = pressed(START, KEY_ENTER), action = pressed(A, KEY_SPACE);
        age++;
        if (mode == END && age > 28 && (start || action)) {
            mode = TITLE;
            age = 0;
            reset();
        } else if (mode == TITLE && (start || action)) {
            for (int i = 0; i < 160; i++)
                sparks[i].life = 0;
            score = tick = age = 0;
            mode = PLAY;
            reset();
            ping(7);
        } else if (mode == PLAY && start) {
            mode = PAUSE;
        } else if (mode == PAUSE) {
            if (start || action)
                mode = PLAY;
            else if (pressed(B, KEY_X)) {
                mode = TITLE;
                reset();
            }
        } else if (mode == PLAY) {
            tick++;
            step();
        }
        BeginDrawing();
        ClearBackground(INK);
        render();
        for (int i = 0; i < 160; i++) {
            Spark *s = sparks + i;
            if (!s->life)
                continue;
            DrawCircleV(s->p, s->life * .103f, Fade(s->color, s->life / 36.f));
            if (mode != PAUSE) {
                s->life--;
                s->p = Vector2Add(s->p, s->v);
                s->v = Vector2Scale(s->v, .94f);
            }
        }
        if (mode != PLAY) {
            DrawRectangle(0, 0, 800, 450, Fade(INK, .35f));
            pill(83, 110, 634, 230, Fade(INK, .9f));
            text(mode == TITLE ? NAME : mode == PAUSE ? "PAUSED" : result, 400, 130, 52, MILK);
            text(mode == TITLE   ? RULE
                 : mode == PAUSE ? "A   RESUME        B   TITLE"
                                 : TextFormat("SCORE   %d      BEST   %d", score, best),
                 400, 203, 21, SEA);
            text(mode == TITLE   ? KEYS
                 : mode == PAUSE ? "ENTER / START"
                                 : "A    RETURN TO TITLE",
                 400, 241, 17, MILK);
            if (mode == TITLE) {
                text(PROMPT, 400, 286, 23, SUN);
                text(TextFormat("BEST    %d", best), 400, 365, 17, WHITE);
            }
        }
        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
