#define SHOWCASE 5
#define NAME "STARBREAKER"
#define RULE "Break the flagship armor. Board and destroy its core."
static int aboard(void);
static int boardingRun(void);
#define TIP                                                                                        \
    (boardingRun() ? "Aim at a pod and hold West / Z. Hold South on the wreck to board."           \
     : aboard()                                                                                    \
         ? "Shoulders strafe. Reverse with North on deck two. Dodge the cannon on deck three."     \
         : "Fly with the shoulders. West fires a seeker. North switches view.")
#define MOVE (aboard() ? "Walk" : "Turn")
#define PRIMARY (boardingRun() ? "Grapple" : "Fire")
#define SECONDARY (aboard() ? "Barrier" : boardingRun() ? "Aim at bay" : "Pulse")
#define PROMPT "Launch"
#define STYLE 2
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})
#define add Vector3Add
#define mul Vector3Scale
#define sub Vector3Subtract
#define unit Vector3Normalize
#define dot3 Vector3DotProduct

typedef struct {
    Vector3 p, velocity;
    int hp, flash, fire;
} Drone;
typedef struct {
    Vector3 p, v;
    int life;
    Color c;
} Mote;
typedef struct {
    Vector3 p;
    float size;
    int life;
} Nova;
typedef struct {
    Vector3 center, half;
    int style;
} Tower;

