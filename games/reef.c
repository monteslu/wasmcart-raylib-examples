#define PARTY
#define NAME "REEF RAIDERS"
#define RULE "Bank pearls at your colored dock. Pulse nearby rivals to steal their cargo."
#define MOVE "Dive"
#define PRIMARY "Dash"
#define SECONDARY "Pulse"
#define PROMPT "Dive"
#define STYLE 1
#include "arcade.h"

typedef struct {
    Vector2 p, v, origin;
    int cargo, bank, dash, charge, stun;
} Diver;
static Diver divers[4];
static Vector2 gems[18];
static int respawn[18], timeLeft, roundSeed;
static Vector2 dock(int i) { return V(i % 2 ? 744 : 56, i < 2 ? 91 : 394); }
static void place(int k) {
    float a = roundSeed + k * 2.4f + tick * .13f;
    gems[k] = V(400 + (111 + 17 * (k % 10)) * cosf(a), 246 + (65 + 17 * (k % 6)) * sinf(a));
    respawn[k] = 0;
}
static void reset(void) {
    score = 0;
    timeLeft = 60 * 60;
    roundSeed = GetRandomValue(0, 314);
    for (int i = 0; i < 4; i++)
        divers[i] = (Diver){.p = dock(i)};
    for (int k = 0; k < 18; k++)
        place(k);
}
static void step(void) {
    for (int k = 0; k < 18; k++)
        if (respawn[k] && !--respawn[k])
            place(k);
    for (int i = 0; i < 4; i++) {
        Diver *d = divers + i;
        Vector2 home = dock(i), target = home, move = direction(i);
        bool burst = primary(i), pulse = secondary(i);
        if (!human(i)) {
            float min = 900;
            if (d->cargo < 3 && timeLeft > 245)
                for (int k = 0; k < 18; k++) {
                    float dist = Vector2Distance(d->p, gems[k]) / (k % 6 ? 1 : 1.55f);
                    if (!respawn[k] && dist < min) {
                        target = gems[k];
                        min = dist;
                    }
                }
            move = Vector2Scale(Vector2Normalize(Vector2Subtract(target, d->p)), .79f);
            burst = Vector2Distance(d->p, target) > 170;
            for (int j = 0; j < 4; j++)
                if (i != j && divers[j].cargo && Vector2Distance(d->p, divers[j].p) < 73)
                    pulse = true;
        }
        if (d->charge)
            d->charge--;
        if (d->dash)
            d->dash--;
        if (d->stun) {
            d->stun--;
            move = V(0, 0);
            pulse = burst = false;
        }
        if (burst && !d->dash && Vector2Length(move) > .1f) {
            d->v = Vector2Scale(Vector2Normalize(move), 12);
            d->dash = 81;
            spray(d->p, wcColor(i), 17);
            ping(4);
        }
        if (pulse && !d->charge) {
            d->charge = 174;
            d->origin = d->p;
            ping(1);
            for (int j = 0; j < 4; j++) {
                Diver *r = divers + j;
                if (j == i || r->dash > 69 || Vector2Distance(d->p, r->p) > 94)
                    continue;
                r->v = Vector2Scale(Vector2Normalize(Vector2Subtract(r->p, d->p)), 9);
                r->stun = 20;
                if (r->cargo > 0 && d->cargo < 6) {
                    r->cargo--;
                    d->cargo++;
                    spray(r->p, SUN, 18);
                }
            }
        }
        d->v = Vector2Add(Vector2Scale(d->v, .887f),
                          Vector2Scale(Vector2ClampValue(move, 0, 1), .42f - .02f * d->cargo));
        d->p = Vector2Add(d->p, d->v);
        d->p.x = Clamp(d->p.x, 22, 778);
        d->p.y = Clamp(d->p.y, 73, 421);
        for (int k = 0; k < 18; k++)
            if (!respawn[k] && d->cargo < 6 && Vector2Distance(d->p, gems[k]) < 24) {
                respawn[k] = 210;
                d->cargo = fminf(6, d->cargo + (k % 6 ? 1 : 2));
                ping(d->cargo + 4);
                spray(d->p, MILK, 10);
            }
        if (d->cargo && Vector2Distance(d->p, home) < 43) {
            d->bank += d->cargo * 10 + (d->cargo == 6 ? 30 : 0);
            d->cargo = 0;
            spray(home, wcColor(i), 32);
            ping(11);
        }
    }
    if (!--timeLeft) {
        int winner = 0, ties = 0;
        for (int i = 0; i < 4; i++)
            if (divers[i].bank > divers[winner].bank)
                winner = i;
        score = divers[winner].bank;
        for (int i = 0; i < 4; i++)
            ties += divers[i].bank == score;
        static const char *win[] = {"P1 WINS", "P2 WINS", "P3 WINS", "P4 WINS"};
        finish(ties > 1 ? "TIED HAUL" : win[winner]);
    }
}
static void render(void) {
    ocean();
    for (int i = 0; i < 34; i++) {
        float x = 128 + i * 16, y = 455 - (i * 47 % 42);
        DrawEllipse(x, y, 19, 17, C(071828));
        for (int k = -1; k <= 1; k++) {
            Vector2 tip = V(x + k * 9 + sinf(i + GetTime()) * 3, y - 18 + 8 * abs(k));
            line(V(x, y), tip, 3, C(148389));
            DrawCircleV(tip, 3, ROSE);
        }
    }
    for (int k = 0; k < 18; k++)
        if (!respawn[k]) {
            float x = gems[k].x, y = gems[k].y + 2 * sinf(tick * .06f + k);
            Color c = k % 6 ? MILK : SUN;
            glow(x, y, 32, c);
            enamel(x, y, k % 6 ? 7 : 11, k % 6 ? 7 : 11, c);
            DrawCircle(x - 2, y - 3, 3, WHITE);
            if (!(k % 6))
                star(x, y, 7, ROSE);
        }
    pill(8, 7, 784, 48, Fade(INK, .91f));
    for (int i = 0; i < 4; i++) {
        Color c = wcColor(i);
        Diver d = divers[i];
        emitter(i, d.p, d.cargo, 0, wcColor(i));
        waves[i] = (Vector4){d.origin.x, d.origin.y, (175 - d.charge) * 4, d.charge > 150};
        Vector2 h = dock(i);
        DrawCircleV(h, 35, INK);
        glow(h.x, h.y, 56, c);
        DrawRing(h, 28, 30, -tick, 246 - tick, 24, c);
        DrawRing(h, 35, 39, tick, 320 + tick, 32, c);
        text(TextFormat("P%d", i + 1), h.x, h.y - 10, 18, c);
        int panel = 97 + (i % 2) * 160 + (i / 2) * 443;
        text(TextFormat("P%d    %03d", i + 1, d.bank), panel, 13, 20, c);
        pill(panel - 50, 41, 48 * (81 - d.dash) / 81, 5, c);
        pill(panel + 2, 41, 48 * (174 - d.charge) / 174, 5, MILK);
        if (d.charge > 150)
            DrawCircleLinesV(d.origin, (175 - d.charge) * 4, c);
        int x = d.p.x, y = d.p.y;
        glow(x, y, 41, c);
        for (int j = -1; j <= 1; j += 2)
            DrawEllipse(x + j * 10, y + 13, 6, 8, c);
        for (int j = -1; j <= 1; j++) {
            line(V(x + j * 13, y), V(x + j * 20, y + 4 * sinf(tick * .15f + i)), 6, c);
            DrawCircle(x + j * 20, y + 4 * sinf(tick * .15f + i), 4, MILK);
        }
        helmet(x, y, 18, c);
        DrawRectangle(x - 2, y - 22, 4, 7, INK);
        DrawCircle(x, y - 20, 3, c);
        if (Vector2Length(d.v) > 1)
            for (int k = 0; k < 4; k++) {
                Vector2 bubble = Vector2Subtract(d.p, Vector2Scale(d.v, 5 + k * 1.9f));
                DrawCircleLinesV(bubble, 1 + k * .65f, Fade(c, .53f));
            }
        pill(x - 14, y - 9, 28, 15, INK);
        text(d.stun ? "X" : TextFormat("%d", i + 1), x, y - 10, 15, MILK);
        for (int j = 0; j < d.cargo; j++)
            DrawCircle(x + 7 * j - (d.cargo - 1) * 3.5f, y - 25, 3, SUN);
    }
    text(TextFormat("%02d", (timeLeft + 59) / 60), 400, 12, 28, timeLeft < 600 ? ROSE : MILK);
}

static void standings(void) {
    for (int i = 0; i < 4; i++) {
        int cx = 193 + 138 * i;
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), cx, 206, 18, wcColor(i));
        text(TextFormat("%d GOLD", divers[i].bank), cx, 237, 20, MILK);
    }
}
