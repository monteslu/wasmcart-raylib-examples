#define STYLE 1
#define NAME "BRINE & BRASS"
#define RULE "Collect pearls and return to the striped buoy."
#define MOVE "Pilot"
#define PRIMARY "Jet"
#define SECONDARY "Stun pulse"
#define PROMPT "Dive"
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
    ocean();
    Color tint[] = {SEA, C(647bf9), C(b551d3), C(ff654c), C(292785)};
    if (level)
        DrawRectangle(0, 0, 800, 450, Fade(tint[level], .18f));
    if (hurt)
        DrawRectangleGradientV(0, 0, 800, 450, Fade(ROSE, hurt / 360.f), Fade(ROSE, 0));
    for (int i = 0; i < 6; i++) {
        Rectangle r = i == 5 ? (Rectangle){0, 422, 800, 60} : shelf[i];
        pill(r.x, r.y, r.width, r.height, C(10213f));
        for (int j = 9; j < r.width; j += 13) {
            float x = r.x + j, y = r.y + 7 + sinf(j) * 3;
            DrawPoly(V(x, y + 8), 5, 11 + 3 * sinf(j), j * 19, C(14213c));
            DrawCircle(x, y, 10, C(155168));
            enamel(x, y - 3, 8, 6, C(39b7a7));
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
        for (int i = 0; i < 5; i++) {
            Vector2 end1 = V(x + face * 142, y - 48 + i * 10),
                    end2 = V(x + face * 142, y + 48 - i * 10);
            DrawTriangle(V(x, y), end1, end2, Fade(SUN, .036f));
            DrawTriangle(V(x, y), end2, end1, Fade(SUN, .036f));
        }
        DrawEllipse(x - face * 27, y, 3, 9 + 4 * sinf(t * 27), C(eb7849));
        DrawRectangle(x - 6, y - 20, 12, 12, INK);
        DrawCircle(x, y - 20, 4, ROSE);
        DrawEllipse(x, y, 25, 16, INK);
        enamel(x, y, 24, 14, SUN);
        for (int k = 0; k < 3; k++)
            line(V(x - face * (11 + 3 * k), y - 3), V(x - face * (10 + 3 * k), y + 4), 1.7f, C(874021));
        DrawEllipse(x - face * 4, y + 9, 8, 3, C(e97931));
        DrawEllipse(x - face * 6, y - 7, 10, 3, MILK);
        DrawCircle(x + face * 11, y, 11, INK);
        enamel(x + face * 11, y, 8, 8, SEA);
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
    wcHint(80, 435, 22, WC_SOUTH, "", jet ? "Jet ..." : "Jet");
    wcHint(707, 435, 22, WC_EAST, "", sonar ? "Pulse ..." : "Pulse");
    text(notice                   ? "TANK UPGRADED"
         : air < 350              ? "LOW AIR  /  SURFACE"
         : cargo + bank >= goal() ? "RETURN TO BUOY"
                                  : "",
         400, 426, 16, SUN);
}
