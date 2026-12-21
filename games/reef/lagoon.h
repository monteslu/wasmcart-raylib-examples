#pragma once
#include "cast.h"
#include "ink_art.h"
// Recessed volcanic vents, shelf fungi and branching fans at the edge of
// the playfield. Keep landmarks asymmetrical to help with navigation.
static void garden(float t) {
    ocean();
    DrawRectangleGradientV(0, 90, 800, 360, BLANK, Fade(C(050f2b), .44f));
    for (int i = 0; i < 46; i++) {
        unsigned key = 1171 * i;
        float x = 106 + 591 * reefNoise(key), y = 445 + 12 * reefNoise(key + 2);
        float h = 14 + reefNoise(key + 3) * (6 + 40 * fabsf(cosf(x * .019f)));
        Color shade = ColorLerp(C(224051), C(10132e), reefNoise(key + 8));
        DrawPoly(V(x, y), 5 + i % 4, h * .61f, 48 * i, shade);
        if (reefNoise(key + 21) > .64f)
            seaFan(V(x, y - h * .36f), key + 12, h, t);
    }
    // A rose-coloured anemone in a rocky crevice on the western edge.
    for (int i = 0; i < 13; i++) {
        unsigned k = i * 147;
        float y = 184 + 104 * reefNoise(k + 19);
        DrawPoly(V(-6, y), 7, 9 + 18 * reefNoise(k + 87), i * 71,
                 ColorLerp(C(442956), C(115861), reefNoise(k)));
        Vector2 root = V(3, y);
        float len = 18 + 26 * reefNoise(k + 61);
        Color hue = ColorLerp(C(9b386c), C(ff7a56), reefNoise(k + 37));
        for (int j = 0; j < 9; j++) {
            float bend = .42f * sinf(j * .6f + t * 1.76f + i) + .75f * cosf(i * 2.4f);
            Vector2 tip = Vector2Add(root, V(len * cosf(bend) / 9, len * sinf(bend) / 9 - 1.24f));
            stroke(root, tip, 4.5f - .28f * j, hue);
            root = tip;
        }
        DrawCircleV(root, 2.2f, C(f9c997));
    }
    // On the opposite wall long, translucent kelp fronds bend together.
    for (int i = 0; i < 6; i++) {
        Vector2 stem = V(807, 331 - i * 11);
        int count = 7 + reefNoise(i * 314) * 9;
        Color hue = ColorLerp(C(155367), C(26a38b), reefNoise(i * 297));
        for (int j = 0; j < count; j++) {
            float a = t * .61f + 2.94f * i + .53f * j;
            Vector2 tip = Vector2Add(stem, V(-1.38f + 2.71f * cosf(a), -9));
            stroke(stem, tip, 1.66f, hue);
            float len = 5 + 16 * reefNoise(i * 751 + j * 101);
            fluke(stem, Vector2Add(tip, V(len * (j % 2 ? -1 : 1), -.33f * len + 3 * sinf(a))),
                  len * .19f, hue);
            stem = tip;
        }
    }
    // Pink tube corals between the rocks.
    for (int i = 0; i < 17; i++) {
        unsigned k = i * 73;
        float x = i < 8 ? 164 + 74 * reefNoise(k + 2) : 518 + 64 * reefNoise(k + 4);
        float u = x + 16 * reefNoise(k + 13) - 8, h = 417 + 26 * reefNoise(k + 17);
        Color c = ColorLerp(C(b34b69), C(7f4ba3), reefNoise(k + 8));
        stroke(V(x, 459), V(u, h), 11, c);
        DrawEllipse(u, h, 6.4f, 4, C(ed9463));
        DrawEllipse(u, h, 4, 2, C(462450));
    }
    // A school of drifting luminous jellyfish in the middle distance.
    for (int k = 0; k < 5; k++) {
        float x = 119 + 551 * reefNoise(k * 37 + 1) + 31 * sinf(t * .39f + 7 * k);
        float y = 461 - fmodf(314 * reefNoise(k + 28) + t * (6 + 6 * reefNoise(k)), 450);
        float r = 7 + 12 * reefNoise(k + 93), b = .91f + .15f * sinf(t * 3 + k);
        Color light = k % 2 ? C(43cab4) : C(ae8be4);
        for (int j = -2; j <= 2; j++) {
            Vector2 a = V(x + j * 3, y);
            for (int n = 0; n < 9; n++) {
                Vector2 p = V(a.x + 1.6f * sinf(j * 5 + n * .76f + t * 3), a.y + r * .31f);
                line(a, p, 1.23f, Fade(light, .37f - .031f * n));
                a = p;
            }
        }
        DrawEllipse(x, y, r * b, .78f * r, Fade(light, .27f));
        DrawEllipse(x, y + 3, r * b * .89f, .31f * r, Fade(light, .31f));
        DrawEllipse(x - .3f * r, y - .39f * r, r * .38f, .19f * r, Fade(MILK, .31f));
    }
}
static void reefLobby(float t) {
    garden(t);
    DrawRectangleGradientV(0, 0, 800, 170, Fade(C(06112b), .81f), BLANK);
}
static void pier(int i, float t) {
    Diver d = divers[i];
    Vector2 h = dock(i);
    Color c = wcColor(i);
    bool loaded = haul(&divers[i]) > 0;
    glow(h.x, h.y, loaded ? 72 : 49, c);
    DrawCircleV(h, 36, Fade(INK, .83f));
    DrawRing(h, 33, 35, 0, 360, 55, c);
    for (int j = -3; j <= 3; j++) {
        float a = -PI * .5f + j * .328f;
        Vector2 tip = Vector2Add(h, V(23 * cosf(a), 23 * sinf(a)));
        stroke(Vector2Add(h, V(0, 8)), tip, 7, ColorLerp(INK, c, .53f));
        stroke(Vector2Add(h, V(0, 8)), tip, 1.45f, c);
    }
    DrawEllipse(h.x, h.y + 8, 23, 6, c);
    DrawEllipse(h.x, h.y + 8, 19, 4, INK);
    text(TextFormat("P%d", i + 1), h.x, h.y + 11, 15, MILK);
    if (d.bankTime) {
        float f = 1 - d.bankTime / 78.f;
        DrawRing(h, 36 + 31 * f, 38 + 31 * f, 0, 360, 48, Fade(SUN, 1 - f));
        float x = h.x + (i % 2 ? -1 : 1) * (76 + 18 * f);
        float y = h.y + (i < 2 ? -1 : 1) * (12 + 7 * f);
        if (fabsf(d.p.x - x) < 59 && fabsf(d.p.y - y) < 29) {
            x = h.x;
            y = h.y + (i < 2 ? 1 : -1) * 59;
        }
        pill(x - 32, y - 12, 64, 25, INK);
        text(TextFormat("+%d", d.payout), x, y - 10, 18, SUN);
        for (int j = 0; j < 8; j++) {
            float a = 7 * j + .4f * f;
            Vector2 p = Vector2Lerp(h, V(x, y), f);
            DrawCircle(p.x + 19 * cosf(a) * sinf(PI * f), p.y + 16 * sinf(a) * sinf(PI * f), 2.5f,
                       SUN);
        }
    } else if (loaded) {
        DrawRing(h, 39, 42, 57 * t, 57 * t + 248, 35, SUN);
        Vector2 dir = Vector2Normalize(Vector2Subtract(h, d.p));
        if (Vector2Distance(d.p, h) > 74) {
            Vector2 side = V(-dir.y, dir.x);
            Vector2 q = Vector2Add(d.p, Vector2Scale(dir, 37));
            for (int s = -1; s <= 1; s += 2)
                stroke(
                    q,
                    Vector2Add(Vector2Subtract(q, Vector2Scale(dir, 6)), Vector2Scale(side, 5 * s)),
                    2.66f, c);
        }
    }
}
static void treasure(float t) {
    for (int k = 0; k < 18; k++)
        if (!respawn[k]) {
            Vector2 p = gems[k];
            p.y += 2 * sinf(t * 3.71f + k);
            Color c = k % 6 ? MILK : SUN;
            glow(p.x, p.y, k % 6 ? 21 : 35, c);
            bead(p, k % 6 ? 6.41f : 10, c);
            DrawCircle(p.x - 2, p.y - 2, 1.73f, WHITE);
            if (!(k % 6))
                DrawPoly(p, 5, 4.49f, t * 68, C(da4e3e));
        }
}
static void regal(void) {
    Vector2 p = carrier < 0 ? crown : Vector2Add(divers[carrier].p, V(0, -40));
    if (p.y < 71)
        p.y += 88;
    glow(p.x, p.y, 49, SUN);
    for (int s = -1; s <= 1; s++) {
        Vector2 tip = V(p.x + 14 * s, p.y - 12 + abs(s) * 4);
        stroke(tip, V(p.x + 8 * s, p.y + 6), 7, INK);
        stroke(tip, V(p.x + 8 * s, p.y + 6), 5, SUN);
        DrawCircleV(tip, 2.41f, MILK);
    }
    stroke(V(p.x - 10, p.y + 6), V(p.x + 10, p.y + 6), 6, SUN);
    DrawPoly(p, 4, 5.5f, 0, C(ce244a));
    DrawCircle(p.x - 1, p.y - 2, 1.41f, MILK);
    if (carrier < 0 && !hideHud()) {
        pill(p.x - 23, p.y + 12, 46, 16, INK);
        text(TextFormat("+%d", bounty()), p.x, p.y + 12, 14, SUN);
    }
}
static void render(void) {
    float t = GetTime();
    garden(t);
    if(inkTide){tideView(t);return;}
    treasure(t);
    for (int i = 0; i < 4; i++) {
        Diver d = divers[i];
        Color c = wcColor(i);
        emitter(i, d.p, d.cargo, 0, c);
        waves[i] = (Vector4){d.origin.x, d.origin.y, (175 - d.charge) * 4, d.charge > 150};
        if (d.charge > 150) {
            float r = (175 - d.charge) * 4;
            DrawRing(d.origin, r - 1.61f, r + 1, 0, 360, 62, c);
            DrawRing(d.origin, r * .79f, r * .79f + 1, 0, 360, 62, Fade(MILK, .66f));
        }
        if (!hideHud())
            pier(i, t);
    }
    for (int i = 0; i < 4; i++) {
        Diver d = divers[i];
        if (d.raidTime > 25) {
            Vector2 p = Vector2Lerp(d.raidFrom, d.p, (47 - d.raidTime) / 22.f);
            p.y -= 17 * sinf(PI * (47 - d.raidTime) / 22.f);
            bead(p, 5, ROSE);
        }
        if (Vector2Length(d.v) > 1)
            for (int j = 0; j < 6; j++) {
                Vector2 pos = Vector2Subtract(d.p, Vector2Scale(d.v, 4 + j * 1.9f));
                pos.y += 4 * sinf(t * 7 + j);
                DrawCircleLinesV(pos, 1 + 2 * reefNoise(i * 7 + j), Fade(wcColor(i), .67f));
            }
        raider(i, t);
    }
    if (!crownWait)
        regal();
    if (hideHud())
        return;
    pill(8, 7, 784, 48, Fade(INK, .92f));
    for (int i = 0; i < 4; i++) {
        int x = 93 + (i % 2) * 167 + (i / 2) * 448;
        Color c = wcColor(i);
        Diver d = divers[i];
        text(TextFormat("P%d  %03d", i + 1, d.bank), x - 17, 12, 18, d.bankTime ? SUN : c);
        text(TextFormat("+%d", haul(&divers[i])), x + 47, 15, 13,
             d.cargo || carrier == i ? SUN : C(8193ac));
        pill(x - 58, 39, 55, 6, C(30384e));
        pill(x + 3, 39, 55, 6, C(30384e));
        if (d.dash < 81)
            pill(x - 58, 39, 55 * (81 - d.dash) / 81, 6, c);
        if (d.charge < 174)
            pill(x + 3, 39, 55 * (174 - d.charge) / 174, 6, MILK);
    }
    text(TextFormat("%02d", (timeLeft + 59) / 60), 400, 12, 28, timeLeft < 600 ? ROSE : MILK);
    if (crownWait > 0 && crownWait <= 120 && timeLeft > crownWait) {
        pill(341, 58, 118, 20, INK);
        text(TextFormat("CROWN IN %d", (crownWait + 59) / 60), 400, 60, 14, SUN);
    }
}
