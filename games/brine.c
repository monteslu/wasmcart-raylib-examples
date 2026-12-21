#define BRINE_GAME
#define TIP "Blue vents refill air. Bank the relic for a bonus and an extra life."
#define STYLE 1
#define NAME "BRINE & BRASS"
#define RULE "Collect pearls and return to the striped buoy."
#define MOVE "Pilot"
#define PRIMARY "Jet"
#define SECONDARY "Stun pulse"
#define PROMPT "Dive"
#include "arcade.h"
#include "brine/trench.h"
#include "brine/interior.h"
#include "brine/pressure.h"

static Vector2 boat, vel, pearl[10], pulse;
static Rectangle shelf[] = {{0, 176, 239, 29},
                            {547, 160, 253, 35},
                            {307, 247, 175, 32},
                            {130, 339, 158, 24},
                            {511, 343, 143, 23}};
static int air, tank, level, jet, sonar, hurt, cargo, bank, lives, face, notice;
static int relic, ventCool;
static Vector2 vent(void) { return V(level % 2 ? 72 : 728, 256); }
static Vector2 treasure(void) { return V(level % 2 ? 524 : 276, 396); }
static int jellies(void) { return 3 + level + (difficulty == EXPERT) - (difficulty == EASY); }
// A ray crosses the deep channel after the warning. Sonar or jetting
// through the pass protects the sub, just as it does against jellyfish.
static int rayPhase(void) { return tick % 375; }
static Vector2 rayPos(void) {
    float x = (rayPhase() - 60) * 5 - 45;
    return V((tick / 375) % 2 ? 800 - x : x, 307);
}
static bool rayActive(void) { return level >= 2 && rayPhase() >= 60 && rayPhase() < 239; }
static bool found[10], deposited[10];
static int goal(void) { return 4 + level; }
static Vector2 jelly(int i) {
    float t = tick * (.014f + .002f * level) *
              (difficulty == EASY     ? .7f
               : difficulty == EXPERT ? 1.22f
                                      : 1);
    return V(100 + i * 100 + 80 * sinf(t + i * 1.9f),
             133 + i % 3 * 100 + 42 * cosf(1.4f * t + i * 2));
}
static void launch(void) {
    boat = V(400, 80);
    vel = V(0, 0);
    face = 1;
    air = tank = (difficulty == EASY ? 2050 : difficulty == EXPERT ? 1080 : 1450) + level * 120;
    if (relic == 1)
        relic = 0;
    jet = sonar = hurt = cargo = 0;
}
static void reef(void) {
    bank = relic = ventCool = 0;
    launch();
    shelf[0].width = 239 + level * 19;
    shelf[1].x = 547 - level * 18;
    shelf[1].width = 800 - shelf[1].x;
    shelf[2].x = 307 + 80 * sinf(level * 2);
    shelf[3].x = 130 - 20 * level;
    shelf[4].x = 511 + 21 * level;
    for (int i = 0; i < 10; i++) {
        found[i] = deposited[i] = false;
        pearl[i] = V(61 + 75 * i, i == 4 ? 198 : i % 3 == 0 ? 392 : i % 3 == 1 ? 131 : 304);
        if ((level % 2) != (difficulty == REMIX))
            pearl[i].x = 800 - pearl[i].x;
    }
}
static void reset(void) {
    if (abyssMode) {
        resetDive();
        return;
    }
    level = notice = score = 0;
    lives = 3;
    reef();
}
static void step(void) {
    if (abyssMode) {
        stepDive();
        return;
    }
    if (ventCool)
        ventCool--;
    if (!ventCool && air < tank * .76f && Vector2Distance(boat, vent()) < 32) {
        ventCool = 480;
        air = fminf(tank, air + tank * .46f);
        jet = sonar = 0;
        spray(boat, SEA, 28);
        ping(9);
    }
    if (!relic && Vector2Distance(boat, treasure()) < 26) {
        relic = 1;
        ping(11);
        spray(boat, SUN, 30);
    }
    if (jet)
        jet--;
    if (sonar)
        sonar--;
    if (hurt)
        hurt--;
    if (notice)
        notice--;
    float x = axis(0), y = axis(1);
    if (x)
        face = x < 0 ? -1 : 1;
    if (!jet && pressed(A, KEY_SPACE)) {
        jet = 72;
        ping(5);
        spray(boat, SEA, 24);
        vel = Vector2Scale(Vector2Normalize(V(x || y ? x : face, y)), 10);
    }
    if (!sonar && pressed(B, KEY_X)) {
        sonar = 240;
        pulse = boat;
        ping(10);
    }
    vel = Vector2Add(
        Vector2Scale(vel, .905f),
        V(.31f * x + (difficulty == REMIX ? .22f : .05f * level) * sinf(tick * .025f), .31f * y));
    for (int i = 0; i < 2; i++) {
        Vector2 trial = i ? V(boat.x, Clamp(boat.y + vel.y, 76, 407))
                          : V(Clamp(boat.x + vel.x, 19, 781), boat.y);
        bool hit = false;
        for (int j = 0; j < 5; j++)
            if (CheckCollisionCircleRec(trial, 14, shelf[j]))
                hit = true;
        if (!hit)
            boat = trial;
        else if (i)
            vel.y *= -.35f;
        else
            vel.x *= -.35f;
    }
    for (int i = 0; i < 10; i++)
        if (!found[i] && Vector2Distance(pearl[i], boat) < 27) {
            found[i] = true;
            cargo++;
            spray(pearl[i], SUN, 18);
            ping(cargo + 3);
        }
    for (int i = -1; i < jellies(); i++)
        if (!hurt && sonar < 162 && jet < 59 &&
            (i < 0 ? rayActive() && Vector2Distance(boat, rayPos()) < 34
                   : Vector2Distance(boat, jelly(i)) < 31)) {
            hurt = 90;
            air -= difficulty == EASY ? 125 : 230;
            vel.y = -5;
            ping(0);
            spray(boat, ROSE, 28);
        }
    air--;
    if (boat.y < 96 && fabsf(boat.x - 400) < 53) {
        air = tank;
        if (relic == 1) {
            relic = 2;
            score += 750;
            lives = fminf(5, lives + 1);
            spray(boat, SUN, 48);
            ping(11);
        }
        if (cargo) {
            for (int i = 0; i < 10; i++)
                deposited[i] = found[i];
            score += 100 * cargo + 25 * cargo * (cargo - 1);
            bank += cargo;
            cargo = 0;
            ping(9);
            if (bank >= goal()) {
                if (level == 4) {
                    score += 500 * lives;
                    finish("REEF RESTORED", true);
                    return;
                }
                level++;
                notice = 100;
                reef();
            }
        }
    }
    if (air <= 0) {
        ping(1);
        if (!--lives) {
            finish("OUT OF AIR", false);
            return;
        }
        // Keep banked pearls and restore the unbanked cargo to the reef.
        for (int i = 0; i < 10; i++)
            found[i] = deposited[i];
        launch();
    }
}
static void render(void) {
    if (abyssMode) {
        if (divingOutside()) renderSalvage();
        else renderDive();
        return;
    }
    float t = GetTime();
    emitter(0, boat, face, 1, SUN);
    waves[0] = (Vector4){pulse.x, pulse.y, 10 * (240 - sonar), sonar > 201};
    ocean();
    Color tint[] = {SEA, C(647bf9), C(b551d3), C(ff654c), C(292785)};
    if (level)
        DrawRectangle(0, 0, 800, 450, Fade(tint[level], .18f));
    Vector2 ventPos = vent(), chest = treasure();
    if (!ventCool) {
        glow(ventPos.x, ventPos.y, 46, SEA);
        for (int j = 0; j < 10; j++)
            DrawCircleLines(ventPos.x + 10 * sinf(t * 3 + j),
                            ventPos.y + 15 - fmodf(t * 28 + j * 7, 55), 2 + j % 4, SEA);
    }
    pill(ventPos.x - 20, ventPos.y - 8, 40, 19, INK);
    text(ventCool ? TextFormat("%d", 1 + ventCool / 60) : "AIR", ventPos.x, ventPos.y - 7, 15,
         ventCool ? GRAY : SEA);
    if (!relic) {
        glow(chest.x, chest.y, 34, SUN);
        pill(chest.x - 17, chest.y - 12, 34, 24, C(9b442f));
        line(V(chest.x - 17, chest.y), V(chest.x + 17, chest.y), 4, SUN);
        for (int j = -1; j <= 1; j += 2) {
            line(V(chest.x + j * 12, chest.y - 10), V(chest.x + j * 12, chest.y + 10), 3, SUN);
            DrawCircle(chest.x + j * 12, chest.y + 6, 1.46f, INK);
        }
        DrawCircleV(chest, 5, SUN);
        DrawCircleV(chest, 2, INK);
        star(chest.x + 9 * sinf(2 * t), chest.y - 11, 4 + 1.8f * cosf(t * 3), WHITE);
    }
    if (hurt)
        DrawRectangleGradientV(0, 0, 800, 450, Fade(ROSE, hurt / 360.f), Fade(ROSE, 0));
    for (int i = 0; i < 6; i++) {
        Rectangle r = i == 5 ? (Rectangle){0, 422, 800, 60} : shelf[i];
        pill(r.x, r.y, r.width, r.height, C(10213f));
        unsigned k = 143 * i + 701 * level;
        for (float x = r.x + 6; x < r.x + r.width - 4; k += 163) {
            float w = 4 + reefNoise(k + 5) * 11;
            float y = r.y + 5 + 3 * sinf(x * .13f) + reefNoise(k + 119) * 3;
            Color rock = ColorLerp(C(233050), C(245465), reefNoise(k + 79));
            DrawPoly(V(x, y + 7), 5 + k % 5, w + 3, k * 11, rock);
            DrawPoly(V(x, y), 6, w, k * 31, ColorLerp(C(235d6a), C(309187), reefNoise(k + 87)));
            DrawEllipse(x, y - .36f * w, w * .89f, w * .29f, Fade(SEA, .44f));
            if (reefNoise(k + 177) > .69f)
                seaFan(V(x, y), k, 8 + 21 * reefNoise(k + 78), t);
            if (reefNoise(k + 54) > .65f) {
                Vector2 last = V(x, y + 9);
                for (int z = 0; z < 6; z++) {
                    Vector2 leaf = V(x + 3 * sinf(t * 1.6f + k + z * .43f),
                                     y + 10 + z * (1.8f + 1.1f * reefNoise(k)));
                    line(last, leaf, 2.1f, C(337975));
                    DrawCircleV(leaf, 1.21f, z == 5 ? SEA : C(3b9490));
                    last = leaf;
                }
            }
            x += w + reefNoise(k + 42) * 5;
        }
    }
    for (int i = 0; i < 10; i++)
        if (!found[i]) {
            float x = pearl[i].x, y = pearl[i].y + sinf(t * 3 + i) * 3;
            glow(x, y, 33, SUN);
            DrawCircle(x, y, 9, SUN);
            DrawCircle(x - 2, y - 2, 6, MILK);
            DrawCircle(x - 4, y - 4, 3, WHITE);
        }
    if (level >= 2 && rayPhase() < 60) {
        for (int x = 16; x < 800; x += 32)
            line(V(x, 307), V(x + 14, 307), 2, Fade(ROSE, .6f));
        pill(340, 294, 120, 24, INK);
        text((tick / 375) % 2 ? "<<< RAY" : "RAY >>>", 400, 296, 18, ROSE);
    }
    if (rayActive()) {
        Vector2 p = rayPos();
        int dir = tick / 375 % 2 ? -1 : 1;
        Color c = sonar >= 162 ? SEA : ROSE;
        glow(p.x, p.y, 46, c);
        for (int j = -1; j <= 1; j += 2) {
            Vector2 wing = V(p.x - dir * 13, p.y + j * (20 + 6 * sinf(tick * .19f)));
            line(p, wing, 12, C(663669));
            line(wing, V(p.x + dir * 14, p.y), 3, c);
            for (int m = 1; m < 6; m++) {
                Vector2 point = Vector2Lerp(wing, p, m / 6.f);
                DrawCircleV(point, 1.44f, MILK);
            }
        }
        line(p, V(p.x - dir * 44, p.y + 6 * sinf(tick * .25f)), 3, c);
        enamel(p.x, p.y, 18, 10, c);
        DrawCircle(p.x + dir * 11, p.y - 3, 3, INK);
    }
    for (int i = 0; i < jellies(); i++) {
        Vector2 p = jelly(i);
        Color c = sonar >= 162 ? SEA : ROSE;
        glow(p.x, p.y, 42, c);
        for (int j = -2; j <= 2; j++) {
            Vector2 last = V(p.x + j * 6, p.y);
            for (int k = 1; k < 8; k++) {
                Vector2 tip = V(p.x + j * 6 + 3 * sinf(6 * t + j + k * .74f),
                                p.y + k * (3 + .6f * sinf(i + j + t * 4)));
                line(last, tip, 3 - k * .25f, c);
                last = tip;
            }
        }
        enamel(p.x, p.y - 5, 18 + sinf(t * 5 + i) * 2, 13, c);
        DrawEllipse(p.x, p.y + 2, 15, 4, C(8a225b));
        for (int j = -2; j <= 2; j++)
            DrawCircle(p.x + j * 5, p.y + 2, 1.4f, MILK);
        for (int j = -2; j <= 2; j++) {
            float x = p.x + j * 6.3f;
            float v = p.y - 11 + abs(j) * 2;
            DrawCircle(x, v, 1.32f + sin(t * 3 + j) * .42f, MILK);
        }
        DrawEllipse(p.x - 5, p.y - 12, 5.8f, 2.27f, MILK);
        DrawEllipse(p.x, p.y - 4, 5.17f, 4.41f, Fade(C(5b1549), .78f));
        DrawCircle(p.x + 1.52f * sinf(t + i), p.y - 4, 2.27f, SEA);
    }
    Vector2 last = V(-3, 47);
    for (int i = 0; i < 165; i++) {
        float y = 48 + 2.8f * sinf(i * .15f + t * 2) + 1.2f * sinf(i * .41f - t * .91f);
        Vector2 top = V(i * 5, y);
        line(last, top, 4, SEA);
        if (reefNoise(i) > .48f)
            line(last, top, 1.8f, MILK);
        last = top;
    }
    for (int i = 0; i < 8; i++)
        DrawRectangle(352 + i * 12, 47, 12, 14, i % 2 ? MILK : ROSE);
    if (sonar > 201)
        DrawCircleLinesV(pulse, 10 * (240 - sonar), SEA);
    if (!hurt || tick % 10 < 6) {
        float x = boat.x, y = boat.y;
        for (int i = 0; i < 7; i++)
            DrawCircle(x - face * (25 + i * 6), y + 4 * sinf(t * 7 + i), 3 - i * .3f,
                       Fade(SEA, 1 - i * .145f));
        if (jet > 52) {
            glow(x - 34 * face, y, 32, SEA);
            for (int i = 0; i < 23; i++) {
                float u = fmodf(t * 2 + reefNoise(i + 198), 1);
                line(V(x - face * (27 + u * 49), y + 8 * sinf(i * 3.8f + t * 10)),
                     V(x - face * (23 + u * 48), y + 6 * sinf(i * 3.8f + t * 10)), 2.2f,
                     Fade(MILK, 1 - u));
            }
        }
        line(V(x - face * 17, y), V(x - face * 29, y), 6, INK);
        DrawEllipse(x - face * 27, y, 3, 9 + 4 * sinf(t * 27), C(eb7849));
        DrawCircle(x - face * 27, y, 3.8f, SUN);
        DrawRectangle(x - 6, y - 20, 12, 12, INK);
        line(V(x, y - 18), V(x + face * 8, y - 18), 6, C(9a5638));
        DrawCircle(x + face * 7, y - 18, 3.18f, SEA);
        DrawCircle(x, y - 20, 4, ROSE);
        glow(x, y - 20, 10 + 5 * sinf(t * 6), ROSE);
        line(V(x - 12, y + 14), V(x + 11, y + 14), 4, INK);
        line(V(x - 9, y + 16), V(x + 7, y + 16), 1.5f, C(dc783e));
        DrawEllipse(x, y, 25, 16, INK);
        enamel(x, y, 24, 14, SUN);
        for (int k = 0; k < 3; k++)
            line(V(x - face * (11 + 3 * k), y - 3), V(x - face * (10 + 3 * k), y + 4), 1.7f,
                 C(874021));
        DrawEllipse(x - face * 4, y + 9, 8, 3, C(e97931));
        DrawEllipse(x - face * 6, y - 7, 10, 3, MILK);
        DrawCircle(x + face * 11, y, 11, INK);
        enamel(x + face * 11, y, 8, 8, SEA);
        for (int i = 0; i < 9; i++) {
            float a = i * PI * 2 / 9;
            DrawCircle(x + face * 11 + 9.4f * cosf(a), y + 9.4f * sinf(a), .86f, SUN);
        }
        DrawCircle(x + face * 11, y + 1, 5.64f, C(285575));
        for (int j = -1; j <= 1; j += 2)
            DrawEllipse(x + face * 12 + j * 2, y + 1, 1.1f, 2.24f, MILK);
        DrawCircle(x + face * 9, y - 4, 2.26f, WHITE);
    }
    if (mode == TITLE) return;
    DrawRectangle(0, 0, 800, 43, INK);
    text(TextFormat("REEF  %d/5", level + 1), 71, 10, 19, MILK);
    text(TextFormat("BANK  %d/%d    +%d", bank, goal(), cargo), 245, 10, 19, SUN);
    text("AIR", 392, 10, 19, MILK);
    pill(420, 13, 165, 15, C(314461));
    pill(420, 13, 165 * Clamp((float)air / tank, 0, 1), 15, air < 350 ? ROSE : SEA);
    text(TextFormat("x%d     %06d", lives, score), 689, 10, 19, MILK);
    DrawRectangle(0, 421, 800, 29, INK);
    wcHint(80, 435, 22, WC_SOUTH, "", jet ? "Jet ..." : "Jet");
    wcHint(707, 435, 22, WC_EAST, "", sonar ? "Pulse ..." : "Pulse");
    text(notice                   ? "TANK UPGRADED"
         : air < 350              ? "LOW AIR  /  SURFACE"
         : relic == 1             ? "RELIC   /   RETURN TO BUOY"
         : cargo + bank >= goal() ? "RETURN TO BUOY"
                                  : "",
         400, 426, 16, SUN);
}
