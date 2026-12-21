#pragma once
// The final stretch back to the starting point is part of the silk budget.
// Store samples by distance so hovering never consumes thread or vertices.
typedef struct {
    Vector2 p, v, trail[368], trace[20];
    int count, time, tick, dash, ward, charge, transition, flash, combo, webbed[3], caught;
    float length, opening[8];
    bool weaving, waitRelease, bonus, extended;
} Weaver;
static Weaver silk;
static const Vector2 ponds[4][8] = {
    {{165, 169}, {267, 141}, {582, 103}, {651, 277}, {381, 340}},
    {{120, 303}, {221, 126}, {365, 200}, {445, 272}, {629, 332}, {678, 132}},
    {{401, 103}, {239, 161}, {104, 265}, {303, 350}, {524, 339}, {638, 288}, {673, 150}},
    {{113, 126},
     {203, 201},
     {134, 349},
     {375, 319},
     {444, 137},
     {595, 109},
     {683, 213},
     {615, 339}}};
static int poolIndex(void) { return stage / 3; }
static Vector2 lotus(int i) { return ponds[poolIndex()][i]; }
static int totalBuds(void) { return 5 + poolIndex(); }
static int spiders(void) { return 1 + poolIndex() / 2 + (difficulty == REMIX); }
static float spool(void) {
    return (float[]){730, 610, 525, 465}[difficulty] * (silk.extended ? 2 : 1);
}
static Vector2 spiderAt(int j) {
    float a =
        silk.tick * (.009f + .002f * difficulty + .001f * poolIndex()) + j * 2.19f + stage * 1.52f;
    return V(400 + (219 + 49 * j) * cosf(a), 230 + 136 * sinf(a * 1.73f + j * .36f));
}
static void beginPond(void) {
    silk = (Weaver){.p = V(400, 230), .ward = 84, .time = (int[]){78, 60, 48, 40}[difficulty] * 60};
    for (int i = 0; i < 20; i++)
        silk.trace[i] = silk.p;
}
static bool encircled(Vector2 p) {
    bool inside = false;
    for (int i = 0, j = silk.count - 1; i < silk.count; j = i++) {
        Vector2 a = silk.trail[j], b = silk.trail[i];
        if ((p.y < a.y) != (p.y < b.y) && p.x < a.x + (p.y - a.y) * (b.x - a.x) / (b.y - a.y))
            inside = !inside;
    }
    return inside;
}
static void sealLoop(void) {
    silk.weaving = false;
    silk.waitRelease = true;
    silk.flash = 26;
    silk.combo = 0;
    if (silk.count < 3)
        return;
    for (int i = 0; i < totalBuds(); i++)
        if (!silk.opening[i] && encircled(lotus(i))) {
            silk.opening[i] = .01f;
            silk.caught++;
            silk.combo++;
            spray(lotus(i), SUN, 25);
        }
    for (int j = 0; j < spiders(); j++)
        if (!silk.webbed[j] && encircled(spiderAt(j))) {
            silk.webbed[j] = 210;
            silk.bonus = true;
            score += 60;
            ping(9);
            spray(spiderAt(j), SEA, 22);
        }
    if (silk.combo) {
        score += silk.combo * 100 + 75 * (silk.combo - 1);
        silk.charge = 0;
        ping(silk.combo > 1 ? 11 : 8);
        if (silk.caught == totalBuds()) {
            score += silk.time / 6;
            silk.transition = 89;
        }
    } else if (!silk.bonus)
        ping(2);
}
static void addThread(void) {
    Vector2 last = silk.trail[silk.count - 1];
    float length = Vector2Distance(last, silk.p);
    if (length < 4)
        return;
    if (silk.length + length + Vector2Distance(silk.p, silk.trail[0]) > spool() ||
        silk.count == sizeof silk.trail / sizeof *silk.trail) {
        sealLoop();
        return;
    }
    silk.trail[silk.count++] = silk.p;
    silk.length += length;
}
static void silkStep(void) {
    silk.tick++;
    if (silk.ward)
        silk.ward--;
    if (silk.charge)
        silk.charge--;
    if (silk.flash)
        silk.flash--;
    for (int i = 0; i < totalBuds(); i++)
        if (silk.opening[i])
            silk.opening[i] = fminf(1, silk.opening[i] + .042f);
    if (silk.transition) {
        if (!--silk.transition) {
            if (stage == 11)
                finish("FIRST LIGHT", true);
            else {
                stage += 3;
                beginPond();
            }
        }
        return;
    }
    if (!--silk.time) {
        finish("NIGHTFALL", false);
        return;
    }
    Vector2 move = Vector2ClampValue(V(axis(0), axis(1)), 0, 1);
    if (pressed(B, KEY_X) && !silk.charge) {
        silk.dash = 10;
        silk.charge = 74;
        silk.ward = 29;
        silk.v = Vector2Scale(Vector2Normalize(move), 9);
        ping(6);
    }
    if (silk.dash)
        silk.dash--;
    else
        silk.v = Vector2Lerp(silk.v, Vector2Scale(move, 4.35f), .42f);
    for (int j = 19; j > 0; j--)
        silk.trace[j] = silk.trace[j - 1];
    silk.trace[0] = silk.p;
    if (!down(A, KEY_SPACE)) {
        silk.waitRelease = false;
        if (silk.weaving) {
            sealLoop();
            silk.waitRelease = false;
        }
    } else if (!silk.weaving && !silk.waitRelease) {
        silk.extended = silk.bonus;
        silk.bonus = false;
        silk.count = 1;
        silk.trail[0] = silk.p;
        silk.length = 0;
        silk.flash = 0;
        silk.weaving = true;
        ping(4);
    }
    silk.p = Vector2Add(silk.p, silk.v);
    silk.p.x = Clamp(silk.p.x, 27, 773);
    silk.p.y = Clamp(silk.p.y, 57, 396);
    if (silk.weaving)
        addThread();
    for (int j = 0; j < spiders() && !silk.transition; j++) {
        if (silk.webbed[j]) {
            silk.webbed[j]--;
            continue;
        }
        if (!silk.ward && Vector2Distance(silk.p, spiderAt(j)) < 24) {
            silk.ward = 97;
            silk.time = silk.time > 241 ? silk.time - 240 : 1;
            silk.waitRelease = silk.weaving;
            silk.weaving = false;
            silk.flash = 0;
            spray(silk.p, ROSE, 18);
            ping(1);
        }
    }
}
