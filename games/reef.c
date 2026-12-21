#include <stdbool.h>
static bool inkTide=true;
#define TIP inkTide ? "Paint by swimming. West or C releases your special." : "Dash through a pulse to parry it. Stolen pearls pay 15 gold."
#define PARTY
#define NAME "REEF RAIDERS"
#define RULE inkTide ? "Paint the reef. Keep the biggest share when the timer runs out." : "Bank pearls and the gold crown at your dock. Pulse to steal."
#define MOVE "Swim"
#define PRIMARY "Dash"
#define SECONDARY "Pulse"
#define PROMPT "Dive"
#define STYLE 1
#define REEF_GAME
static void reefPortrait(int i, float x, float y, float t);
static void reefLobby(float t);
static void reefWater(float t);
#include "arcade.h"

typedef struct {
    Vector2 p, v, origin;
    int cargo, bank, dash, charge, stun;
    int stolen, payout, bankTime, parry, raidTime, raidCount;
    Vector2 raidFrom;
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
static void inkReset(void);
static void reset(void) {
    score = 0;
    carrier = -1;
    crownWait = 360;
    timeLeft = 60 * 60;
    roundSeed = GetRandomValue(0, 314);
    for (int i = 0; i < 4; i++)
        divers[i] = (Diver){.p = dock(i)};
    if (inkTide) inkReset();
    else for (int k = 0; k < 18; k++) place(k);
}
static int haul(Diver *d) {
    return d->cargo * 10 + d->stolen * 5 + (d->cargo == 6 ? 30 : 0) +
           (carrier >= 0 && d == divers + carrier ? bounty() : 0);
}
static void steal(int i, int j) {
    Diver *d = divers + i, *r = divers + j;
    float distance = Vector2Distance(d->p, r->p);
    if (i == j || distance > 94)
        return;
    if (r->dash > 69) {
        // A perfect dodge readies a counterpulse, even if still recharging.
        r->charge = 0;
        r->parry = 37;
        spray(r->p, wcColor(j), 11);
        ping(7);
        return;
    }
    r->v = Vector2Scale(Vector2Normalize(Vector2Subtract(r->p, d->p)), 9);
    r->stun = 20;
    if (carrier == j) {
        carrier = i;
        d->raidCount = 0;
        ping(10);
    } else {
        int units = distance <= 48 ? 2 : 1;
        if (units > 6 - d->cargo)
            units = 6 - d->cargo;
        if (units > r->cargo)
            units = r->cargo;
        if (!units)
            return;
        r->cargo -= units;
        if (r->stolen > r->cargo)
            r->stolen = r->cargo;
        d->cargo += units;
        d->stolen += units;
        d->raidCount = units;
    }
    d->raidFrom = r->p;
    d->raidTime = 47;
    spray(r->p, SUN, 16);
}
#include "reef/ink.h"
static void step(void) {
    if(inkTide){inkStep();return;}
    // Resolve movement inputs before any pulse so a last-frame dash works
    // regardless of controller number.
    Vector2 motion[4];
    bool discharge[4];
    for (int i = 0; i < 4; i++) {
        Diver *d = divers + i;
        if (d->parry)
            d->parry--;
        if (d->bankTime)
            d->bankTime--;
        if (d->raidTime)
            d->raidTime--;
        if (d->charge)
            d->charge--;
        if (d->dash)
            d->dash--;
    }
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
            if (difficulty != EASY && carrier != i && d->cargo < 5 && timeLeft > 220 &&
                d->charge < 20) {
                float bestValue = 0;
                for (int j = 0; j < 4; j++) {
                    float gap = Vector2Distance(d->p, divers[j].p);
                    if (j == i || gap > (difficulty == EXPERT ? 158 : 104) || divers[j].cargo < 3 ||
                        divers[j].dash > 69)
                        continue;
                    float value = divers[j].cargo / (gap + 20);
                    if (value > bestValue) {
                        bestValue = value;
                        target = Vector2Add(divers[j].p, Vector2Scale(divers[j].v, 4));
                    }
                }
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
        motion[i] = move;
        discharge[i] = pulse && !d->charge;
    }
    for (int i = 0; i < 4; i++) {
        Diver *d = divers + i;
        Vector2 move = motion[i], home = dock(i);
        if (d->stun)
            move = V(0, 0);
        if (discharge[i] && !d->stun) {
            d->charge = 174;
            d->origin = d->p;
            ping(1);
            for (int j = 0; j < 4; j++)
                steal(i, j);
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
            d->payout = haul(d);
            d->bankTime = 78;
            d->bank += d->payout;
            d->stolen = 0;
            if (carrier == i) {
                carrier = -1;
                crownWait = difficulty == REMIX ? 150 : 440;
            }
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
#include "reef/lagoon.h"
static void standings(void) {
    for (int i = 0; i < 4; i++) {
        int cx = 193 + 138 * i;
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), cx, 206, 18, wcColor(i));
        text(inkTide?TextFormat("%.2f%%",divers[i].bank*100.f/(COLS*ROWS)):TextFormat("%d GOLD", divers[i].bank), cx, 237, 20, MILK);
    }
}
