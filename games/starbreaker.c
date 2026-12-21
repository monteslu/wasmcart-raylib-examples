#define SHOWCASE 5
#define NAME "STARBREAKER"
#define RULE "Break three patrols and destroy the flagship."
#define TIP "Turn red bolts into points with a pulse. Watch the recharge bar."
#define MOVE "Aim"
#define PRIMARY "Fire"
#define SECONDARY "Pulse"
#define PROMPT "Launch"
#define STYLE 2
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})
#define add Vector3Add
#define mul Vector3Scale
#define sub Vector3Subtract

typedef struct {
    Vector3 p;
    int hp, flash, fire;
} Drone;
typedef struct {
    Vector3 p, v;
    int life;
    Color c;
} Mote;
static Drone bots[6];
static Mote bolts[64], shards[330];
static int wave, wait, shield, lock, hit, charge, beam, surge, hullMax, bossMax;
static float bank;
static Vector3 ship, aim;
static unsigned seed;
static float randf(void) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) / 16777216.f;
}
static int count(void) { return wave == 4 ? 1 : wave + 2; }
static void formation(void) {
    for (int i = 0; i < count(); i++) {
        float phase = tick * .011f + i * 2.3f;
        float x = wave == 4 ? 8 * sinf(phase) : (i - (count() - 1) * .5f) * 6.6f + 3 * sinf(phase);
        float y = 3.1f + 4 * sinf(phase * 1.4f + i), depth = -32 + cosf(phase) * 7 - i * 1.4f;
        if (wave == 2) {
            // Four interceptors peel around a hollow centre.
            float orbit = tick * .011f + i * PI * .5f;
            x = 11.8f * cosf(orbit);
            y = 3.1f + 5.25f * sinf(orbit);
            depth = -31 - 9 * cosf(orbit * 2);
        }
        if (wave == 3) {
            // Each gunship dives out of formation on a different beat.
            float dive = fmaxf(0, sinf(phase));
            x *= 1 - .34f * dive;
            depth = -44 + 23 * dive;
            y = 2.8f + 5 * sinf(i * 1.36f - tick * .013f);
        }
        bots[i].p = P(x, y, depth);
    }
}
static void deploy(void) {
    wave++;
    for (int i = 0; i < count(); i++)
        bots[i] = (Drone){.hp = wave == 4 ? bossMax : 3 + wave, .fire = 104 + i * 41};
    formation();
}
static void reset(void) {
    seed = 9756;
    wave = wait = hit = charge = beam = surge = score = 0;
    bank = 0;
    lock = -1;
    hullMax = shield = difficulty == EASY ? 9 : difficulty == ARCADE ? 6 : 4;
    bossMax = difficulty == EASY ? 25 : 40;
    ship = P(0, -1, 0);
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
static void volley(Drone *d) {
    bool burstMode = wave == 4 && d->hp <= bossMax / 2;
    int width = wave == 4 ? (burstMode ? 2 : 1) : (wave == 3 || difficulty == REMIX ? 1 : 0);
    d->fire = (wave == 4 ? (burstMode ? 47 : 70) : 202 - wave * 11) + (difficulty == EASY     ? 50
                                                                       : difficulty >= EXPERT ? -24
                                                                                              : 0);
    for (int k = -width; k <= width; k++) {
        Vector3 start =
            add(d->p, P(wave == 4 && k ? (k < 0 ? -5.3f : 5.3f) : 0, 0, wave == 4 ? 5 : 0));
        Vector3 target = add(ship, P(3.65f * k, k ? 2.7f * sinf(tick * .035f) : 0, 0));
        Vector3 v = mul(sub(target, start), 1.f / (difficulty >= EXPERT ? 53 : 76));
        for (int j = 0; j < 64; j++)
            if (!bolts[j].life) {
                bolts[j] = (Mote){start, v, 96, ROSE};
                break;
            }
    }
}
static void step(void) {
    if (charge)
        charge--;
    if (hit)
        hit--;
    if (surge)
        surge--;
    if (beam)
        beam--;
    bank = Lerp(bank, -axis(0) * .58f, .21f);
    ship.x = Clamp(ship.x + .184f * axis(0), -10, 10);
    ship.y = Clamp(ship.y - .184f * axis(1), -5, 5);
    if (!charge && pressed(B, KEY_X)) {
        surge = 46;
        charge = 216;
        ping(10);
    }
    formation();
    float radius = 2.9f + (wave == 4 ? 1.f : 0) + (difficulty == EASY ? 1.4f : 0);
    int alive = 0;
    lock = -1;
    for (int i = 0; i < count(); i++) {
        Drone *d = bots + i;
        if (!d->hp)
            continue;
        alive++;
        if (d->flash)
            d->flash--;
        if (--d->fire == 0)
            volley(d);
        float dst = hypotf(d->p.x * .59f - ship.x, (d->p.y - 3) * .78f - ship.y);
        if (dst < radius) {
            radius = dst;
            lock = i;
        }
    }
    if (down(A, KEY_SPACE) && beam == 0) {
        beam = 7;
        aim = P(ship.x * 1.7f, ship.y * 1.28f + 3, -34);
        if (lock >= 0) {
            Drone *d = bots + lock;
            aim = d->p;
            d->flash = 4;
            score += 15;
            burst(aim, 8, SUN);
            if (!--d->hp) {
                score += 340;
                burst(aim, wave == 4 ? 300 : 100, C(ff6022));
                ping(8);
            } else if (wave == 4 && d->hp == bossMax / 2) {
                burst(add(aim, P(-7, 0, 0)), 95, SUN);
                burst(add(aim, P(7, 0, 0)), 95, SUN);
                ping(11);
            } else if (tick % 3 == 0)
                ping(3);
        }
    }
    for (int i = 0; i < 64; i++) {
        Mote *b = bolts + i;
        if (!b->life)
            continue;
        b->p = add(b->p, b->v);
        b->life--;
        if (surge) {
            b->life = 0;
            burst(b->p, 21, SEA);
            score += 60;
        } else if (!hit && fabsf(b->p.z) < .6f &&
                   hypotf(ship.x - b->p.x, ship.y - b->p.y) < 1.62f) {
            b->life = 0;
            hit = 64;
            shield--;
            burst(ship, 30, ROSE);
            ping(0);
            if (!shield) {
                finish("HULL BREACH", false);
                return;
            }
        }
    }
    for (int i = 0; i < 330; i++)
        if (shards[i].life) {
            Mote *s = shards + i;
            s->life--;
            s->p = add(s->p, s->v);
            s->v = mul(s->v, .97f);
        }
    if (!alive && ++wait >= 80) {
        if (wave == 4) {
            score += shield * 500;
            finish("ORBIT SECURE", true);
            return;
        }
        wait = 0;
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
static void fighter(Vector3 p, float roll, float scale, bool hostile, bool flash) {
    float f = hostile ? -scale : scale;
    Vector3 x = mul(P(cosf(roll), sinf(roll), 0), scale), y = P(-x.y, x.x, 0), z = P(0, 0, f);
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
        if (!hostile && beam > 3)
            fuselage(J(2.5f * i, 0, -.8f), aim, .045f, .088f, ion);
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
// Shape in object space so erosion and the broad axes are stable as each
// fragment tumbles. Use finer facets only on the nearest bodies.
static void asteroid(int i, float t) {
    float angle = 2.4f * i, d = 16 + fmodf(17.56f * i, 28);
    float z = fmodf(t * .34f + i * 78.23f, 169) - 160;
    Vector3 p = P(cosf(angle) * d, sinf(angle) * d, z);
    float r = .38f + 2.35f * (.5f + .5f * sinf(i * 17.3f));
    if (fabsf(p.x) > (10 - z) * 1.04f + 2 * r || fabsf(p.y - 2) > (10 - z) * .62f + 2 * r)
        return;
    float phase = i * 15.1f, yaw = t * .002f + phase;
    Vector3 X = mul(P(cosf(yaw), sinf(yaw), 0), r * (1 + .46f * sinf(phase * 3)));
    Vector3 Y = mul(P(-sinf(yaw), cosf(yaw), 0), r * (1 + .41f * cosf(phase)));
    Vector3 Z = P(0, 0, r * (1 + .23f * cosf(i * 4.3f)));
    int rings = z > -60 ? 9 : 5, sides = z > -60 ? 14 : 8;
    Vector3 prev[14], cur[14];
    Color rock = C(847589);
    rock.a = 145;
    for (int j = 0; j <= rings; j++) {
        float b = PI * (j / (float)rings - .5f);
        for (int k = 0; k < sides; k++) {
            float a = k * (2 * PI / sides);
            float x = cosf(a) * cosf(b), y = sinf(b), w = sinf(a) * cosf(b);
            float f = 1 + .18f * cosf(x * 4.5f - y * 2.9f + phase) +
                      .13f * sinf(w * 5.3f + y * 5.7f - phase) +
                      .088f * cosf(12 * x - 8 * w + 11 * y + phase);
            Vector3 local = add(mul(X, x), add(mul(Y, y), mul(Z, w)));
            cur[k] = add(p, mul(local, f));
        }
        if (j)
            for (int k = 0; k < sides; k++) {
                int q = (k + 1) % sides;
                if (j > 1)
                    tri(prev[k], prev[q], cur[k], rock);
                if (j < rings)
                    tri(cur[k], prev[q], cur[q], rock);
            }
        for (int k = 0; k < sides; k++)
            prev[k] = cur[k];
    }
}
// The flagship throws a fan of flak. Its outer armour breaks away at
// half strength, changing both its silhouette and its firing cadence.
static void carrier(Drone d) {
    float roll = .16f * sinf(tick * .016f);
    Vector3 wing = P(cosf(roll), sinf(roll), 0), up = P(-wing.y, wing.x, 0);
#define H(x, y, z) add(d.p, add(mul(wing, x), add(mul(up, y), P(0, 0, z))))
    Color hull = d.flash ? MILK : C(752147), gun = C(262437), power = lit(C(ff3758));
    bool exposed = d.hp <= bossMax / 2;
    fighter(d.p, roll, 2.26f, true, d.flash);
    for (int i = -1; i <= 1; i += 2) {
        Vector3 joint = H(i * 4, 0, 1);
        Vector3 lance = H(i * 5.3f, 0, 5);
        Vector3 tip = H(i * 9, 1, -2);
        tri(joint, tip, lance, hull);
        tri(H(i * 4, 1.6f, 1), tip, lance, gun);
        tri(H(i * 3, 0, -1), H(i * 5, -1.8f, 1), tip, hull);
        fuselage(joint, lance, 1.32f, .76f, gun);
        fuselage(lance, add(lance, P(0, 0, .31f)), .62f, .53f, power);
        for (int j = 0; j < 9; j++) {
            float a = j * .69f + i * tick * .036f;
            Vector3 ring = add(lance, add(mul(wing, cosf(a)), mul(up, sinf(a))));
            fuselage(ring, add(ring, P(0, 0, j % 2 ? .25f : .71f)), .19f, .11f, hull);
        }
        for (int k = -1; k <= 1; k += 2) {
            Vector3 end = H(6 * i, 3 * k, -2);
            tri(joint, end, H(2 * i, 1 * k, -1), hull);
            fuselage(joint, end, .26f, .11f, gun);
            if (!exposed) {
                Vector3 fin = H(8 * i, 5 * k, -1);
                tri(H(8 * i, 1 * k, -1), fin, H(3 * i, 2 * k, -1), hull);
                fuselage(end, fin, .81f, .23f, gun);
                fuselage(fin, H(10 * i, 6 * k, 2), .18f, .02f, power);
            }
        }
    }
#undef H
}
static void render(void) {
    static Shader sky, alloy;
    if (!sky.id) {
        sky = LoadShader(NULL, "orbit.fs");
        alloy = LoadShader("alloy.vs", "alloy.fs");
    }
    float t = mode == TITLE ? age : tick;
    Vector3 motion = P(ship.x * .009f, ship.y * .01f, t * .0167f);
    SetShaderValue(sky, GetShaderLocation(sky, "motion"), &motion, SHADER_UNIFORM_VEC3);
    BeginShaderMode(sky);
    DrawRectangle(0, 0, 800, 450, WHITE);
    EndShaderMode();
    Camera3D cam = {P(ship.x * .58f, ship.y * .58f + 3.4f, 10),
                    P(ship.x * .58f, ship.y * .58f + 1, -14), P(0, 1, 0), 56, CAMERA_PERSPECTIVE};
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(alloy);
    SetShaderValue(alloy, GetShaderLocation(alloy, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    float travel = t * .34f;
    SetShaderValue(alloy, GetShaderLocation(alloy, "travel"), &travel, SHADER_UNIFORM_FLOAT);
    for (int i = 0; i < 72; i++)
        asteroid(i, t);
    for (int i = 0; i < count(); i++)
        if (bots[i].hp) {
            if (wave == 4)
                carrier(bots[i]);
            else
                fighter(bots[i].p, .56f * sinf(i + t * .03f), 1.42f, true, bots[i].flash);
        }
    if (mode == TITLE)
        fighter(P(3.50f, 1.18f + .26f * sinf(t * .024f), 1.0f), -.20f + .16f * cosf(t * .017f),
                .93f, false, false);
    else
        fighter(ship, bank, .86f, false, hit % 12 > 6);
    for (int j = 0; j < 2; j++)
        for (int i = 0; i < (j ? 330 : 64); i++) {
            Mote b = j ? shards[i] : bolts[i];
            if (!b.life)
                continue;
            if (!j) {
                DrawSphereEx(b.p, .33f, 6, 8, lit(ROSE));
                DrawSphereEx(add(b.p, P(0, 0, .18f)), .21f, 6, 8, lit(MILK));
            }
            fuselage(b.p, sub(b.p, mul(b.v, j ? 3 : 5)), j ? .062f : .2f, .004f, lit(b.c));
        }
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (mode == TITLE)
        return;
    if (lock >= 0 && bots[lock].hp) {
        Vector2 p = GetWorldToScreenEx(bots[lock].p, cam, 800, 450);
        for (int i = 0; i < 4; i++)
            DrawRing(p, 26, 28, i * 90 + t, i * 90 + t + 48, 10, SEA);
        text("LOCK", p.x, p.y - 43, 12, SEA);
    } else {
        Vector2 p = GetWorldToScreenEx(P(ship.x * 1.7f, ship.y * 1.28f + 3, -34), cam, 800, 450);
        DrawCircleLinesV(p, 10, WHITE);
        DrawCircleV(p, 2, WHITE);
    }
    if (surge) {
        Vector2 p = GetWorldToScreenEx(ship, cam, 800, 450);
        float r = (46 - surge) * 18 + 20;
        DrawRing(p, r, r + 4, 0, 360, 90, SEA);
    }
    if (hit > 46)
        DrawRectangleLinesEx((Rectangle){0, 0, 800, 450}, 9, Fade(ROSE, .6f));
    pill(20, 16, 164, 35, Fade(INK, .85f));
    text("HULL", 53, 25, 16, MILK);
    for (int i = 0; i < hullMax; i++)
        DrawRectangle(84 + 10 * i, 26, 8, 14, i < shield ? SEA : C(4a4b68));
    pill(611, 16, 169, 35, Fade(INK, .85f));
    text(TextFormat("%07d", score), 695, 24, 20, SUN);
    text(wave == 4 ? "FLAGSHIP" : TextFormat("PATROL   0%d / 03", wave), 400, 22, 17, WHITE);
    if (wave == 4 && bots[0].hp)
        DrawRectangle(315, 47, 170 * bots[0].hp / bossMax, 4, ROSE);
    pill(270, 404, 245, 30, Fade(INK, .85f));
    wcGlyph(WC_EAST, 288, 419, 23, "");
    text("PULSE", 332, 412, 14, MILK);
    DrawRectangle(366, 416, 136 * (216 - charge) / 216, 5, charge ? SUN : SEA);
    if (wait && mode == PLAY)
        text("CLEAR", 400, 105, 28, SEA);
}