static Tower towers[46];
static Mote bolts[64], shards[330], missile;
static Nova novas[8];
static Drone bots[6];
static Vector3 ship, aim, sight, motion, starboard, vertical, repair;
static int wave, wait, shield, lock, hit, charge, beam, surge, hullMax, bossMax;
static int nextNova, flux, overdrive, counter, kick, missileTarget, reload, recovery, impact;
static float bank, pitch, yaw, turn, climb;
static bool firstPerson, repairLive;
static unsigned seed;
static float randf(void) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) / 16777216.f;
}
static float yardHash(int i) {
    unsigned k = (unsigned)i * 2654435761u;
    k ^= k >> 16;
    k *= 0x93ad52cfu;
    return (k >> 8) / 16777216.f;
}
static int count(void) { return wave == 4 ? 3 : wave + 2; }
static bool guarded(void) { return wave == 4 && (bots[1].hp || bots[2].hp); }
static bool active(int i) { return bots[i].hp && (i || !guarded()); }
static bool cityHit(Vector3 p, float margin) {
    float dist = hypotf(p.x, p.z);
    if (dist < 44 || dist > 136)
        return false;
    for (int i = 0; i < 46; i++) {
        Tower b = towers[i];
        if (p.y > b.center.y + b.half.y + margin)
            continue;
        if (fabsf(p.x - b.center.x) < b.half.x + margin &&
            fabsf(p.z - b.center.z) < b.half.z + margin)
            return true;
    }
    return false;
}
// Slab clipping for sightlines. A tower protects either side in a dogfight.
static bool covered(Vector3 a, Vector3 b) {
    if (hypotf(a.x, a.z) < 42 && hypotf(b.x, b.z) < 42)
        return false;
    Vector3 d = sub(b, a);
    Vector3 inv =
        P(1 / (fabsf(d.x) > .00001f ? d.x : .00001f), 1 / (fabsf(d.y) > .00001f ? d.y : .00001f),
          1 / (fabsf(d.z) > .00001f ? d.z : .00001f));
    for (int i = 0; i < 46; i++) {
        Tower q = towers[i];
        if (fminf(a.y, b.y) > q.center.y + q.half.y)
            continue;
        Vector3 c = sub(q.center, a);
        Vector3 l = Vector3Multiply(sub(c, q.half), inv), h = Vector3Multiply(add(c, q.half), inv);
        Vector3 lo = Vector3Min(l, h), hi = Vector3Max(l, h);
        if (fmaxf(0, fmaxf(lo.x, fmaxf(lo.y, lo.z))) < fminf(1, fminf(hi.x, fminf(hi.y, hi.z))))
            return true;
    }
    return false;
}
static void cityPlan(void) {
    // Broad boulevards divide three belts. The centre stays open for the fleet.
    for (int i = 0; i < 46; i++) {
        int j = i < 12 ? i : i < 27 ? i - 12 : i - 27;
        float a = (j + .17f + .24f * yardHash(i)) * 2 * PI / (i < 12 ? 12 : i < 27 ? 15 : 19);
        float r = i < 12 ? 60 : i < 27 ? 88 : 117;
        float top = i < 12 ? 12 + yardHash(i + 22) * 28 : 19 + yardHash(i + 18) * 62;
        // A launch corridor through the southern approach.
        if (sinf(a) > .92f)
            top *= .44f;
        float hx = 5 + yardHash(i + 100) * 5, hz = 5 + yardHash(i + 333) * 6;
        towers[i] = (Tower){P(cosf(a) * r, top * .5f, sinf(a) * r), P(hx, top * .5f, hz),
                            (int)(yardHash(i + 912) * 5)};
    }
}
static void axes(void) {
    sight = P(sinf(yaw) * cosf(pitch), sinf(pitch), -cosf(yaw) * cosf(pitch));
    starboard = P(cosf(yaw), 0, sinf(yaw));
    vertical = Vector3CrossProduct(starboard, sight);
}
static void deploy(void) {
    wave++;
    wait = 0;
    repairLive = true;
    repair = P(wave % 2 ? -35 : 31, 18 + wave * 4, wave % 3 ? -28 : 24);
    for (int i = 0; i < count(); i++) {
        float a = i * 2 * PI / count() + wave * .69f;
        Vector3 p = P(cosf(a) * 38, 25 + 11 * sinf(a * 1.5f), sinf(a) * 38);
        if (wave == 1)
            p = P((i - 1) * 26, 25 + i * 3, i == 1 ? 17 : -5);
        if (wave == 4)
            p = P(i == 0 ? 0 : i == 1 ? -19 : 19, 42, 0);
        bots[i] = (Drone){.p = p,
                          .velocity = P(.07f, 0, .18f),
                          .hp = wave == 4 ? (i ? bossMax / 3 : bossMax) : 5 + wave,
                          .fire = 38 + i * 25};
    }
}
#include "starbreaker/breach.h"
static int aboard(void) { return raid.active; }
#include "starbreaker/tether.h"
static int boardingRun(void) { return retrieval.active; }
static void reset(void) {
    retrieval = (Retrieval){0};
    raid.active = false;
    seed = 9756;
    nextNova = flux = overdrive = counter = kick = impact = reload = recovery = 0;
    for (int i = 0; i < 8; i++)
        novas[i].life = 0;
    wave = wait = hit = charge = beam = surge = score = 0;
    bank = pitch = yaw = turn = climb = 0;
    firstPerson = true;
    lock = missileTarget = -1;
    missile.life = 0;
    hullMax = shield = difficulty == EASY ? 10 : difficulty == ARCADE ? 7 : 5;
    bossMax = difficulty == EASY ? 45 : 68;
    ship = P(0, 28, 70);
    motion = P(0, 0, 0);
    axes();
    cityPlan();
    for (int i = 0; i < 64; i++)
        bolts[i].life = 0;
    for (int i = 0; i < 330; i++)
        shards[i].life = 0;
    deploy();
}
static void burst(Vector3 p, int n, Color c) {
    static unsigned s;
    for (int i = 0; i < n; i++) {
        Vector3 v = P(0, 0, 0);
        v.x = randf() - .5f;
        v.y = randf() - .5f;
        v.z = randf() - .35f;
        shards[s++ % 330] = (Mote){p, mul(v, 1.8f), 12 + (int)(randf() * 37), i % 3 ? c : MILK};
    }
}
static void nova(Vector3 p, float size) {
    novas[nextNova++ % 8] = (Nova){p, size, 35};
    burst(p, size > 10 ? 235 : 96, C(ff7230));
    kick = size > 10 ? 20 : 10;
}
static bool closeBolt(Mote b) { return b.life && Vector3Distance(ship, b.p) < 13; }
static void damage(int type) {
    if (hit)
        return;
    hit = 62;
    flux = 0;
    kick = 14;
    shield--;
    impact = type;
    burst(ship, 25, ROSE);
    ping(0);
    if (!shield)
        finish(type == 1 ? "TOWER STRIKE" : "HULL BREACH", false);
}
static void pilotInput(void) {
    if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V))
        firstPerson = !firstPerson;
    turn = Lerp(turn, axis(0), .36f);
    climb = Lerp(climb, -axis(1), .36f);
    yaw += turn * .041f;
    yaw = atan2f(sinf(yaw), cosf(yaw));
    pitch = Clamp(pitch + climb * .031f, -1.39f, 1.39f);
    bank = Lerp(bank, -turn * .54f, .14f);
    axes();
    float throttle =
        down(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_W) - down(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_S);
    float slide = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    float lift = -GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y);
    if (fabsf(slide) < .17f)
        slide = 0;
    if (fabsf(lift) < .17f)
        lift = 0;
    slide += IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
    lift += IsKeyDown(KEY_E) - IsKeyDown(KEY_Q);
    Vector3 target = mul(sight, throttle * (throttle > 0 ? .76f : .55f));
    target = add(target, add(mul(starboard, slide * .52f), P(0, lift * .51f, 0)));
    motion = Vector3Lerp(motion, target, .095f);
    Vector3 next = add(ship, motion);
    next.y = Clamp(next.y, 4, 95);
    float d = hypotf(next.x, next.z);
    if (d > 154) {
        next.x *= 154 / d;
        next.z *= 154 / d;
    }
    if (cityHit(next, 1.2f)) {
        motion = mul(motion, -1.46f);
        damage(1);
    } else
        ship = next;
    if (repairLive && Vector3Distance(ship, repair) < 5) {
        repairLive = false;
        recovery = 48;
        score += 450;
        if (shield < hullMax)
            shield++;
        ping(9);
    }
}
// Fighters approach from different bearings, peel away at close range and
// attempt another pass. The flagship keeps both relays in independent orbits.
static void maneuver(int i) {
    Drone *d = bots + i;
    Vector3 last = d->p;
    if (wave == 4) {
        float a = tick * .012f + i * PI;
        d->p = i ? add(bots[0].p, P(20 * cosf(a), 7 * sinf(a * 2 + i), 20 * sinf(a)))
                 : P(12 * sinf(tick * .005f), 44 + 4 * sinf(tick * .008f), 8 * cosf(tick * .005f));
        d->velocity = sub(d->p, last);
        return;
    }
    float a = tick * (wave == 2 ? .016f : .009f) + i * 2 * PI / count();
    float r = 31 + 8 * sinf(tick * .015f + i * 5);
    Vector3 goal = P(r * cosf(a), 29 + 13 * sinf(2.2f * a + i), r * sinf(a));
    float range = Vector3Distance(ship, d->p);
    if (range > 24 && sinf(a * 1.76f) > -.13f) {
        goal = add(ship, P(8 * sinf(a), 6 * cosf(a), -7 * cosf(a)));
        float radius = hypotf(goal.x, goal.z);
        if (radius > 42) {
            goal.x *= 42 / radius;
            goal.z *= 42 / radius;
        }
    }
    if (range < 14)
        goal = add(last, mul(unit(sub(last, ship)), 35));
    float speed = wave == 1 ? .29f : wave == 2 ? .52f : .38f;
    d->velocity = Vector3Lerp(d->velocity, mul(unit(sub(goal, last)), speed), .065f);
    d->p = add(last, d->velocity);
    float radius = hypotf(d->p.x, d->p.z);
    if (radius > 43) {
        d->p.x *= 43 / radius;
        d->p.z *= 43 / radius;
    }
}
static void volley(Drone *d) {
    bool flagship = wave == 4 && d == bots;
    bool furious = flagship && d->hp <= bossMax / 2;
    int width = furious ? 2 : wave >= 3 || difficulty == REMIX ? 1 : 0;
    d->fire = (flagship ? (furious ? 51 : 74) : 154 - wave * 11) + (difficulty == EASY     ? 60
                                                                    : difficulty >= EXPERT ? -24
                                                                                           : 0);
    float speed = difficulty >= EXPERT ? 1.17f : .94f;
    float eta = Vector3Distance(d->p, ship) / speed;
    Vector3 lead = mul(motion, eta * (difficulty >= EXPERT ? .75f : .42f));
    Vector3 side = unit(Vector3CrossProduct(sub(ship, d->p), P(0, 1, 0)));
    for (int k = -width; k <= width; k++) {
        Vector3 start = add(d->p, mul(side, flagship ? 5 * k : 0));
        Vector3 aimPoint =
            add(add(ship, lead), add(mul(side, 3.78f * k), P(0, k * 2.8f * sinf(tick * .045f), 0)));
        for (int j = 0; j < 64; j++)
            if (!bolts[j].life) {
                bolts[j] = (Mote){start, mul(unit(sub(aimPoint, start)), speed), 236, ROSE};
                break;
            }
    }
}
static void strike(int i, int damage) {
    Drone *d = bots + i;
    int hp = d->hp;
    d->flash = 3;
    score += 15;
    burst(d->p, 8, SUN);
    d->hp -= damage;
    if (d->hp <= 0) {
        d->hp = 0;
        score += 340;
        nova(d->p, wave == 4 && !i ? 17 : 6.4f);
        if (wave == 4 && i && !guarded())
            bots[0].fire = 24;
        ping(8);
    } else if (wave == 4 && !i && hp > bossMax / 2 && d->hp <= bossMax / 2) {
        nova(add(d->p, P(-7, 0, 0)), 7);
        nova(add(d->p, P(7, 0, 0)), 7);
        d->fire = 1;
        ping(11);
    } else if (tick % 3 == 0)
        ping(3);
}
static void combat(void) {
    if (!charge && pressed(B, KEY_X)) {
        surge = 37;
        charge = 181;
        ping(10);
        for (int i = 0; i < 64; i++)
            if (closeBolt(bolts[i])) {
                charge = 85;
                counter = 65;
                overdrive = 103;
                score += 500;
                ping(11);
                break;
            }
    }
    lock = -1;
    float best = difficulty == EASY ? .924f : .963f;
    for (int i = 0; i < count(); i++) {
        Drone *d = bots + i;
        if (!d->hp)
            continue;
        maneuver(i);
        if (d->flash)
            d->flash--;
        if (!active(i))
            continue;
        if (--d->fire == 0)
            volley(d);
        Vector3 delta = sub(d->p, ship);
        float range = Vector3Length(delta);
        float alignment = dot3(unit(delta), sight);
        if (alignment > best && range < 133 && !covered(ship, d->p)) {
            lock = i;
            best = alignment;
        }
        if (range < (wave == 4 && !i ? 7 : 2.13f))
            damage(2);
    }
    if (!reload && !missile.life && lock >= 0 && down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_Z)) {
        missileTarget = lock;
        missile = (Mote){add(ship, mul(vertical, -1)), mul(sight, 1.17f), 116, SUN};
        reload = 132;
        ping(7);
    }
    if (down(A, KEY_SPACE) && !beam) {
        beam = overdrive ? 5 : 7;
        aim = add(ship, mul(sight, 110));
        if (lock >= 0) {
            aim = bots[lock].p;
            if (!overdrive && ++flux == 14) {
                overdrive = 80;
                flux = 0;
                ping(11);
            }
            strike(lock, overdrive ? 2 : 1);
        }
    }
    if (missile.life) {
        if (!active(missileTarget))
            missile.life = 0;
        else {
            Vector3 target = bots[missileTarget].p;
            missile.v = Vector3Lerp(missile.v, mul(unit(sub(target, missile.p)), 2.24f), .27f);
            missile.p = add(missile.p, missile.v);
            missile.life--;
            if (cityHit(missile.p, .12f)) {
                burst(missile.p, 39, SUN);
                missile.life = 0;
            } else if (Vector3Distance(target, missile.p) < 2.4f) {
                missile.life = 0;
                strike(missileTarget, 9);
                burst(target, 46, SUN);
            }
        }
    }
    for (int i = 0; i < 64; i++) {
        Mote *b = bolts + i;
        if (!b->life)
            continue;
        b->p = add(b->p, b->v);
        b->life--;
        if (cityHit(b->p, 0) || (wave == 4 && !bots[0].hp)) {
            b->life = 0;
            continue;
        }
        if (surge && Vector3Distance(b->p, ship) < 25) {
            b->life = 0;
            score += 60;
            burst(b->p, 21, SEA);
        } else if (Vector3Distance(b->p, ship) < 1.78f) {
            b->life = 0;
            damage(0);
        }
    }
}
static void step(void) {
    if (raid.active) {
        raidStep();
        return;
    }
    if (impact && !hit)
        impact = 0;
    if (kick)
        kick--;
    if (counter)
        counter--;
    if (overdrive)
        overdrive--;
    if (reload)
        reload--;
    if (recovery)
        recovery--;
    if (charge)
        charge--;
    if (hit)
        hit--;
    if (surge)
        surge--;
    if (beam)
        beam--;
    for (int i = 0; i < 8; i++)
        if (novas[i].life)
            novas[i].life--;
    if (wave == 4 && wait && wait <= 44 && wait % 7 == 0) {
        Vector3 p = bots[0].p;
        p.x += randf() * 17 - 8.5f;
        p.y += randf() * 10 - 5;
        nova(p, 5 + randf() * 7);
        ping(wait % 12);
    }
    pilotInput();
    if (mode == END)
        return;
    if (retrieval.active)
        retrieve();
    else
        combat();
    if (mode == END)
        return;
    for (int i = 0; i < 330; i++)
        if (shards[i].life) {
            Mote *s = shards + i;
            s->life--;
            s->p = add(s->p, s->v);
            s->v = mul(s->v, .97f);
        }
    if (retrieval.active || raid.active)
        return;
    for (int i = 0; i < count(); i++)
        if (bots[i].hp)
            return;
    if (++wait >= 72) {
        if (wave == 4) {
            score += shield * 500;
            openBay();
            return;
        }
        if (shield < hullMax)
            shield++;
        deploy();
    }
}
static Color lit(Color c) {
    c.a = 242;
    return c;
}
static void tri(Vector3 a, Vector3 b, Vector3 c, Color col) {
    DrawTriangle3D(a, b, c, col);
    DrawTriangle3D(a, c, b, col);
}
static void fuselage(Vector3 a, Vector3 b, float r, float s, Color c) {
    DrawCylinderEx(a, b, r, s, 10, c);
}
// Swept, split wings with a raised spar and independently lit outboard guns.
static void fighter(Vector3 p, float roll, float scale, bool hostile, bool flash, Vector3 forward) {
    Vector3 right = unit(Vector3CrossProduct(forward, P(0, 1, 0)));
    Vector3 up = Vector3CrossProduct(right, forward);
    Vector3 x = mul(add(mul(right, cosf(roll)), mul(up, sinf(roll))), scale);
    Vector3 y = mul(add(mul(right, -sinf(roll)), mul(up, cosf(roll))), scale);
    Vector3 z = mul(forward, -scale);
#define J(a, b, c) add(p, add(mul(x, a), add(mul(y, b), mul(z, c))))
    Color ivory = flash     ? WHITE
                  : hostile ? C(8c2248)
                            : C(d1ebff),
          black = C(14142c), trim = hostile ? C(fb4977) : C(ee5217);
    Color ion = lit(hostile ? C(ff275d) : C(19ecff));
    fuselage(J(0, 0, -2.7f), J(0, 0, .68f), .04f * scale, .49f * scale, ivory);
    fuselage(J(0, .24f, -1.56f), J(0, .31f, -.14f), .04f * scale, .32f * scale, black);
    fuselage(J(0, .34f, -1.27f), J(0, .45f, -.23f), .08f * scale, .22f * scale, C(326289));
    for (int i = -1; i <= 1; i += 2) {
        Vector3 root = J(.1f * i, 0, -1.62f), tail = J(.34f * i, -.14f, .78f),
                tip = J(i * 2.75f, -.05f, .78f), ridge = J(.87f * i, .19f, .12f);
        tri(root, tip, ridge, ivory);
        tri(tip, tail, ridge, trim);
        tri(root, ridge, tail, black);
        tri(root, J(i * 2.48f, 0, .51f), J(i * 1.7f, .19f, .05f), trim);
        tri(J(i * .7f, .19f, -.17f), J(i * .8f, .08f, .96f), J(i * 1.25f, 1.08f, 1.1f), ivory);
        fuselage(J(i * .63f, 0, -.85f), J(i * .63f, 0, .86f), .11f * scale, .3f * scale, black);
        fuselage(J(i * .63f, 0, .64f), J(i * .63f, 0, .74f), .32f * scale, .32f * scale, trim);
        fuselage(J(i * .63f, 0, .87f), J(i * .63f, 0, 1.65f + sin(tick) * .08f), .21f * scale,
                 .02f * scale, ion);
        fuselage(J(i * .63f, 0, .88f), J(i * .63f, 0, 1.33f), .145f * scale, .08f * scale,
                 lit(WHITE));
        fuselage(J(2.5f * i, 0, -.8f), tip, .035f * scale, .112f * scale, black);
        fuselage(tip, J(2.93f * i, 0, 1.57f), .078f * scale, 0, ion);
        // Ailerons, hinges and inset cooling vanes.
        Vector3 panel = J(i * 1.48f, .13f, .43f);
        tri(J(i * 1.05f, .13f, .72f), panel, J(i * 2.43f, .032f, .75f), black);
        tri(J(i * 1.16f, .16f, .68f), panel, J(i * 2.04f, .09f, .69f), ivory);
        for (int k = 0; k < 4; k++) {
            float u = 1.25f + .16f * k;
            fuselage(J(i * u, .19f, .12f + .065f * k), J(i * (u + .09f), .19f, .28f + .065f * k),
                     .025f * scale, .021f * scale, black);
        }
        fuselage(J(i * .92f, .095f, -.14f), J(i * 1.23f, 1.05f, 1.07f), .053f * scale,
                 .016f * scale, trim);
        fuselage(J(i * 1.18f, .95f, 1.03f), J(i * 1.25f, 1.095f, 1.14f), .046f * scale,
                 .024f * scale, ion);
        for (int j = 0; j < 4; j++) {
            float off = j * .074f + .43f;
            fuselage(J(i * .63f, 0, off), J(i * .63f, 0, off + .041f), .325f * scale, .316f * scale,
                     j % 2 ? ivory : black);
        }
        fuselage(J(i * .63f, 0, .844f), J(i * .63f, 0, .91f), .281f * scale, .278f * scale, trim);
        fuselage(J(i * .63f, 0, .91f), J(i * .63f, 0, .94f), .231f * scale, .217f * scale, ion);
        fuselage(J(i * .63f, 0, 1.24f), J(i * .63f, 0, 2.46f + .14f * cosf(tick * .73f)),
                 .126f * scale, .004f * scale, ion);
        fuselage(J(i * .63f, 0, 1.26f), J(i * .63f, 0, 1.98f), .107f * scale, .022f * scale,
                 lit(MILK));
        fuselage(J(i * .16f, .33f, .1f), J(i * .16f, .31f, .7f), .052f * scale, .07f * scale,
                 ivory);
        fuselage(J(i * .16f, .31f, .7f), J(i * .16f, .31f, .77f), .07f * scale, .07f * scale, ion);
        // Split intake, fairings, exposed actuators and gun collar.
        Color trimSteel = C(797f94);
        Vector3 inlet = J(i * .63f, 0, -.83f);
        fuselage(inlet, J(i * .63f, 0, -.32f), scale * .19f, scale * .28f, ivory);
        fuselage(J(i * .63f, 0, -.863f), inlet, scale * .142, scale * .16, black);
        fuselage(J(i * .63f, 0, -.89f), inlet, scale * .065, scale * .114, ion);
        tri(J(i * .59f, .204f, -.63f), J(i * 1.38f, .158f, .08f), J(i * .6f, .32f, .19f), ivory);
        tri(J(i * .82f, .256f, -.31f), J(i * 1.34f, .164f, .10f), J(i * .96f, .252f, .07f), trim);
        fuselage(J(i * .88f, .176f, .28f), J(i * 1.01f, .18f, .78f), .039 * scale, .084 * scale,
                 trimSteel);
        fuselage(J(i * 1.33f, .164f, .72f), J(i * 2.27f, .061f, .73f), .024 * scale, .019 * scale,
                 ion);
        fuselage(J(i * 2.59f, 0, -.32f), J(i * 2.73f, 0, .47f), .078 * scale, .137 * scale, trim);
        fuselage(J(i * 2.5f, 0, -.8f), J(i * 2.57f, 0, -.51f), .063 * scale, .097 * scale,
                 trimSteel);
        fuselage(J(i * 2.5f, 0, -.83f), J(i * 2.5f, 0, -.8f), .057 * scale, .067 * scale, ion);
        tri(J(i * .71f, .3f, .06f), J(i * 1.19f, .95f, 1.034f), J(i * .88f, .29f, .99f), trim);
        tri(J(i * .8f, .37f, .24f), J(i * 1.13f, .88f, .97f), J(i * .91f, .37f, .72f), black);
        fuselage(J(i * .94f, .5f, .63f), J(i * 1.17f, .89f, 1.02f), .021 * scale, .026 * scale,
                 ion);
        if (!hostile) {
            float burn = overdrive ? 1.34f : .42f;
            for (int k = 0; k < 3; k++) {
                float a = tick * .38f + i * 2.094f * k;
                Vector3 rootJet = J(i * .63f + .176f * cosf(a), .176f * sinf(a), 1);
                Vector3 tipJet = J(i * .63f + .084f * cosf(a), .084f * sinf(a),
                                   1.72f + burn * (1 + .21f * sinf(tick + k)));
                fuselage(rootJet, tipJet, .031 * scale, .002 * scale,
                         lit(k ? C(3c9df1) : C(b7f9ff)));
            }
        }
        if (hostile) {
            if (wave == 2) {
                Vector3 point = J(2.1f * i, 1.1f, -1.4f);
                tri(J(.84f * i, 0, 0), point, tip, ivory);
                fuselage(tip, point, .13f * scale, .03f * scale, ion);
            } else if (wave == 3) {
                Vector3 gun = J(1.21f * i, .43f, -1.8f);
                fuselage(J(1.26f * i, 0, .36f), gun, .26f * scale, .39f * scale, black);
                fuselage(gun, J(1.21f * i, .44f, -1.96f), .27f * scale, .26f * scale, ion);
            }
            tri(J(.4f * i, 0, .2f), J(1.53f * i, -.24f, -1.32f), J(i * 2.7f, 0, .78f), trim);
            fuselage(J(i * 1.53f, -.24f, -1.32f), J(i * 1.55f, -.23f, -1.57f), .17f * scale,
                     .07f * scale, ion);
        }
        if (!hostile && beam && (beam > 2 || overdrive)) {
            Vector3 gun = J(2.5f * i, 0, -.8f);
            fuselage(gun, aim, overdrive ? .095f : .045f, overdrive ? .24f : .088f,
                     lit(overdrive ? MILK : SEA));
            if (overdrive) {
                // Braided filaments wind around the two plasma streams.
                Vector3 prev = gun;
                for (int j = 1; j <= 29; j++) {
                    float u = j / 29.f, a = 18 * u + i * tick * .32f;
                    float r = .71f * sinf(PI * u);
                    Vector3 q = add(Vector3Lerp(gun, aim, u),
                                    add(mul(starboard, r * cosf(a)), mul(vertical, r * sinf(a))));
                    fuselage(prev, q, .045f, .064f, lit(i < 0 ? C(ff67ce) : C(69f6ff)));
                    prev = q;
                }
            }
        }
    }
    fuselage(J(0, 0, .68f), J(0, 0, .82f), scale * .4f, scale * .36f, black);
    for (int k = -2; k <= 2; k++) {
        float r = k % 2 ? .22f : .18f;
        fuselage(J(-r, .103f * k, .83f), J(r, .103f * k, .83f), .017f * scale, .017f * scale,
                 k == 0 ? ion : trim);
    }
    if (hostile) {
        DrawSphereEx(J(0, 0, -2.31f), scale * .41f, 10, 12, black);
        DrawSphereEx(J(0, 0, -2.48f), scale * .306f, 10, 12, ion);
        DrawSphereEx(J(0, 0, -2.7f), scale * .17f, 8, 12, lit(MILK));
    }
#undef J
}
// The flagship throws a fan of flak. Its outer armour breaks away at
// half strength, changing both its silhouette and its firing cadence.
static void carrier(Drone d) {
    float roll = .16f * sinf(tick * .016f);
    // The flagship tracks the pilot with a slight broadside angle.
    Vector3 d0 = sub(ship, d.p);
    float bearing = atan2f(d0.x, d0.z) + .53f * sinf(tick * .011f);
    float elevation = Clamp(atan2f(d0.y, hypotf(d0.x, d0.z)), -.89f, .89f);
    Vector3 forward =
        P(sinf(bearing) * cosf(elevation), sinf(elevation), cosf(bearing) * cosf(elevation));
    Vector3 right = P(cosf(bearing), 0, -sinf(bearing));
    Vector3 wing =
        add(mul(right, cosf(roll)), mul(Vector3CrossProduct(forward, right), sinf(roll)));
    Vector3 up = Vector3CrossProduct(forward, wing);
#define H(x, y, z) add(d.p, mul(add(mul(wing, x), add(mul(up, y), mul(forward, z))), 1.14f))
    Color hull = d.flash ? C(ff9892) : C(932749), gun = C(27243e), power = lit(C(ff3758));
    bool exposed = d.hp <= bossMax / 2;
    fighter(d.p, roll, retrieval.active ? 1.76f : 2.62f, true, d.flash, forward);
    // Reinforced keel and a bank of animated iris shutters.
    for (int j = 0; !retrieval.active && j < 14; j++) {
        float a = j * PI / 7 + tick * .024f;
        float c = cosf(a), s = sinf(a);
        Vector3 root = H(1.46f * c, 1.46f * s, 1.7f);
        Vector3 tooth = H(1.19f * c, 1.19f * s, 4.62f);
        fuselage(root, tooth, .64f, .21f, j % 2 ? hull : gun);
        fuselage(tooth, H(1.19f * c, 1.19f * s, 4.98f), .17f, .11f, power);
    }
    for (int k = -1; k <= 1; k += 2) {
        Vector3 prow = H(0, k * 3.34f, -1);
        tri(H(-3.1f, 0, -1), prow, H(0, 0, 3.8f), gun);
        tri(H(3.1f, 0, -1), prow, H(0, 0, 3.8f), hull);
        fuselage(prow, H(0, k * 3.95f, .33f), .42f, .08f, power);
    }
    for (int i = -1; i <= 1; i += 2) {
        Vector3 joint = H(i * 4, 0, 1);
        Vector3 lance = H(i * 5.3f, 0, 5);
        Vector3 tip = H(i * 9, 1, -2);
        tri(joint, tip, lance, hull);
        tri(H(i * 4, 1.6f, 1), tip, lance, gun);
        tri(H(i * 3, 0, -1), H(i * 5, -1.8f, 1), tip, hull);
        fuselage(joint, lance, 1.8f, .97f, gun);
        // Signal the imminent salvo by expanding the plasma charge.
        if (!guarded() && d.fire < 29)
            DrawSphereEx(add(lance, mul(forward, .48f)), .46f + .038f * (29 - d.fire), 16, 18,
                         lit(SUN));
        fuselage(lance, add(lance, mul(forward, .31f)), .62f, .53f, power);
        for (int j = 0; j < 9; j++) {
            float a = j * .69f + i * tick * .036f;
            Vector3 ring = add(lance, add(mul(wing, 1.35f * cosf(a)), mul(up, 1.35f * sinf(a))));
            fuselage(ring, add(ring, mul(forward, j % 2 ? .25f : .71f)), .19f, .11f, hull);
        }
        for (int k = -1; k <= 1; k += 2) {
            Vector3 end = H(6 * i, 3 * k, -2);
            tri(joint, end, H(2 * i, 1 * k, -1), hull);
            fuselage(joint, end, .26f, .11f, gun);
            if (!exposed) {
                Vector3 fin = H(8 * i, 5 * k, -1);
                tri(H(8 * i, 1 * k, -1), fin, H(3 * i, 2 * k, -1), hull);
                fuselage(end, fin, 1.24f, .34f, gun);
                Vector3 fang = H(11 * i, 3.8f * k, 1);
                tri(end, fin, fang, hull);
                tri(H(9 * i, k, -2), end, fang, gun);
                fuselage(end, fang, .25f, .097f, power);
                fuselage(fang, H(11.6f * i, 4.1f * k, 5.5f), .45f, .036f, gun);
                fuselage(fin, H(10 * i, 6 * k, 2), .18f, .02f, power);
            }
        }
    }
#undef H
}

