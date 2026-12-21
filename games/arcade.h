#pragma once
#include "raylib.h"
#include "raymath.h"
#ifdef SHOWCASE
#include "round.h"
#endif
#include "wc_party.h"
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

// Gameplay and layout use logical units. Raylib rasterizes geometry and text
// directly into the full-resolution targets, including each split-screen view.
enum { SCREEN_W = 1920, SCREEN_H = 1080 };
static int pixels(int units) { return (units * SCREEN_W + 400) / 800; }
static void beginLayout(void) { BeginMode2D((Camera2D){.zoom = SCREEN_W / 800.f}); }
static Font font;
static Music music;
#ifdef SHOWCASE
#include "foley.h"
#elif defined(REEF_GAME)
#include "reef/sound.h"
#elif defined(CIRCUIT_GAME)
#include "circuit/audio.h"
#elif defined(MOTH_GAME)
#include "moth/chimes.h"
#endif
static Sound tones[12];
static bool replaying;
#ifdef MODE_PICKER
static bool matchMode, matchSelected;
static int matchBest;
static Music matchTheme;
#else
#ifdef PARTY
#define matchMode true
#else
#define matchMode false
#endif
#endif
#ifdef RACE_GAME
static bool rescueMode = true;
#define STORY_ACTIVE (rescueMode && !matchMode)
#elif defined(BRINE_GAME)
static bool abyssMode = true;
static bool divingOutside(void);
static float diveMusicVolume(void);
#define STORY_ACTIVE abyssMode
#endif
#ifdef STORY_ACTIVE
static Music storyMusic;
static const char *storyRecords[] = {"story-easy", "story-record", "story-expert", "story-remix"};
#endif
static int best, score, tick, age;
enum { EASY, ARCADE, EXPERT, REMIX };
static int difficulty = ARCADE, medals;
static bool earned;
static const char *tiers[] = {"EASY", "ARCADE", "EXPERT", "REMIX"};
static const char *records[] = {"easy", "record", "expert", "remix"};
#ifdef MODE_PICKER
static const char *matchRecords[] = {"match-easy", "match-record", "match-expert", "match-remix"};
#endif
#ifdef MOTH_GAME
static bool nightFlight;
static int firstGarden, unlocked, perfect;
static const char *starsKey[] = {"stars-easy", "stars", "stars-expert", "stars-remix"};
static const char *checkpoints[] = {"garden-easy", "garden", "garden-expert", "garden-remix"};
#endif
static int readNumber(const char *key) {
    int bytes = 0, value = 0;
    unsigned char *save = LoadFileData(key, &bytes);
    if (save) {
        if (bytes == sizeof value)
            __builtin_memcpy(&value, save, sizeof value);
        UnloadFileData(save);
    }
    return value;
}
static const char *scoreKey(void) {
#ifdef REEF_GAME
    static const char *inkKeys[]={"ink-easy","ink","ink-expert","ink-remix"};
    if(inkTide) return inkKeys[difficulty];
#endif
#ifdef MOTH_GAME
    static const char *flightKeys[] = {"silk-easy", "silk", "silk-expert", "silk-remix"};
    if (nightFlight) return flightKeys[difficulty];
#endif
#ifdef CIRCUIT_GAME
    static const char *bossKeys[] = {"mantis-easy","mantis","mantis-expert","mantis-remix"};
    if (hunt) return bossKeys[difficulty];
#endif
#ifdef STORY_ACTIVE
    if (STORY_ACTIVE) return storyRecords[difficulty];
#endif
    return records[difficulty];
}
static int badgeFor(bool multiplayer) {
#ifdef REEF_GAME
    if(inkTide) return 1 << (difficulty+8);
#endif
#ifdef MOTH_GAME
    if (nightFlight) return 1 << (difficulty + 8);
#endif
#ifdef CIRCUIT_GAME
    if (hunt) return 1 << (difficulty+8);
#endif
#ifdef STORY_ACTIVE
    if (STORY_ACTIVE && !multiplayer) return 1 << (difficulty+8);
#endif
    return 1 << (difficulty + (multiplayer ? 4 : 0));
}
static void readRecords(void) {
    best = readNumber(scoreKey());
#ifdef MODE_PICKER
    matchBest = readNumber(matchRecords[difficulty]);
#endif
#ifdef MOTH_GAME
    unlocked = Clamp(readNumber(checkpoints[difficulty]), 0, 11);
    perfect = readNumber(starsKey[difficulty]);
    firstGarden = 0;
#endif
}

