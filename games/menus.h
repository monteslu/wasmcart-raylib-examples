#pragma once
static Color accent(void) {
    Color palette[] = {WHITE, C(6fffe0), C(ffbb76), C(ff88ae), C(b897ff), C(ffe194)};
    return palette[STYLE];
}
static void label(const char *str, int x, int y, int maxWidth, int size, Color c) {
    while (MeasureTextEx(font, str, size, 1).x > maxWidth && size > 10)
        size--;
    text(str, x, y, size, c);
}
static void panel(int x, int y, int w, int h, Color color) {
    Rectangle box = {x, y, w, h};
    DrawRectangleRounded(box, .15f, 8, Fade(INK, .91f));
    DrawRectangleRoundedLinesEx(box, .15f, 8, 1, Fade(color, .42f));
}
static void marquee(const char *title, int y, int maximum) {
    int px = 64;
    while (MeasureTextEx(font, title, px, 1).x > maximum)
        px--;
    text(title, 400, y + 4, px, INK);
    text(title, 400, y + 1, px, accent());
    text(title, 400, y - 1, px, WHITE);
}
static void difficultyBar(int y, bool multiplayer) {
    int badge = badgeFor(multiplayer);
    const char *suffix = (medals & badge) ? "CLEARED" : medals ? "REMIX OPEN" : "WIN TO UNLOCK REMIX";
    label(TextFormat("UP / DOWN    %s     |     %s", tiers[difficulty], suffix), 400, y, 640, 16, MILK);
}
static void controlBar(int y) {
    panel(66, y - 24, 668, 49, accent());
    controls(y);
}
#ifdef PARTY
static void joinScene(void) {
    float t = GetTime();
#ifdef CIRCUIT_GAME
    circuitLobby(t);
#else
#ifdef REEF_GAME
    reefLobby(t);
#else
    DrawRectangleGradientV(0, 0, 800, 450, ColorLerp(INK, accent(), .24f), C(080c20));
    glow(400, 50, 420, Fade(accent(), .35f));
    for (int i = 0; i < 140; i++) {
        float x = (i * 179) % 800, y = fmodf(i * 53 + t * (5 + i % 7), 450);
        DrawCircle(x, y, i % 3 == 1 ? 1.5f : .8f, Fade(accent(), .5f));
    }
    for (int j = -9; j < 10; j++)
        line(V(400 + j * 29, 246), V(400 + j * 104, 450), 1, Fade(accent(), .21f));
    for (int j = 0; j < 10; j++)
        DrawRectangle(0, 248 + j * j * 2, 800, 1, Fade(accent(), .18f));
#endif
#ifdef MODE_PICKER
    marquee(NAME "  /  " MATCH_LABEL, 13, 697);
    label(MATCH_RULE, 400, 87, 735, 19, MILK);
#else
#ifdef REEF_GAME
    marquee(NAME, 1, 498);
    wcHint(400,68,22,WC_HORIZONTAL,"",inkTide?"INK TIDE":"PEARL RAID");
#else
    marquee(NAME, 13, 697);
#endif
    label(RULE, 400, 87, 735, 19, MILK);
#endif
    difficultyBar(107, true);
    for (int i = 0; i < 4; i++) {
        int x = 130 + i * 180, d = device(i);
        Color c = wcColor(i);
        panel(x - 81, 127, 162, 145, c);
        if (human(i))
            DrawRectangleRoundedLinesEx((Rectangle){x - 81, 127, 162, 145}, .15f, 8, 2, c);
        glow(x, 176, 54, c);
        float y = 174 + 4 * sinf(2.8f * t + i);
#if defined(REEF_GAME)
        reefPortrait(i, x, y, t);
#elif defined(COURT_GAME)
        courtPortrait(i, x, y, t);
#else
        for (int j = -1; j <= 1; j += 2)
            DrawEllipse(x + 12 * j, y + 19, 9, 5, c);
        DrawCircle(x, y, 24, c);
        pill(x - 18, y - 12, 36, 22, INK);
        for (int j = -1; j <= 1; j += 2)
            pill(x + j * 8 - 2, y - 6, 5, 10, MILK);
#endif
        text(TextFormat("P%d", i + 1), x - 54, 139, 16, c);
        text(d == WC_KEYBOARD ? "KEYBOARD"
             : d == WC_CPU    ? "CPU"
                              : TextFormat("PAD %d", d + 1),
             x, 211, 20, MILK);
        text(human(i) ? "READY" : "OPEN SEAT", x, 242, 14, c);
    }
    wcHint(180, 305, 31, WC_SOUTH, "", "Join");
    wcHint(398, 305, 31, WC_EAST, "", "Leave");
    wcHint(614, 305, 30, WC_START, "", "Play");
    wcHint(180, 343, 23, WC_KEY, "Space", "Join");
    wcHint(398, 343, 23, WC_KEY, "X", "Leave");
    wcHint(614, 343, 23, WC_KEY, "Enter", "Play");
    if (wcSeat(&party, WC_KEYBOARD) >= 0) {
        panel(66, 379, 668, 49, accent());
        wcHint(183, 403, 23, WC_KEY, "Arrows", MOVE);
        wcHint(375, 403, 23, WC_KEY, "Space", PRIMARY);
        wcHint(577, 403, 23, WC_KEY, "X", SECONDARY);
    } else
        controlBar(403);
#ifdef REEF_GAME
    if(inkTide)wcHint(400,370,19,WC_WEST,"","Special / C");
#endif
#endif
}
#endif
#ifdef SHOWCASE
#include "showcase.h"
#endif
#ifdef STORY_ACTIVE
#include "mission_menu.h"
#endif
static void overlay(void) {
#ifdef MOTH_GAME
    if (mode == TITLE) {gardenTitle();return;}
#endif
#ifdef STORY_ACTIVE
    if (mode==TITLE) { missionMenu(); return; }
    if (mode==PAUSE && STORY_ACTIVE) { missionPause(); return; }
#endif
#ifdef SHOWCASE
    if(mode==TITLE) seriesTitle();
    else if(mode!=PLAY) seriesIntermission();
    return;
#endif
    if (mode == PLAY)
        return;
#ifdef REEF_GAME
    if (mode == PAUSE && inkTide) {
        DrawRectangle(0,0,800,450,Fade(INK,.67f));
        panel(55,28,690,394,SEA);
        text("INK TIDE",400,48,36,MILK);
        text("Cover the most reef in 30 seconds.",400,96,21,SEA);
        wcHint(166,153,25,WC_DPAD,"","Paint");
        wcHint(369,153,25,WC_SOUTH,"","Dash");
        wcHint(578,153,25,WC_EAST,"","Pulse");
        text("Dash for a wider trail. Pulse to repaint and push rivals.",400,185,16,WHITE);
        text("Dash into a pulse to parry it and refill your own.",400,211,16,MILK);
        wcHint(400,262,24,WC_WEST,"","Special / C");
        text("Aim with your last direction. The wide bar shows recharge.",400,290,16,MILK);
        text("Arrows swim    /    Space dashes    /    X pulses",400,320,15,SUN);
        wcHint(241,374,27,WC_SOUTH,"","Resume / Space");
        wcHint(547,374,27,WC_EAST,"","Title / X");
        return;
    }
#endif
#ifdef CIRCUIT_GAME
    if (mode == PAUSE) {
        DrawRectangle(0, 0, 800, 450, Fade(INK, .65f));
        panel(54, 29, 692, 392, accent());
        text("HOW TO PLAY", 400, 48, 36, WHITE);
        text(hunt ? "Take down Mantis in 60 seconds."
                  : "Survive the moving lines. Win three rounds.",
             400, 97, 22, SEA);
        wcHint(162, 150, 28, WC_DPAD, "", "Move");
        wcHint(366, 150, 28, WC_SOUTH, "", "Jump");
        wcHint(570, 150, 28, WC_EAST, "", "Dash");
        text("Arrows move    /    Space jumps    /    X dashes", 400, 179, 17, MILK);
        if (hunt) {
            wcHint(400, 222, 25, WC_WEST, "", "Hold to fire  /  C");
            text("Dash into gold shots. Fire while the eye is stunned.", 400, 247, 17, WHITE);
            text("Jump red waves. Drive through mint cells to break the shield.", 400, 275, 17,
                 WHITE);
            text("Touch a fallen teammate to repair them once.", 400, 306, 17, SUN);
        } else {
            text("Jump just before a line reaches you. Dash through it or shove a rival.", 400, 221,
                 17, WHITE);
            text("Three dots are your health. Stars count round wins.", 400, 250, 17, WHITE);
            text("Colored bar = jump ready when full. White bar = dash.", 400, 279, 17, WHITE);
            text("Gold + shields you. Mint II slows the lines and refills both bars.", 400, 308, 17,
                 SUN);
        }
        wcHint(241, 372, 28, WC_SOUTH, "", "Resume / Space");
        wcHint(546, 372, 28, WC_EAST, "", "Title / X");
        return;
    }
#endif
    DrawRectangle(0, 0, 800, 450, Fade(INK, .47f));
    if (mode == TITLE) {
        DrawRectangleGradientV(0, 0, 800, 126, INK, Fade(INK, 0));
        DrawRectangleGradientV(0, 211, 800, 239, Fade(INK, 0), INK);
        marquee(NAME, 47, 715);
#ifdef MODE_PICKER
        panel(116, 132, 568, 54, accent());
        pill(matchSelected ? 406 : 122, 138, 272, 42, accent());
        text(SOLO_LABEL, 258, 147, 22, matchSelected ? WHITE : INK);
        text(MATCH_LABEL, 542, 147, 22, matchSelected ? INK : WHITE);
        wcGlyph(WC_HORIZONTAL, 83, 159, 33, "");
        wcGlyph(WC_KEY, 733, 159, 24, "Arrows");
        panel(38, 202, 724, 40, accent());
        label(matchSelected ? MATCH_RULE : RULE, 400, 212, 702, 19, WHITE);
        if (matchSelected) {
            text("1 - 4 PLAYERS   /   CPU FILL", 400, 284, 22, accent());
            wcHint(265, 351, 32, WC_SOUTH, "", "Join lobby");
            wcHint(531, 351, 27, WC_KEY, "Space", "Join lobby");
        } else {
            controlBar(286);
#ifdef COURT_GAME
            wcHint(400, 324, 20, WC_WEST, "", "Starfall / C");
            wcHint(276, 351, 30, WC_SOUTH, "", PROMPT);
            wcHint(515, 351, 30, WC_START, "", "Two players");
#else
            wcHint(400, 351, 32, WC_SOUTH, "", PROMPT);
#endif
        }
        difficultyBar(377, matchSelected);
        text(TextFormat("BEST   %06d", matchSelected ? matchBest : best), 400, 403, 16, accent());
#else
        panel(98, 130, 604, 41, accent());
        label(RULE, 400, 140, 575, 20, accent());
        difficultyBar(178, false);
        panel(66, 226, 668, 100, accent());
        controls(253);
        wcHint(185, 297, 23, WC_KEY, "Arrows", MOVE);
        wcHint(360, 297, 23, WC_KEY, "Space", PRIMARY);
        wcHint(565, 297, 23, WC_KEY, "X", SECONDARY);
#ifdef COURT_GAME
        wcHint(276, 361, 30, WC_SOUTH, "", PROMPT);
        wcHint(515, 361, 30, WC_START, "", "Two players");
#else
        wcHint(400, 361, 32, WC_SOUTH, "", PROMPT);
#endif
        text(TextFormat("BEST   %06d", best), 400, 403, 16, accent());
#endif
    } else {
        panel(83, 92, 634, 266, accent());
        marquee(mode == PAUSE ? "PAUSED" : result, 121, 584);
        if (mode == PAUSE) {
            label(TIP, 400, 193, 594, 17, accent());
            wcHint(282, 232, 32, WC_SOUTH, "", "Resume");
            wcHint(518, 232, 32, WC_EAST, "", "Title");
            wcHint(282, 293, 25, WC_KEY, "Space", "Resume");
            wcHint(518, 293, 25, WC_KEY, "X", "Title");
        } else {
#ifdef PARTY
            if (matchMode)
                standings();
            else
#endif
                text(TextFormat("SCORE   %d       BEST   %d", score, best), 400, 210, 21, accent());
            if (earned)
                text(difficulty == REMIX ? "REMIX CLEARED" : "MEDAL EARNED   /   REMIX OPEN", 400, 267,
                     15, SUN);
            wcHint(270, 303, 28, WC_SOUTH, "", "Rematch");
            wcHint(525, 303, 28, WC_EAST, "", "Title");
        }
    }
}
