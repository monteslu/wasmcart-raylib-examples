#define NAME "BRINE & BRASS"
#define RULE "Collect pearls and return to the striped buoy."
#define KEYS "D-PAD   pilot      A   jet      B   stun pulse"
#define PROMPT "A    DIVE"
#include "arcade.h"

static Vector2 boat, vel, pearl[10], pulse;
static Rectangle shelf[] = {{0, 176, 239, 29},
                            {547, 160, 253, 35},
                            {307, 247, 175, 32},
                            {130, 339, 158, 24},
                            {511, 343, 143, 23}};
static int air, tank, level, jet, sonar, hurt, cargo, bank, lives, face, notice;
static bool found[10], deposited[10];
static int goal(void) { return 4 + level; }
static Vector2 jelly(int i) {
    float t = tick * (.014f + .002f * level);
    return V(100 + i * 100 + 80 * sinf(t + i * 1.9f), 133 + i % 3 * 100 + 42 * cosf(1.4f * t + i * 2));
}
static void launch(void) {
    boat = V(400, 80);
    vel = V(0, 0);
    face = 1;
    air = tank = 1450 + level * 120;
    jet = sonar = hurt = cargo = 0;
}
static void reef(void) {
    bank = 0;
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
        if (level % 2)
            pearl[i].x = 800 - pearl[i].x;
    }
}
static void reset(void) {
    level = notice = score = 0;
    lives = 3;
    reef();
}
static void step(void) {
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
    vel =
        Vector2Add(Vector2Scale(vel, .905f), V(.31f * x + .05f * sinf(tick * .025f) * level, .31f * y));
    for (int i = 0; i < 2; i++) {
        Vector2 trial =
            i ? V(boat.x, Clamp(boat.y + vel.y, 76, 407)) : V(Clamp(boat.x + vel.x, 19, 781), boat.y);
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
    for (int i = 0; i < 3 + level; i++)
        if (!hurt && sonar < 162 && jet < 59 && Vector2Distance(boat, jelly(i)) < 31) {
            hurt = 90;
            air -= 230;
            vel.y = -5;
            ping(0);
            spray(boat, ROSE, 28);
        }
    air--;
    if (boat.y < 96 && fabsf(boat.x - 400) < 53) {
        air = tank;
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
                    finish("REEF RESTORED");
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
            finish("OUT OF AIR");
            return;
        }
        // Keep banked pearls and restore the unbanked cargo to the reef.
        for (int i = 0; i < 10; i++)
            found[i] = deposited[i];
        launch();
    }
}
static void render(void) {
    float t = GetTime();
    DrawRectangleGradientV(0, 0, 800, 450, C(15a6ae), C(121436));
    for (int i = 0; i < 11; i++) {
        float x = i * 96 + 18 * sinf(t + i);
        DrawTriangle(V(x, 46), V(x - 180, 450), V(x + 50, 46), Fade(SEA, .06f));
    }
    for (int i = 0; i < 92; i++) {
        int x = i * 193 % 826, y = 429 - (int)(t * (9 + i % 18) + i * 61) % 365;
        DrawCircleLines(x, y, 1 + i % 4, Fade(SEA, .32f));
    }
    for (int i = 0; i < 17; i++) {
        float x = fmodf(i * 177 + t * (17 + i % 4), 860) - 20, y = 125 + i * 73 % 270 + 6 * sinf(t + i);
        DrawEllipse(x, y, 10, 4, Fade(INK, .33f));
        DrawTriangle(V(x - 8, y), V(x - 17, y - 5), V(x - 17, y + 5), Fade(INK, .33f));
    }
    for (int i = 0; i < 6; i++) {
        Rectangle r = i == 5 ? (Rectangle){0, 422, 800, 60} : shelf[i];
        pill(r.x, r.y, r.width, r.height, C(10213f));
        for (int j = 9; j < r.width; j += 13) {
            float x = r.x + j, y = r.y + 7 + sinf(j) * 3;
            DrawCircle(x, y, 10, C(155168));
            DrawCircle(x, y - 3, 7, C(249185));
            if (j % 5 == 0) {
                for (int k = -1; k <= 1; k++) {
                    Vector2 tip = V(x + 9 * k + sinf(t + j) * 3, y - 23 + abs(k) * 8);
                    line(V(x, y), tip, 4, C(dd5a79));
                    DrawCircleV(tip, 3, ROSE);
                }
            }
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
    for (int i = 0; i < 3 + level; i++) {
        Vector2 p = jelly(i);
        Color c = sonar >= 162 ? SEA : ROSE;
        glow(p.x, p.y, 42, c);
        for (int j = -2; j <= 2; j++)
            line(V(p.x + j * 6, p.y),
                 V(p.x + j * 6 + 4 * sinf(j + t * 6), p.y + 18 + 4 * cosf(j + t * 4)), 3, c);
        DrawEllipse(p.x, p.y - 5, 18, 13, c);
        DrawEllipse(p.x - 5, p.y - 10, 7, 3, MILK);
    }
    for (int i = 0; i < 80; i++)
        DrawCircle(i * 10, 47 + 3 * sinf(i * .4f + t * 3), 9, SEA);
    for (int i = 0; i < 8; i++)
        DrawRectangle(352 + i * 12, 47, 12, 14, i % 2 ? MILK : ROSE);
    if (sonar > 201)
        DrawCircleLinesV(pulse, 10 * (240 - sonar), SEA);
    if (!hurt || tick % 10 < 6) {
        float x = boat.x, y = boat.y;
        for (int i = 0; i < 7; i++)
            DrawCircle(x - face * (25 + i * 6), y + 4 * sinf(t * 7 + i), 3 - i * .3f,
                       Fade(SEA, 1 - i * .145f));
        DrawRectangle(x - 6, y - 20, 12, 12, INK);
        DrawCircle(x, y - 20, 4, ROSE);
        DrawEllipse(x, y, 25, 16, INK);
        DrawEllipse(x, y - 1, 23, 13, SUN);
        DrawEllipse(x - face * 6, y - 7, 10, 3, MILK);
        DrawCircle(x + face * 11, y, 11, INK);
        DrawCircle(x + face * 11, y, 8, SEA);
        DrawCircle(x + face * 13, y - 3, 3, WHITE);
    }
    DrawRectangle(0, 0, 800, 43, INK);
    text(TextFormat("REEF  %d/5", level + 1), 71, 10, 19, MILK);
    text(TextFormat("BANK  %d/%d    +%d", bank, goal(), cargo), 245, 10, 19, SUN);
    text("AIR", 392, 10, 19, MILK);
    pill(420, 13, 165, 15, C(314461));
    pill(420, 13, 165 * Clamp((float)air / tank, 0, 1), 15, air < 350 ? ROSE : SEA);
    text(TextFormat("x%d     %06d", lives, score), 689, 10, 19, MILK);
    DrawRectangle(0, 421, 800, 29, INK);
    text(jet ? "JET ..." : "A  JET", 80, 426, 15, jet ? GRAY : SEA);
    text(sonar ? "PULSE ..." : "B  PULSE", 707, 426, 15, sonar ? GRAY : SEA);
    text(notice                   ? "TANK UPGRADED"
         : air < 350              ? "LOW AIR  /  SURFACE"
         : cargo + bank >= goal() ? "RETURN TO BUOY"
                                  : "",
         400, 426, 16, SUN);
}