static enum { TITLE, PLAY, PAUSE, END } mode;
static bool hideHud(void) {
#ifdef CAPTURE_ART
    return true;
#else
    return mode == TITLE;
#endif
}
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
#include "scenery.h"
static void finish(const char *reason, bool cleared) {
    mode = END;
    result = reason;
    age = 0;
#ifdef MODE_PICKER
    if (matchMode) {
        if (score > matchBest) {
            matchBest = score;
            SaveFileData(matchRecords[difficulty], &matchBest, sizeof matchBest);
        }
    } else
#endif
        if (score > best) {
        best = score;
        SaveFileData(scoreKey(), &best, sizeof best);
    }
    int badge = badgeFor(matchMode);
    earned = cleared && !(medals & badge);
    if (earned) {
        medals |= badge;
        SaveFileData("medals", &medals, sizeof medals);
    }
    ping(4);
}
#ifdef PARTY
static WcParty party;
static int device(int i) { return party.device[i]; }
static bool human(int i) { return device(i) != WC_CPU; }
static bool primary(int i) { return wcPress(device(i), A, KEY_SPACE); }
static bool secondary(int i) { return wcPress(device(i), B, KEY_X); }
static Vector2 direction(int i) { return V(wcAxis(device(i), false), wcAxis(device(i), true)); }
#endif
#include "prompt.h"
#define wcHint cartHint
#define wcGlyph cartGlyph
static void controls(int y) {
#ifdef MOTH_GAME
    wcHint(190, y, 28, WC_DPAD, "", MOVE);
#else
    wcGlyph(WC_STICK, 133, y, 29, "");
    wcHint(200, y, 28, WC_DPAD, "", MOVE);
#endif
    wcHint(360, y, 28, WC_SOUTH, "", PRIMARY);
    wcHint(565, y, 28, WC_EAST, "", SECONDARY);
}
#ifdef PARTY
static void standings(void);
#endif
#include "menus.h"
#if SHOWCASE == 2
#include "drive_audio.h"
static void renderMirror(void);
#elif SHOWCASE == 4
static bool hydraMusic(void);
static Music battle;
static float fade;
#endif
static void reset(void);
static void step(void);
static void render(void);
#ifdef CAPTURE_ART
static void arrangePrint(void);
#include "lettering.h"
#endif
#ifdef MODE_PICKER
// Return to the same title selection and score as a fresh launch.
static void leaveMatch(void) {
    matchMode = false;
    matchSelected = false;
    wcPartyReset(&party, 4);
    StopMusicStream(matchTheme);
#ifdef RACE_GAME
    rescueMode = true;
    PlayMusicStream(storyMusic);
#else
    PlayMusicStream(music);
#endif
    readRecords();
    reset();
}
#endif
int main(void) {
    InitWindow(SCREEN_W, SCREEN_H, NAME);
    SetTargetFPS(60);
    InitAudioDevice();
    lightInit();
    font = LoadFontEx("russo_one_regular.ttf", 128, NULL, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    music = LoadMusicStream("theme.ogg");
#ifdef STORY_ACTIVE
    storyMusic = LoadMusicStream("story.ogg");
    PlayMusicStream(storyMusic);
#else
    PlayMusicStream(music);
#endif
#if SHOWCASE == 2
    radioInit();
    readAccount(readNumber("port-account"));
    banked=readNumber("vaults")&4095;
#elif SHOWCASE == 4
    battle = LoadMusicStream("hydra.ogg");
#endif
    medals = readNumber("medals") & 4095;
    readRecords();
#ifdef MODE_PICKER
    matchTheme = LoadMusicStream("match.ogg");
#endif
    short sample[6000];
    for (int i = 0; i < 12; i++) {
#if defined(SHOWCASE) || defined(CIRCUIT_GAME) || defined(MOTH_GAME) || defined(REEF_GAME)
        makeCue(sample, i);
#else
        for (int j = 0; j < 6000; j++) {
            float t = j / 24000.f;
            sample[j] =
                10500 * expf(-24 * t) * sinf(2 * PI * 330 * powf(2, i / 12.f) * t + 2 * expf(-65 * t));
        }
#endif
        tones[i] = LoadSoundFromWave((Wave){6000, 24000, 16, 1, sample});
    }
#ifdef PARTY
    wcPartyReset(&party, 4);
#endif
    reset();
    while (!WindowShouldClose()) {
        if (mode == TITLE) {
#ifdef REEF_GAME
            if (wcAnyPress(L,KEY_LEFT)||wcAnyPress(R,KEY_RIGHT)) {
                inkTide=!inkTide;
                readRecords();
                ping(4);
            }
#endif
#ifdef CIRCUIT_GAME
            if (wcAnyPress(L, KEY_LEFT) || wcAnyPress(R, KEY_RIGHT)) {
                hunt = !hunt;
                readRecords();
                ping(4);
            }
#endif
#if SHOWCASE == 2
            if(districtStart<3 && wcAnyPress(GAMEPAD_BUTTON_RIGHT_FACE_LEFT,KEY_C)){
                chooseBike=!chooseBike;
                ping(1);
            }
            int pick=wcAnyPress(R,KEY_RIGHT)-wcAnyPress(L,KEY_LEFT);
            if (pick) {
                // The Wire opens between Skyjack and Pier Payroll. Save bits stay fixed.
                static const int next[] = {1, 2, 3, 4, 0};
                static const int prev[] = {4, 0, 1, 2, 3};
                districtStart = pick > 0 ? next[districtStart] : prev[districtStart];
                ping(4);
            }
#endif
#ifdef STORY_ACTIVE
            int shift=wcAnyPress(R, KEY_RIGHT)-wcAnyPress(L, KEY_LEFT);
            if (!matchMode && shift) {
                bool wasStory=STORY_ACTIVE;
#ifdef RACE_GAME
                int selection=((matchSelected?2:rescueMode?1:0)+3+shift)%3;
                matchSelected=selection==2;
                rescueMode=selection==1;
#else
                abyssMode=!abyssMode;
#endif
                if (wasStory!=STORY_ACTIVE){
                    StopMusicStream(wasStory?storyMusic:music);
                    PlayMusicStream(STORY_ACTIVE?storyMusic:music);
                }
                readRecords();
                reset();
                ping(4);
            }
#endif
            int change = wcAnyPress(D, KEY_DOWN) - wcAnyPress(U, KEY_UP);
            if (change) {
                int count = medals ? 4 : 3;
                difficulty = (difficulty + count + change) % count;
                readRecords();
#ifdef MOTH_GAME
                reset();
#endif
                ping(4 + difficulty);
            }
#ifdef MOTH_GAME
            if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C)) {
                nightFlight = !nightFlight;
                best = readNumber(scoreKey());
                reset();
                ping(8);
            }
            int jump = pressed(R, KEY_RIGHT) - pressed(L, KEY_LEFT);
            if (jump && !nightFlight) {
                firstGarden = (firstGarden + jump + unlocked + 1) % (unlocked + 1);
                reset();
                ping(3);
            }
#endif
        }
#ifdef STORY_ACTIVE
#ifdef RACE_GAME
        UpdateMusicStream(matchMode ? matchTheme : rescueMode ? storyMusic : music);
#else
        if(abyssMode)SetMusicVolume(storyMusic,diveMusicVolume());
        UpdateMusicStream(abyssMode ? storyMusic : music);
#endif
#elif defined(MODE_PICKER)
        UpdateMusicStream(matchMode ? matchTheme : music);
#elif SHOWCASE == 2
        radioTick();
#elif SHOWCASE == 4
        bool boss = mode != TITLE && mode != END && hydraMusic();
        if (boss && fade == 0)
            PlayMusicStream(battle);
        if (boss || fade > 0) {
            fade = Clamp(fade + (boss ? .023f : -.018f), 0, 1);
            SetMusicVolume(music, 1 - fade);
            SetMusicVolume(battle, fade);
            if (fade > 0)
                UpdateMusicStream(battle);
            else
                StopMusicStream(battle);
        }
        UpdateMusicStream(music);
#else
        UpdateMusicStream(music);
#endif
#ifdef PARTY
        bool start = wcAnyPress(START, KEY_ENTER), action = wcAnyPress(A, KEY_SPACE),
             back = wcAnyPress(B, KEY_X);
        bool launch = false;
        if (mode == TITLE) {
#ifdef MODE_PICKER
            if (!matchMode) {
#ifndef RACE_GAME
                if (wcAnyPress(L, KEY_LEFT) || wcAnyPress(R, KEY_RIGHT)) {
                    matchSelected = !matchSelected;
                    ping(4);
                }
#endif
                if (matchSelected && (action || start)) {
                    matchMode = true;
                    wcPartyReset(&party, 4);
                    wcLobbyUpdate(&party);
                    StopMusicStream(music);
                    PlayMusicStream(matchTheme);
                } else if (!matchSelected)
                    launch = action || start;
            } else {
                launch = wcLobbyUpdate(&party);
                if (back && !wcHumans(&party)) {
                    leaveMatch();
                }
            }
#else
            launch = wcLobbyUpdate(&party);
#endif
        }
        if (matchMode && (mode == PLAY || mode == PAUSE) && wcMissing(&party) >= 0) {
            BeginDrawing();
            ClearBackground(INK);
            BeginMode2D((Camera2D){.offset = V(SCREEN_W / 2, SCREEN_H / 2),
                                   .target = V(SCREEN_W / 2, SCREEN_H / 2),
                                   .zoom = SCREEN_W / 800.f});
            wcReconnect(&party);
            EndMode2D();
            EndDrawing();
            continue;
        }
#else
        bool start = pressed(START, KEY_ENTER), action = pressed(A, KEY_SPACE),
             back = pressed(B, KEY_X);
        bool launch = start || action;
#endif
        age++;
#if SHOWCASE == 2
        if (cityInput()) {
            // The map consumed this frame, including any resume or delivery.
        } else
#endif
        if (mode == END && age > 28 && back) {
            mode = TITLE;
            age = 0;
            reset();
        } else if ((mode == TITLE && launch) || (mode == END && age > 28 && (action || start))) {
            for (int i = 0; i < 160; i++)
                sparks[i].life = 0;
            score = tick = age = 0;
            replaying = mode == END;
            mode = PLAY;
            reset();
            ping(7);
        } else if (mode == PLAY && start) {
            mode = PAUSE;
        } else if (mode == PAUSE) {
            if (start || action)
                mode = PLAY;
            else if (back) {
                mode = TITLE;
                age = 0;
                reset();
            }
        } else if (mode == PLAY) {
#if !defined(CAPTURE_ART) || defined(SHOWCASE) || defined(STORY_ACTIVE)
            tick++;
            step();
#endif
        }
#ifdef CAPTURE_ART
        arrangePrint();
#endif
#ifdef PARTY
#ifdef MODE_PICKER
        if (mode == TITLE && !age && matchMode) {
            leaveMatch();
        }
#endif
        if (mode == TITLE && matchMode) {
            if (age == 0)
                wcPartyReset(&party, 4);
            BeginDrawing();
            ClearBackground(INK);
            beginLayout();
            joinScene();
            EndMode2D();
            EndDrawing();
            continue;
        }
#endif
        BeginDrawing();
#ifdef RACE_GAME
        if (matchMode)
            prepareViews();
#endif
#if SHOWCASE == 2
        renderMirror();
#endif
        BeginTextureMode(world);
        ClearBackground(INK);
        beginLayout();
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
        EndMode2D();
        EndTextureMode();
        composite();
        beginLayout();
#ifdef CAPTURE_ART
        if (mode == PAUSE || (mode == PLAY && age >= 24 && !livePhoto))
        {
#ifdef BRINE_GAME
            EndMode2D();
            BeginMode2D((Camera2D){.offset = V(360, 0), .zoom = SCREEN_W / 800.f});
#elif SHOWCASE == 6
            EndMode2D();
            BeginMode2D((Camera2D){.offset = V(-440, 0), .zoom = SCREEN_W / 800.f});
#endif
            printTitle();
        }
#else
#if SHOWCASE == 2
        if (cityOpen)
            cityPanel();
        else {
            overlay();
            radioDisplay();
        }
#else
        overlay();
#endif
#endif
        EndMode2D();
        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
