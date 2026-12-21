#pragma once
#include "wreck.h"
#include "diver.h"

static void liveBell(Vector2 p, int id, float t) {
    Color hue = id ? C(ff683c) : C(ff368a);
    float k = sinf(t * 5.1f + id), width = 17 + k * 3;
    glow(p.x, p.y, 38, hue);
    for (int j = -2; j <= 2; j++) {
        Vector2 prev = V(p.x + j * 5, p.y - 2);
        for (int i = 1; i <= 8; i++) {
            float d = i * (j == 1 ? 3.6f : 2.65f);
            Vector2 tip = V(p.x + j * 5 + sinf(t * 4 - j + d * .29f) * d * .22f, p.y - 2 + d);
            line(prev, tip, i > 5 ? 1 : 1.7f, Fade(j ? hue : MILK, .84f - i * .058f));
            prev = tip;
        }
    }
    DrawEllipse(p.x, p.y - 5, width, 12 - k * 2, Fade(hue, .8f));
    DrawEllipse(p.x, p.y, width, 4, ColorLerp(hue, INK, .65f));
    DrawEllipseLines(p.x, p.y, width, 4, WHITE);
    DrawEllipse(p.x - 5, p.y - 11, 5, 2, Fade(WHITE, .78f));
    Vector2 prev = V(p.x + 24, p.y);
    for (int j = 1; j <= 34; j++) {
        float a = j * 2 * PI / 34;
        float r = 23 + 3 * sinf(j * 8.4f + t * 37) + 2 * cosf(12 * j + t * 14);
        Vector2 q = Vector2Add(p, V(r * cosf(a), r * sinf(a)));
        line(prev, q, 1.35f, j % 5 == 0 ? WHITE : Fade(hue, .89f));
        prev = q;
    }
}
static void breachMark(Vector2 p, bool home, float t) {
    Color c = home ? SEA : SUN;
    float y = p.y - 40 - 3 * sinf(t * 5);
    for (int i = -1; i <= 1; i += 2)
        line(V(p.x + 7 * i, y - 6), V(p.x, y), 3, c);
}
static void pressureStream(int i, float t) {
    float speed = jetSpeed(i);
    if (speed <= 0)
        return;
    Vector2 q = rooms[2].device[i];
    float sign = i == 1 ? 1 : -1;
    for (int j = 0; j < 38; j++) {
        float u = fmodf(t * (.54f + reefNoise(31 * j + 17)) + reefNoise(83 * j + 37 * i), 1);
        Vector2 p =
            V(q.x + (reefNoise(107 * j + i) - .5f) * (24 + 64 * u) + sinf(t * 5 + j + u * 11) * 6,
              q.y + sign * (21 + u * 206));
        line(p, V(p.x + cosf(t + j), p.y + sign * (2 + 9 * speed)), 1.5f,
             Fade(SEA, (1 - u) * speed * .46f));
    }
}
static void renderSalvage(void) {
    Salvage *s = &suit;
    float t = s->time / 60.f;
    const Compartment *r = rooms + dive.stage;
    bool done = hatchOpen();
    bool use = s->active >= 0 && down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_Z);
    wreckBackdrop(dive.stage, t);
    for (int i = 0; i < 3; i++)
        if (r->ribs[i].width)
            wreckShelf(dive.stage, r->ribs[i], t);
    Vector2 h = r->hatch;
    Color ring = done ? SEA : C(718597);
    DrawCircleV(h, 31, C(041223));
    DrawRing(h, 24, 31, 0, 360, 42, C(243847));
    DrawRing(h, 26, 28, 0, 360, 42, ring);
    for (int j = 0; j < 8; j++) {
        float a = j * PI / 4;
        DrawCircleV(Vector2Add(h, V(30 * cosf(a), 30 * sinf(a))), 2, C(c7995a));
    }
    if (done) {
        glow(h.x, h.y, 50, SEA);
        breachMark(h, true, t);
    }
    if (!hideHud())
        text(done ? "EXIT" : "SUB", h.x, h.y - 7, 14, ring);
    for (int i = 0; i < r->count; i++) {
        Vector2 q = r->device[i];
        if (dive.stage == 2)
            pressureStream(i, t);
        if (dive.stage == 1) {
            if (s->waypoint[i] == 3)
                continue;
            q = s->pods[i];
        }
        salvageDevice(dive.stage, q, t, s->work[i] / (float)TOOL_TIME, i);
        if (s->work[i] < TOOL_TIME && !hideHud())
            breachMark(q, false, t);
    }
    for (int i = 0; i < (dive.stage ? 2 : 1); i++)
        liveBell(siphon(i), i, t);
    Vector2 p = s->p;
    if (s->kick > 42)
        for (int i = 0; i < 7; i++) {
            float w = 8 + i * 4;
            Vector2 q = Vector2Subtract(p, Vector2Scale(Vector2Normalize(s->v), w));
            DrawCircleLines(q.x, q.y + 6 * sinf(i * 2 + t * 7), 2 + i * .44f,
                            Fade(SEA, (s->kick - 42) / 16.f));
        }
    if (s->guard || s->shock) {
        Color c = s->guard ? SEA : ROSE;
        DrawCircleV(p, 32, Fade(c, .13f));
        DrawRing(p, 31, 33, 0, 360, 42, Fade(c, .7f));
        DrawRing(p, 31, 33, 212, 260, 14, WHITE);
    }
    salvageDiver(p, s->v, s->facing, t, use);
    if (use) {
        Vector2 q = r->device[s->active], a = Vector2Add(p, V(23 * s->facing, 5));
        line(a, q, 5, Fade(SEA, .4f));
        line(a, q, 1.8f, WHITE);
        for (int j = 0; j < 9; j++) {
            float u = fmodf(t * 3 + j * .27f, 1);
            line(q, Vector2Add(q, V(u * 17 * cosf(j * 4 + t), u * 21 * sinf(j * 4 + t))), 1.2f,
                 Fade(SUN, 1 - u));
        }
        DrawRing(q, 32, 35, -90, -90 + 360 * s->work[s->active] / (float)TOOL_TIME, 45, SEA);
    }
    if (hideHud())
        return;
    Color ink = Fade(C(04111e), .93f);
    pill(13, 12, 170, 45, ink);
    text(TextFormat("AIR   %d:%02d", dive.air / 3600, dive.air / 60 % 60), 98, 18, 16, MILK);
    pill(38, 40, 120, 6, C(293649));
    pill(38, 40, 120 * dive.air / dive.tank, 6, dive.air < 1200 ? ROSE : SEA);
    const char *titles[] = {"SABLE   /   RADIO SALON", "PELAGIC GARDEN", "FLOODGATE   /   TURBINE"};
    const char *orders[] = {"Take the recorder", "Release the divers", "Close the valves"};
    pill(192, 12, 416, 48, ink);
    text(titles[dive.stage], 400, 17, 17, MILK);
    text(done ? "Return to the glowing hatch"
         : dive.stage == 1
             ? TextFormat("Unlock pods   %d/3    Aboard   %d/6", s->cleared, s->rescued)
             : TextFormat("%s   %d / %d", orders[dive.stage], s->cleared, r->count),
         400, 37, 15, done ? SEA : SUN);
    pill(618, 12, 169, 45, ink);
    text(s->shock ? "SHOCK" : "SHIELD", 703, 18, 16, s->shock ? ROSE : MILK);
    pill(643, 40, 120, 6, C(293649));
    pill(643, 40, 120 * s->battery / CELL, 6, s->battery ? SEA : ROSE);
    pill(19, 397, 762, 41, ink);
    cartHint(107, 418, 22, WC_DPAD, "", "Swim");
    cartHint(260, 418, 22, WC_SOUTH, "", s->kick ? "Recover" : "Kick");
    cartHint(459, 418, 22, WC_EAST, "", "Hold shield");
    cartHint(679, 418, 22, WC_WEST, "", "Hold tool");
    if (!done && dive.stage == 2 && s->time < 244) {
        pill(241, 64, 318, 25, ink);
        text("Shield against pressure jets", 400, 69, 14, SEA);
    }
    if (s->active >= 0 && !done) {
        float x = Clamp(p.x, 84, 716), y = p.y > 296 ? p.y - 52 : p.y + 51;
        pill(x - 66, y - 14, 132, 28, ink);
        cartHint(x, y, 18, WC_WEST, "", "Hold / Z");
    }
}
