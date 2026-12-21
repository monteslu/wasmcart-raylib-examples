#pragma once
// The trolley follows the sight; the slung cell trails it. At release
// horizontal momentum and gravity carry the charge back to the wall.
enum { THROW_TICKS = 14 };
static struct {
    Vector3 p, v;
    int lift, flying;
    bool carrying;
} crane;

static int powderNear(void) {
    float best = 1.28f;
    int result = -1;
    for (int i = 0; i < blockCount; i++) {
        if (slabs[i].kind != 3)
            continue;
        float d = Vector3Distance(slabs[i].p, aim);
        if (d < best) {
            best = d;
            result = i;
        }
    }
    return result;
}
static bool powderLeft(void) {
    for (int i = 0; i < blockCount; i++)
        if (slabs[i].kind == 3)
            return true;
    return false;
}
static Vector3 landingPoint(void) {
    int n = crane.flying ? crane.flying : THROW_TICKS;
    Vector3 p = add(crane.p, mul(crane.v, n));
    p.y = fmaxf(.5f, p.y - .004f * n * (n + 1));
    p.z = 0;
    return p;
}
static void hoistStep(void) {
    if (stage == 3 || flight || squeeze || !reactors || !rounds)
        return;
    bool held = down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C);
    if (!crane.carrying) {
        if (!held)
            return;
        int i = powderNear();
        if (i < 0)
            return;
        crane.carrying = true;
        crane.p = slabs[i].p;
        crane.v = P(0, 0, 0);
        crane.lift = 18;
        slabs[i].kind = 0;
        ping(5);
    }
    if (crane.flying) {
        crane.v.y -= .008f;
        crane.p = add(crane.p, crane.v);
        if (--crane.flying)
            return;
        crane.carrying = false;
        blast = crane.p;
        blast.y = fmaxf(.5f, blast.y);
        blast.z = 0;
        combo = magnet = 0;
        heat = 24;
        shock(blast, 3.8f, false);
        shower(blast, 80);
        score += 300;
        for (int i = 0; i < blockCount; i++)
            if (slabs[i].kind && Vector3Distance(blast, slabs[i].p) < 2.54f)
                smash(i);
        ping(2);
    } else if (crane.lift) {
        crane.p.z = 2.45f * sinf((19 - crane.lift) * PI / 36);
        crane.lift--;
    } else if (held) {
        Vector3 hook = P(aim.x, aim.y + .84f, 2.45f);
        crane.v = add(mul(crane.v, .82f), mul(sub(hook, crane.p), .058f));
        crane.p = add(crane.p, crane.v);
    } else {
        crane.flying = THROW_TICKS;
        crane.v.z = -crane.p.z / THROW_TICKS;
        ping(8);
    }
}
