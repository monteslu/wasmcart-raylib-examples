#define TIP "Snatch the crown and bring it home. A rival pulse can steal it."
#define PARTY
#define NAME "REEF RAIDERS"
#define RULE "Bank pearls and the gold crown at your dock. Pulse to steal."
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
static int carrier, crownWait;
static Vector2 crown;
static int bounty(void) { return difficulty == REMIX ? 80 : 50; }
static void spawnCrown(void) {
    carrier = -1;
    crown = V(400, 246);
    spray(crown, SUN, 30);
    ping(11);
}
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
    carrier = -1;
    crownWait = 360;
    timeLeft = 60 * 60;
    roundSeed = GetRandomValue(0, 314);
    for (int i = 0; i < 4; i++)
        divers[i] = (Diver){.p = dock(i)};
    for (int k = 0; k < 18; k++)
        place(k);
}
static void step(void) {
    if (crownWait > 0 && !--crownWait)
        spawnCrown();
    if (!crownWait && carrier < 0)
        crown = V(400 + 107 * sinf(tick * .017f), 246 + 72 * cosf(tick * .023f));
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
            if (!crownWait && timeLeft > 180 && difficulty != EASY) {
                if (carrier < 0 && (i % 2 || difficulty == EXPERT))
                    target = crown;
                else if (carrier >= 0 && carrier != i && !d->charge && difficulty == EXPERT)
                    target = divers[carrier].p;
            }
            if (carrier == i)
                target = home;
            move = Vector2Scale(Vector2Normalize(Vector2Subtract(target, d->p)),
                                difficulty == EASY     ? .61f
                                : difficulty == EXPERT ? .95f
                                                       : .79f);
            burst = Vector2Distance(d->p, target) > 170;
            for (int j = 0; j < 4; j++)
                if (i != j && (divers[j].cargo || carrier == j) &&
                    Vector2Distance(d->p, divers[j].p) < 73)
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
                if (carrier == j) {
                    carrier = i;
                    spray(d->p, SUN, 24);
                    ping(10);
                } else if (r->cargo > 0 && d->cargo < 6) {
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
        if (!crownWait && carrier < 0 && Vector2Distance(crown, d->p) < 31) {
            carrier = i;
            ping(9);
            spray(crown, SUN, 20);
        }
        if ((d->cargo || carrier == i) && Vector2Distance(d->p, home) < 43) {
            if (carrier == i) {
                d->bank += bounty();
                carrier = -1;
                crownWait = difficulty == REMIX ? 150 : 440;
            }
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
        finish(ties > 1 ? "TIED HAUL" : win[winner], ties == 1 && human(winner));
    }
}
static void render(void) {
    ocean();
    float t = GetTime();
    for (int i = 1; i < 23; i++) {
        unsigned key = i * 1387;
        float x = 99 + 609 * reefNoise(key), y = 442 + 14 * reefNoise(key + 37);
        float r = 9 + 18 * reefNoise(key + 13);
        DrawPoly(V(x, y), 6, r, key * 81, C(071828));
        if (reefNoise(key + 51) > .37f)
            seaFan(V(x, y - r * .39f), key, 11 + 36 * reefNoise(key + 57), t);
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
        float swim = sinf(t * 9 + i * 3);
        float lean = Clamp(d.v.x * .84f, -5, 5);
        for (int j = -1; j <= 1; j += 2) {
            Vector2 foot = V(x + j * (9 + swim * 3) - lean, y + 19 + j * 3 * swim);
            Vector2 hand = V(x + j * (21 + swim * 2), y + 5 + j * 4 * swim);
            line(V(x + j * 6, y + 5), foot, 6, INK);
            line(foot, Vector2Add(foot, V(j * 6 - lean, 3)), 5, c);
            line(V(x + j * 13, y), hand, 7, INK);
            line(V(x + j * 13, y), hand, 4, c);
            DrawCircleV(hand, 4.83f, INK);
            DrawCircleV(hand, 3.68f, MILK);
        }
        helmet(x, y, 18, c);
        DrawRectangle(x - 2, y - 22, 4, 7, INK);
        DrawCircle(x, y - 21, 3.36f, c);
        float angle = t * 4 + i;
        for (int j = 0; j <= i; j++) {
            float a = angle + j * 2 * PI / (i + 1);
            DrawCircle(x + 15 * cosf(a), y + 15 * sinf(a), 1.54f, MILK);
        }
        if (Vector2Length(d.v) > 1)
            for (int k = 0; k < 4; k++) {
                Vector2 bubble = Vector2Subtract(d.p, Vector2Scale(d.v, 5 + k * 1.9f));
                DrawCircleLinesV(bubble, 1 + k * .65f, Fade(c, .53f));
            }
        pill(x - 14, y - 10, 28, 18, INK);
        if (d.stun)
            text("X", x, y - 10, 16, ROSE);
        else {
            float blink = fmodf(t + i * .86f, 3.2f) < .13f ? .66f : 3.85f;
            for (int eye = -1; eye <= 1; eye += 2) {
                DrawEllipse(x + lean * .57f + eye * 5, y - 1, 2.03f, blink, MILK);
                DrawCircle(x + lean * .57f + eye * 5, y - 2, 1.36f, c);
            }
        }
        DrawCircle(x - 16, y + 11, 8.4f, INK);
        text(TextFormat("%d", i + 1), x - 16, y + 4, 13, c);
        for (int j = 0; j < d.cargo; j++)
            DrawCircle(x + 7 * j - (d.cargo - 1) * 3.5f, y - 25, 3, SUN);
    }
    if (crownWait > 0 && crownWait <= 120 && timeLeft > crownWait) {
        pill(317, 60, 166, 25, INK);
        text(TextFormat("CROWN IN %d", (crownWait + 59) / 60), 400, 63, 17, SUN);
    }
    if (!crownWait) {
        Vector2 pos = carrier < 0 ? crown : Vector2Add(divers[carrier].p, V(0, -36));
        pos.y = fmaxf(69, pos.y);
        glow(pos.x, pos.y, 47, SUN);
        for (int i = -1; i <= 1; i++) {
            Vector2 peak = V(pos.x + i * 13, pos.y - 12 + abs(i) * 5);
            line(peak, V(pos.x + i * 7, pos.y + 6), 6, SUN);
            DrawCircleV(peak, 3, MILK);
        }
        line(V(pos.x - 11, pos.y + 6), V(pos.x + 11, pos.y + 6), 5, SUN);
        DrawPoly(pos, 4, 5.2f, 0, C(c32947));
        DrawCircle(pos.x - 1, pos.y - 1, 1.5f, MILK);
        if (carrier < 0) {
            pill(pos.x - 25, pos.y + 12, 50, 19, INK);
            text(TextFormat("+%d", bounty()), pos.x, pos.y + 13, 15, SUN);
        }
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