#include "starbreaker/spire.h"
static void drawGun(Vector3 base, int side) {
    Vector3 start = add(base, add(mul(starboard, side * 2.3f), mul(vertical, -1.26f)));
    fuselage(start, aim, overdrive ? .068f : .026f, .078f, lit(overdrive ? MILK : SEA));
    if (overdrive) {
        Vector3 prev = start;
        for (int i = 1; i <= 24; i++) {
            float u = i / 24.f;
            float a = u * 13 + tick * .38f * side, r = .81f * sinf(PI * u);
            Vector3 point = add(Vector3Lerp(start, aim, u),
                                add(mul(starboard, r * cosf(a)), mul(vertical, r * sinf(a))));
            fuselage(prev, point, .032f, .057f, lit(side < 0 ? ROSE : SEA));
            prev = point;
        }
    }
}
#include "starbreaker/vault.h"
#include "starbreaker/salvage.h"
static void render(void) {
    if (raid.active) {
        vault();
        return;
    }
    bool pilot = firstPerson && mode != TITLE;
    static Shader sky, alloy;
    if (!sky.id) {
        sky = LoadShader(NULL, "orbit.fs");
        alloy = LoadShader("alloy.vs", "alloy.fs");
    }
    float t = mode == TITLE ? age : tick;
    Vector3 up = add(mul(vertical, cosf(bank * .78f)), mul(starboard, -sinf(bank * .78f)));
    float speed = Vector3Length(motion);
    Camera3D cam = {ship, add(ship, sight), up, 69 + speed * 8, CAMERA_PERSPECTIVE};
    if (pilot) {
        cam.position =
            add(ship, add(mul(up, .49f + .024f * sinf(t * .07f)), mul(starboard, turn * .14f)));
        cam.target = add(cam.position, mul(sight, 60));
    } else {
        cam.position = add(ship, add(mul(vertical, 3.4f), mul(sight, -10)));
        cam.target = add(ship, mul(sight, 19));
        cam.up = Vector3Lerp(vertical, up, .43f);
        cam.fovy = 56 + speed * 9;
        if (cityHit(cam.position, .65f) || covered(cam.position, ship))
            cam.position = add(ship, add(mul(vertical, 2.8f), mul(sight, -4.8f)));
    }
    if (mode == TITLE) {
        cam.position = P(0, 3.4f, 10);
        cam.target = P(0, 1, -14);
        cam.up = P(0, 1, 0);
    }
    cam.position.x += .012f * kick * cosf(1.67f * t);
    cam.position.y += .008f * kick * sinf(2.4f * t);
    if (overdrive)
        cam.fovy += 3 * fminf(1, overdrive / 18.f);
    Vector3 look = unit(sub(cam.target, cam.position));
    Vector3 right = unit(Vector3CrossProduct(look, cam.up));
    Vector3 head = Vector3CrossProduct(right, look);
    Vector3 frame[] = {look, right, head};
    Vector3 skyState = P(cam.fovy * DEG2RAD * .5f, mode == TITLE ? 0 : 1, t / 60);
    SetShaderValueV(sky, GetShaderLocation(sky, "frame[0]"), frame, SHADER_UNIFORM_VEC3, 3);
    SetShaderValue(sky, GetShaderLocation(sky, "motion"), &skyState, SHADER_UNIFORM_VEC3);
    BeginShaderMode(sky);
    DrawRectangle(0, 0, 800, 450, WHITE);
    EndShaderMode();
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(alloy);
    float cabin = 0;
    Vector4 pulse = {t / 60, overdrive / 105.f, hit / 62.f, beam / 7.f};
    SetShaderValue(alloy, GetShaderLocation(alloy, "cabin"), &cabin, SHADER_UNIFORM_FLOAT);
    SetShaderValue(alloy, GetShaderLocation(alloy, "pulse"), &pulse, SHADER_UNIFORM_VEC4);
    SetShaderValue(alloy, GetShaderLocation(alloy, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    Vector4 skyline[12];
    for (int i = 0; i < 12; ++i) {
        Tower b = towers[i];
        skyline[i] = (Vector4){b.center.x, b.center.z, b.half.y * 2, fminf(b.half.x, b.half.z)};
    }
    Vector3 flare = P(0, -1000, 0);
    int brightest = 0;
    for (int i = 0; i < 8; i++)
        if (novas[i].life > brightest) {
            flare = novas[i].p;
            brightest = novas[i].life;
        }
    SetShaderValueV(alloy, GetShaderLocation(alloy, "skyline[0]"), skyline, SHADER_UNIFORM_VEC4,
                    12);
    SetShaderValue(alloy, GetShaderLocation(alloy, "flare"), &flare, SHADER_UNIFORM_VEC3);
    SetShaderValue(alloy, GetShaderLocation(alloy, "flier"), &ship, SHADER_UNIFORM_VEC3);
    if (mode == TITLE) {
        fighter(P(3.5f, 1.18f + .26f * sinf(t * .024f), 1), -.2f + .16f * cosf(t * .017f), .93f,
                false, false, P(0, 0, -1));
    } else {
        shipyard(cam, t);
        if (retrieval.active)
            recoveryScene(pilot);
        if (repairLive) {
            for (int i = 0; i < 3; i++) {
                float a = i * PI * 2 / 3 + t * .046f;
                Vector3 p = add(repair, add(mul(right, cosf(a) * 2.4f), mul(head, sinf(a) * 2.4f)));
                DrawCube(p, .41f, .41f, .41f, lit(SEA));
            }
            Color c = lit(C(56ff95));
            fuselage(sub(repair, mul(right, 1.3f)), add(repair, mul(right, 1.3f)), .34f, .34f, c);
            fuselage(sub(repair, mul(head, 1.3f)), add(repair, mul(head, 1.3f)), .34f, .34f, c);
        }
        for (int i = 0; i < count(); i++) {
            Drone d = bots[i];
            if (!d.hp)
                continue;
            if (wave == 4 && !i)
                carrier(d);
            else if (wave == 4) {
                fuselage(d.p, bots[0].p, .09f, .23f, lit(C(ff569b)));
                DrawSphereEx(d.p, 2.2f, 14, 20, C(422338));
                DrawSphereEx(d.p, 1.6f, 13, 20, lit(d.flash ? MILK : ROSE));
                for (int j = 0; j < 8; j++) {
                    float a = j * PI / 4 + t * .043f;
                    Vector3 tip = add(d.p, P(2.6f * cosf(a), 2.6f * sinf(a), .75f * sinf(3 * a)));
                    fuselage(d.p, tip, .53f, .27f, C(a45463));
                    DrawSphereEx(tip, .29f, 6, 7, lit(SUN));
                }
                DrawSphereEx(add(d.p, mul(unit(sub(ship, d.p)), 1.7f)), .94f, 9, 11, lit(ROSE));
            } else {
                Vector3 facing = unit(d.velocity);
                if (d.fire <= 32)
                    facing = unit(Vector3Lerp(facing, unit(sub(ship, d.p)), 1 - d.fire / 32.f));
                fighter(d.p, .57f * sinf(t * .024f + i), 1.47f, true, d.flash, facing);
                if (d.fire < 19)
                    DrawSphereEx(add(d.p, mul(facing, 3.7f)), .63f, 6, 8, lit(SUN));
            }
        }
        if (!pilot)
            fighter(ship, bank, .86f, false, hit % 12 > 6, sight);
        else if (beam > 2 || (beam && overdrive))
            for (int i = -1; i <= 1; i += 2)
                drawGun(add(ship, mul(sight, 1.3f)), i);
        if (missile.life) {
            Vector3 p = missile.p, v = unit(missile.v);
            fuselage(p, add(p, mul(v, 1.8f)), .18f, .055f, MILK);
            fuselage(p, sub(p, mul(v, 5)), .18f, .005f, lit(SUN));
            fuselage(p, sub(p, mul(v, 3.4f)), .13f, .026f, lit(WHITE));
        }
        for (int j = 0; j < 2; j++)
            for (int i = 0; i < (j ? 330 : 64); i++) {
                Mote b = j ? shards[i] : bolts[i];
                if (!b.life || dot3(sub(b.p, cam.position), look) < -.5f)
                    continue;
                if (!j) {
                    DrawSphereEx(b.p, .43f, 6, 9, lit(ROSE));
                    DrawSphereEx(add(b.p, mul(unit(b.v), .18f)), .32f, 6, 9, lit(MILK));
                }
                fuselage(b.p, sub(b.p, mul(b.v, j ? 3 : 4)), j ? .061f : .22f, .004f, lit(b.c));
            }
        if (guarded())
            DrawSphereEx(bots[0].p, 7.1f, 28, 42, (Color){255, 49, 136, 198});
        if (surge && !pilot)
            DrawSphereEx(ship, 2.9f, 26, 40, (Color){41, 225, 255, 198});
        for (int i = 0; i < 8; i++) {
            Nova n = novas[i];
            if (!n.life)
                continue;
            float g = n.life / 35.f;
            DrawSphereEx(n.p, n.size * (1.08f - g * g), 28, 42,
                         (Color){255, 126, 32, 152 + (int)(35 * g)});
        }
    }
    EndShaderMode();
    EndMode3D();
    if (pilot)
        cockpit3D(alloy, t);
    beginLayout();
    for (int i = 0; i < 8; i++) {
        Nova n = novas[i];
        if (!n.life)
            continue;
        float depth = dot3(sub(n.p, cam.position), look);
        if (depth < 3)
            continue;
        Vector2 p = GetWorldToScreenEx(n.p, cam, 800, 450);
        float r = fminf(145, n.size * 350 / depth * n.life / 35);
        glow(p.x, p.y, r * 1.72f, C(ff6622));
        line(V(p.x - r * 1.65f, p.y), V(p.x + r * 1.65f, p.y), .023f * r, SUN);
        glow(p.x, p.y, r * .45f, MILK);
    }
    if (pilot)
        canopy(t);
    if (hideHud())
        return;
    if (retrieval.active) {
        recoveryHud(cam, look, right, head);
        return;
    }
    bool ready = false;
    for (int i = 0; i < 64; i++)
        if (!charge && closeBolt(bolts[i]))
            ready = true;
    for (int i = 0; i < count(); i++) {
        Drone d = bots[i];
        if (!active(i))
            continue;
        Vector3 dir = sub(d.p, cam.position);
        float depth = dot3(dir, look);
        Vector2 screen = depth > .05f ? GetWorldToScreenEx(d.p, cam, 800, 450) : V(-100, -100);
        if (depth > 0 && screen.x > 74 && screen.x < 726 && screen.y > 58 && screen.y < 328) {
            if (lock == i) {
                float radius = Clamp(1260 / depth, 24, 71);
                for (int j = 0; j < 4; j++)
                    DrawRing(screen, radius, radius + 1.8f, 90 * j + t, 90 * j + t + 48, 12, SEA);
                DrawRectangle(screen.x - 17, screen.y - radius - 9, 34, 3, INK);
                int hp = wave == 4 ? (i == 0 ? bossMax : bossMax / 3) : wave + 5;
                DrawRectangle(screen.x - 17, screen.y - radius - 9, 34 * d.hp / hp, 3, SEA);
            } else {
                float y = screen.y - 19;
                line(V(screen.x - 5, y - 4), V(screen.x, y), 2, ROSE);
                line(V(screen.x + 5, y - 4), V(screen.x, y), 2, ROSE);
            }
        } else {
            Vector2 u = Vector2Normalize(V(dot3(dir, right), -dot3(dir, head)));
            if (Vector2Length(u) < .1f)
                u = V(1, 0);
            Vector2 p = V(400 + 239 * u.x, 210 + 117 * u.y);
            Vector2 base = Vector2Subtract(p, Vector2Scale(u, 11)), n = V(-u.y * 5, u.x * 5);
            line(p, Vector2Add(base, n), 3, ROSE);
            line(p, Vector2Subtract(base, n), 3, ROSE);
        }
    }
    Vector2 reticle = GetWorldToScreenEx(add(ship, mul(sight, 64)), cam, 800, 450);
    DrawCircleLinesV(reticle, 10, Fade(WHITE, .71f));
    DrawCircleV(reticle, 1.9f, MILK);
    if (ready || counter)
        text(counter ? "COUNTER  +500" : "PULSE NOW", 400, 73, 17, counter ? SEA : SUN);
    if (surge) {
        float r = (37 - surge) * 18 + 20;
        DrawRing(V(400, 225), r, r + 3, 0, 360, 90, SEA);
    }
    if (hit > 46)
        DrawRectangleLinesEx((Rectangle){0, 0, 800, 450}, 9, Fade(ROSE, .6f));
    if (recovery)
        text("REPAIR  +450", 400, 115, 14, SEA);
    else if (hit > 26 && impact == 1)
        text("TOWER STRIKE", 400, 114, 16, SUN);
    else if (wait && mode == PLAY)
        text(wave == 4 ? "ARMOR DOWN" : "CLEAR", 400, 102, 26, SEA);
    else if (hypotf(ship.x, ship.z) > 144)
        text("CITY LIMIT  /  TURN BACK", 400, 114, 14, SUN);
    pill(20, 16, 173, 35, Fade(INK, .82f));
    text("HULL", 51, 25, 16, MILK);
    for (int i = 0; i < hullMax; i++)
        DrawRectangle(82 + 10 * i, 26, 8, 14, i < shield ? SEA : C(454967));
    pill(611, 16, 169, 35, Fade(INK, .81f));
    text(TextFormat("%07d", score), 695, 24, 20, SUN);
    text(wave == 4 ? (guarded() ? "BREAK THE RELAYS" : "FLAGSHIP")
                   : TextFormat("SQUADRON   0%d / 03", wave),
         400, 22, 17, WHITE);
    if (wave == 4 && bots[0].hp) {
        if (guarded())
            for (int i = 1; i <= 2; i++)
                DrawRectangle(315 + (i - 1) * 88, 47, 82 * bots[i].hp / (bossMax / 3), 4, ROSE);
        else
            DrawRectangle(315, 47, 170 * bots[0].hp / bossMax, 4, ROSE);
    }
    if (!pilot)
        pill(274, 395, 252, 55, Fade(INK, .82f));
    wcGlyph(WC_EAST, 300, 413, 19, "");
    text("PULSE", 340, 407, 13, MILK);
    DrawRectangle(292, 428, 93 * (181 - charge) / 181, 4, charge ? SUN : SEA);
    wcGlyph(WC_WEST, 423, 413, 19, "");
    text("SEEKER", 468, 407, 13, MILK);
    DrawRectangle(414, 428, 93 * (132 - reload) / 132, 4, reload ? SUN : SEA);
    if (overdrive || flux) {
        text(overdrive ? "OVERDRIVE" : "FLUX", 694, 57, 13, overdrive ? SEA : MILK);
        DrawRectangle(640, 75, overdrive ? 109 * overdrive / 103 : 109 * flux / 14, 4,
                      overdrive ? SEA : SUN);
    }
}
