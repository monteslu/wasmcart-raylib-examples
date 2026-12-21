#define TIP "Gold stars give fuel. Boost for double points or draft rivals in Racing."
#define PARTY
#define MODE_PICKER
#define SOLO_LABEL "SLALOM"
#define MATCH_LABEL "RACING"
#define MATCH_RULE "First across 30 gates wins. Follow rivals to draft and refill boost."
#define RACE_GAME
static void prepareViews(void);
#define STYLE 2
#define NAME "SUNSKIP"
#define RULE "Chain 5 rings to repair. Fly through gold stars for bonus fuel."
#define MOVE "Steer"
#define PRIMARY "Boost"
#define SECONDARY "Brake"
#define PROMPT "Launch"
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})
#include "island.h"
#include "sunskip/rescue.h"
#include "sunskip/dispatch.h"
static bool golden(int i) { return i % 3 == 1; }
static Vector3 bonus(Vector3 r, int i) { return P(r.x + (i % 2 ? 2.12f : -2.12f), r.y, r.z); }
static void coin(Vector3 r, int i) {
    if (!golden(i))
        return;
    Vector3 c = bonus(r, i);
    for (int j = 0; j < 4; j++) {
        float a = j * PI * .5f + tick * .025f;
        Vector3 tip = P(c.x + 1.03f * cosf(a), c.y + 1.03f * sinf(a), c.z);
        DrawCylinderEx(c, tip, .38f, .02f, 6, SUN);
    }
    DrawSphereEx(c, .29f, 5, 8, MILK);
}
#include "sunskip/race.h"
static float path, x, y, roll, climb, fuel;
static int gate, combo, hull, flash, dash;
static bool bonusHit;
static Vector3 ring(int i) {
    float cx = 9 * sinf(i * .82f) + 4 * sinf(i * .31f), cy = 6 + 3.4f * sinf(i * 1.37f);
    if (difficulty == REMIX) {
        cx = -cx + 1.6f * sinf(i * 1.7f + tick * .045f);
        cy += 1.15f * cosf(tick * .031f + i);
    }
    return P(cx, cy, -34 - 26 * i);
}
static void reset(void) {
    if (rescueMode && !matchMode) {
        rescueReset();
        return;
    }
    if (matchMode) {
        race_reset();
        return;
    }
    path = x = roll = climb = 0;
    y = 6;
    fuel = 100;
    gate = combo = flash = dash = score = 0;
    hull = difficulty == EXPERT ? 3 : 5;
}
static void step(void) {
    if (rescueMode && !matchMode) {
        rescueStep();
        return;
    }
    if (matchMode) {
        race_step();
        return;
    }
    if (flash)
        flash--;
    if (dash)
        dash--;
    if (!dash && pressed(A, KEY_SPACE) && fuel >= 24) {
        fuel -= 24;
        dash = 31;
        ping(5);
    }
    bool brake = down(B, KEY_X) && fuel > 0 && !dash;
    fuel = Clamp(fuel + (brake ? -.45f : .075f), 0, 100);
    float speed = (.28f + gate * .004f) * (dash ? 1.85f : brake ? .52f : 1);
    path += speed * (difficulty == EASY ? .79f : difficulty == EXPERT ? 1.18f : 1);
    roll = Lerp(roll, axis(0), .19f);
    climb = Lerp(climb, -axis(1), .2f);
    x = Clamp(x + .247f * roll, -16, 16);
    y = Clamp(y + .185f * climb, 1.25f, 12.8f);
    Vector3 r = ring(gate);
    if (path >= -r.z) {
        float d = hypotf(x - r.x, y - r.y);
        if (d <= 3.55f) {
            Vector3 target = bonus(r, gate);
            bonusHit = golden(gate) && hypotf(x - target.x, y - target.y) < 1.04f;
            if (bonusHit) {
                fuel = fminf(100, fuel + 28);
                score += 400;
                spray(V(400, 255), MILK, 24);
            }
            combo++;
            score += (d < 1 ? 180 : 100) * fminf(combo, 5) * (dash ? 2 : 1);
            if (combo % 5 == 0 && hull < 5)
                hull++;
            fuel = fminf(100, fuel + 15);
            flash = 28;
            ping(4 + combo % 8);
            spray(V(400, 255), SUN, 42);
        } else {
            hull--;
            combo = 0;
            flash = 32;
            ping(0);
            spray(V(400, 255), ROSE, 28);
            if (!hull) {
                finish("DITCHED", false);
                return;
            }
        }
        if (++gate == 36) {
            score += 500 * hull;
            finish("LANDFALL", true);
        }
    }
}

static void render(void) {
    if (rescueMode && !matchMode) {
        rescueRender();
        return;
    }
    rotorLevel = 0;
    if (matchMode) {
        race_render();
        return;
    }
    horizon(800, 450, path, y, x);
    Camera3D cam = {P(x, y + 2, 10 - path), P(x, y - .7f, -14 - path), P(0, 1, 0), dash ? 67 : 58,
                    CAMERA_PERSPECTIVE};
    beginFlight(cam);
    for (int j = 0; j < 13; j++) {
        int i = (int)(path / 14) + j;
        island((i % 2 ? 1 : -1) * (22 + i * 13 % 21), -14 * i, 4 + i % 5, i, j < 7);
    }
    for (int i = gate; i < gate + 7 && i < 36; i++) {
        Vector3 r = ring(i);
        coin(r, i);
        for (int j = 0; j < 24; j++) {
            float a = j * PI / 12, b = (j + 1) * PI / 12;
            Vector3 p = P(r.x + 3.65f * cosf(a), r.y + 3.65f * sinf(a), r.z);
            Vector3 q = P(r.x + 3.65f * cosf(b), r.y + 3.65f * sinf(b), r.z);
            DrawCylinderEx(p, q, .235f, .235f, 6,
                           j % 6 < 2   ? MILK
                           : i == gate ? C(ff6237)
                                       : C(364574));
        }
        DrawCube(P(r.x, .04f, r.z), 7, .08f, .4f, SUN);
    }
    glider(x, y, path, roll, climb, ROSE, dash > 0);
    EndShaderMode();
    EndMode3D();
    beginLayout();
#ifdef CAPTURE_ART
    return;
#endif
    if (mode == TITLE) return;
    Vector3 target = ring(gate);
    float dx = target.x - x, dy = target.y - y;
    Vector2 p = GetWorldToScreenEx(target, cam, 800, 450);
    if (gate < 36) {
        p.x = Clamp(p.x, 35, 765);
        p.y = Clamp(p.y, 70, 374);
        DrawCircleLinesV(p, 13, INK);
        DrawCircleLinesV(p, 12, MILK);
        DrawCircleV(p, 4, hypotf(dx, dy) < 3.55f ? SEA : ROSE);
    }
    pill(15, 13, 770, 42, Fade(INK, .87f));
    text(TextFormat("GATE  %02d/36", gate), 105, 22, 20, MILK);
    text(TextFormat("CHAIN  %02d", combo), 295, 22, 20, SUN);
    text(TextFormat("%07d", score), 510, 22, 20, SEA);
    for (int i = 0; i < 5; i++)
        star(651 + i * 25, 34, 9, i < hull ? ROSE : GRAY);
    pill(289, 406, 222, 24, INK);
    if (fuel > 1)
        pill(295, 412, 2.1f * fuel, 12, SUN);
    if (flash)
        text(combo ? (bonusHit ? "STAR  +400" : "CLEAR") : "MISS", 400, 89, 31, INK);
}
