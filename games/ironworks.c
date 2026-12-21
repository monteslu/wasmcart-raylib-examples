#define SHOWCASE 6
#define NAME "IRONWORKS"
#define RULE "Destroy every blue reactor before you run out of shells."
#define TIP "Trigger the magnet just before impact for a giant implosion."
#define MOVE "Aim"
#define PRIMARY "Fire"
#define SECONDARY "Magnet"
#define PROMPT "Arm"
#define STYLE 2
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})
#define add Vector3Add
#define sub Vector3Subtract
#define mul Vector3Scale
typedef struct {
    Vector3 p, v;
    int kind; // zero means removed, 1 casing, 2 reactor, 3 powder
    int column;
} Slab;
typedef struct {
    Vector3 p, v;
    int life;
    float size;
} Cinder;
static Slab slabs[96];
static unsigned char fittings[96];
static float slag(int k);
// Neighboring machines have separate functions. Keep the fittings with
// their casing as the stacks fall, without touching the simulation RNG.
static void fitPanel(int n, int zone) {
    unsigned used = 0;
    for (int j = 0; j < n; j++)
        if (slabs[j].kind == 1 && Vector3Distance(slabs[j].p, slabs[n].p) < 2.4f)
            used |= 1u << fittings[j];
    int type = (int)(slag(n * 4 + zone * 73) * 10);
    for (int j = 0; j < 10 && (used & (1u << type)); j++)
        type = (type + 3) % 10;
    fittings[n] = type;
}
static Cinder bits[360];
static Vector3 aim, shell, dir, blast;
static int blockCount, stage, rounds, reactors, flight, heat, magnet, rest, settle, delay;
typedef struct {
    Vector3 p;
    float radius;
    int life;
    bool blue;
} Detonation;
static Detonation blasts[12];
static int nextBlast, combo, reward, squeeze, timing, kick, heart, recall;
static bool charged;
static unsigned seed;
static float rng(void) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) / 16777216.f;
}
// The final rotor follows an oblique ellipse, with the arms alternating
// between the front and back of the assembly.
static Vector3 rotor(int i, int frame) {
    if (!i)
        return P(0, 3.5f, 0);
    float a = (i - 1) * PI * .4f + frame * (difficulty == EASY     ? .007f
                                            : difficulty == ARCADE ? .010f
                                                                   : .013f);
    return P(cosf(a) * 5.88f, sinf(a) * 2.75f + 3.5f, 0);
}
static void shock(Vector3 p, float radius, bool blue);
static void shower(Vector3 p, int count);
static void smash(int n);
#include "ironworks/hoist.h"
static void buildStacks(void) {
    crane.carrying = false;
    crane.lift = crane.flying = 0;
    aim = P(0, 3.4f, .45f);
    blockCount = reactors = delay = settle = flight = heat = magnet = rest = 0;
    rounds = (difficulty == EASY ? 11 : difficulty == ARCADE ? 8 : 6) + stage;
    charged = false;
    combo = reward = squeeze = timing = nextBlast = kick = recall = 0;
    for (int i = 0; i < 12; i++)
        blasts[i].life = 0;
    if (stage == 3) {
        heart = 3;
        reactors = blockCount = 6;
        for (int i = 0; i < 6; i++)
            slabs[i] = (Slab){rotor(i, tick), P(0, 0, 0), 2, i};
        return;
    }
    // Three different floorplans, seven cells high at the tallest chimney.
    static const int height[3][13] = {{0, 3, 4, 3, 0, 5, 6, 5, 0, 3, 4, 3, 0},
                                      {5, 7, 6, 4, 0, 3, 2, 0, 3, 4, 5, 7, 5},
                                      {7, 3, 0, 6, 5, 2, 7, 2, 4, 5, 0, 4, 6}};
    for (int i = 0; i < 13; i++) {
        int h = height[stage][i];
        for (int j = 0; j < h; j++) {
            int kind = 1;
            if (stage == 0) {
                if ((i == 6 && j == 4) || ((i == 2 || i == 10) && j == 2))
                    kind = 2;
                if ((i == 1 || i == 5 || i == 11) && j == 1)
                    kind = 3;
            } else if (stage == 1) {
                if (((i == 1 || i == 11) && (j == 1 || j == 5)) || (i == 5 && j == 1))
                    kind = 2;
                if ((i == 2 || i == 10) && j == 2)
                    kind = 3;
            } else {
                if ((i == 0 || i == 6 || i == 12) && (j == 0 || j == 5))
                    kind = 2;
                if ((i == 3 || i == 9) && j == 3)
                    kind = 2;
                if ((i == 1 || i == 11 || i == 6) && j == 1)
                    kind = 3;
            }
            if (kind == 2)
                reactors++;
            slabs[blockCount++] = (Slab){P((i - 6) * 1.18f, .52f + j, 0), P(0, 0, 0), kind, i};
        }
    }
    for (int i = 0; i < blockCount; i++)
        fitPanel(i, stage);
}
static void reset(void) {
    stage = score = 0;
    seed = 572;
    for (int i = 0; i < 360; i++)
        bits[i].life = 0;
    buildStacks();
}
static void shower(Vector3 p, int count) {
    static unsigned cursor;
    for (int i = 0; i < count; i++) {
        Cinder *b = bits + (cursor++ % 360);
        b->p = p;
        b->size = .018f + powf(rng(), 6) * .31f;
        b->v.x = (rng() - .5f) * .44f;
        b->v.y = rng() * .38f;
        b->v.z = (rng() - .36f) * .49f;
        b->life = 36 + 45 * rng();
    }
}
static void shock(Vector3 p, float radius, bool blue) {
    blasts[nextBlast++ % 12] = (Detonation){p, radius, 32, blue};
    kick = 9;
}
static void smash(int n) {
    Slab *s = slabs + n;
    int kind = s->kind;
    if (stage == 3 && !n) {
        if (reactors > 1)
            return;
        if (--heart) {
            shock(s->p, 2.6f, true);
            shower(s->p, 92);
            ping(7);
            return;
        }
    }
    s->kind = 0;
    score += kind == 2 ? 700 : kind == 3 ? 300 : 40;
    if (kind == 2) {
        reactors--;
        combo++;
        if (combo == 2) {
            rounds++;
            reward = 88;
        }
        shock(s->p, stage == 3 && !n ? 5 : 2.6f, true);
        ping(9);
    }
    shower(s->p, kind == 1 ? 22 : 60);
    if (kind == 3) {
        shock(s->p, 2.82f, false);
        for (int j = 0; j < blockCount; j++)
            if (slabs[j].kind && Vector3Distance(s->p, slabs[j].p) < 2.54f)
                smash(j);
    }
}
static void detonate(void) {
    combo = 0;
    shock(shell, charged ? 4.6f : magnet ? 3.35f : 2.6f, magnet);
    if (charged)
        kick = 16;
    heat = 24;
    flight = 0;
    settle = 60;
    blast = shell;
    blast.z = 0;
    float reach = charged ? 3.35f : magnet ? 2.45f : 1.56f;
    // Sample the shield once so the last arm and first heart layer
    // always require separate shots.
    bool protected = stage == 3 && reactors > 1;
    for (int i = 0; i < blockCount; i++)
        if (slabs[i].kind) {
            Slab *s = slabs + i;
            Vector3 d = sub(s->p, blast);
            float r = Vector3Length(d);
            if (r < reach && !(protected && i == 0))
                smash(i);
            else if (stage != 3 && r < reach + 1.4f)
                s->v.y = .13f;
        }
    shower(shell, 48);
    ping(1);
}
static float conveyor(int col) {
    float speed = difficulty == EASY ? .4f : difficulty >= EXPERT ? 1.35f : 1.f;
    float phase = tick * .021f * speed;
    float amp = stage == 0 ? 0 : stage == 1 ? .63f : 1.15f;
    if (difficulty == REMIX)
        amp += .44f;
    // Towers in the third plant sit on three counter-moving platforms.
    if (stage == 2) {
        amp = difficulty == REMIX ? .58f : .54f;
        if (col >= 3 && col <= 9)
            phase += PI;
    }
    return amp * sinf(phase);
}
static void step(void) {
    if (kick)
        kick--;
    if (reward)
        reward--;
    if (timing)
        timing--;
    if (recall)
        recall--;
    for (int i = 0; i < 12; i++)
        if (blasts[i].life)
            blasts[i].life--;
    if (delay > 0 && delay < 52 && delay % 6 == 0) {
        // Demolish remaining chimneys after a successful clear.
        int n = blockCount * rng();
        for (int i = 0; i < blockCount; i++) {
            Slab *s = slabs + (n + i) % blockCount;
            if (s->kind) {
                s->kind = 0;
                shock(s->p, 2.12f, false);
                shower(s->p, 56);
                break;
            }
        }
        if (stage == 3) {
            Vector3 v = P(0, 0, 0);
            v.x = rng() * 11 - 5.5f;
            v.y = rng() * 6 + .5f;
            shock(v, 3.9f, delay % 12 == 0);
            shower(v, 80);
        }
    }
    for (int i = 0; i < blockCount; i++) {
        Slab *s = slabs + i;
        if (stage == 3) {
            if (!squeeze || !i)
                s->p = rotor(i, tick);
        } else
            s->p.x = (s->column - 6) * 1.18f + conveyor(s->column);
        if (squeeze && s->kind && !(stage == 3 && !i)) {
            Vector3 d = sub(blast, s->p);
            if (Vector3Length(d) < (charged ? 3.35f : 2.45f))
                s->p = add(s->p, mul(d, .13f));
        }
    }
    if (rest)
        rest--;
    if (heat)
        heat--;
    if (magnet)
        magnet--;
    aim.x = Clamp(aim.x + axis(0) * .121f, -8.9f, 8.9f);
    aim.y = Clamp(aim.y - axis(1) * .112f, .5f, 6.6f);
    bool occupied = crane.carrying;
    hoistStep();
    if (!occupied && !crane.carrying && !flight && !squeeze && rounds && reactors && down(A, KEY_SPACE)) {
        flight = 21;
        recall = 13;
        charged = false;
        magnet = 0;
        rounds--;
        shell = P(aim.x * .35f, 2.4f, 12);
        dir = mul(sub(aim, shell), 1.f / flight);
        ping(4);
    }
    if (flight) {
        if (!rest && down(B, KEY_X)) {
            charged = flight <= 8;
            if (charged)
                timing = 61;
            magnet = 48;
            rest = 172;
            ping(6);
        }
        shell = add(shell, dir);
        if (!--flight) {
            if (magnet) {
                squeeze = 12;
                blast = shell;
                blast.z = 0;
                ping(8);
            } else
                detonate();
        }
    } else if (squeeze && !--squeeze)
        detonate();
    float floorY[13] = {0};
    for (int i = 0; !squeeze && stage < 3 && i < blockCount; i++)
        if (slabs[i].kind) {
            Slab *s = slabs + i;
            float base = floorY[s->column] + .52f;
            s->v.y -= .014f;
            s->p.y += s->v.y;
            if (s->p.y <= base) {
                if (s->v.y < -.24f)
                    shower(s->p, 5);
                s->v.y = 0;
                s->p.y = base;
            }
            floorY[s->column] = s->p.y + .48f;
        }
    for (int i = 0; i < 360; i++)
        if (bits[i].life) {
            Cinder *b = bits + i;
            if (squeeze && Vector3Distance(b->p, blast) < 4)
                b->v = add(mul(b->v, .95f), mul(sub(blast, b->p), .055f));
            b->p = add(b->p, b->v);
            b->v.y -= .009f;
            b->life--;
            if (b->p.y < -1) {
                if (stage == 1 && b->size > .14f && b->v.y < -.09f) {
                    // Hot shards kick up a short spray on hitting the tailrace.
                    b->p.y = -1;
                    b->v.y *= -.54f;
                    b->size = .065f;
                    b->life = 22;
                } else
                    b->life = 0;
            }
        }
    if (!reactors) {
        if (++delay == 90) {
            score += rounds * 250;
            if (stage == 3)
                finish("MILL SILENCED", true);
            else {
                stage++;
                buildStacks();
            }
        }
    } else if (!rounds && !flight && !squeeze && --settle <= 0)
        finish("OUT OF SHELLS", false);
}
static Color emissive(Color c) {
    c.a = 230;
    return c;
}
static void bar(Vector3 a, Vector3 b, float r, Color c) {
    if (a.z > 7 || r > .2)
        smoothTube(a, b, r, r, r > .19 ? 32 : 12, c);
    else
        DrawCylinderEx(a, b, r, r, 8, c);
}
// Insulated steam pipes with paired flange plates, split at the elbow.
static void conduit(Vector3 a, Vector3 b, float r, Color c) {
    bar(a, b, r, c);
    for (int i = 0; i < 2; i++) {
        float u = i ? .84f : .12f;
        bar(Vector3Lerp(a, b, u), Vector3Lerp(a, b, u + .04f), r * 1.28f, C(141b25));
        bar(Vector3Lerp(a, b, u + .012f), Vector3Lerp(a, b, u + .03f), r * 1.32f, C(ba7953));
    }
}
#include "ironworks/mill.h"
#include "ironworks/machinery.h"
static void factory(float t) {
    DrawCube(P(0, -1.5f, 0), 70, .2f, 42, (Color){0, 0, 0, 45});
    DrawCube(P(0, -.58f, 0), 19, 1.2f, 2.5f, C(302a30));
    apron(t);
    if (stage == 1) {
        quench(t / 60);
        return;
    }
    if (stage == 2) {
        skyport(t / 60);
        return;
    }
    if (stage == 3) {
        dynamo(t / 60);
        return;
    }
    // The converter bowl, a distant blast house and a cable-stayed crane.
    Vector3 tank = P(-6, 5, -11);
    smoothTube(add(tank, P(0, -4, 0)), tank, 1.4f, 3.1f, 17, C(835647));
    bar(tank, add(tank, P(0, 2, 0)), 3.1f, C(3e3636));
    bar(add(tank, P(0, 1.7f, 0)), add(tank, P(0, 1.85f, 0)), 3.18f, emissive(SUN));
    smoothTube(add(tank, P(0, 2, 0)), add(tank, P(0, 4, 0)), 3.12f, .86f, 17, C(402832));
    conduit(P(-6, 9, -11), P(-6, 15, -11), .67f, C(6d5141));
    conduit(P(-6, 12, -11), P(9, 12, -11), .54f, C(425166));
    for (int i = 0; i < 7; i++) {
        float a = i * .42f - 1.22f;
        Vector3 pipe = add(tank, P(sinf(a) * 3.24f, 0, cosf(a) * 3.24f));
        bar(add(pipe, P(0, -2.3f, 0)), add(pipe, P(0, 2.27f, 0)), .099f, C(ac6453));
    }
    DrawCube(P(10, 3, -14), 10, 12, 4, C(29364e));
    for (int i = 0; i < 47; i++) {
        Vector3 pane = P(5.5f + i % 10, 8 - i / 10, -11.95f);
        DrawCube(pane, .64f, .43f, .15f, slag(i+145) > .44f ? emissive(slag(i+97)>.35f?C(ffad4d):C(c4703c)) : INK);
    }
    // Travelling crucible on the rear catwalk.
    float shuttle = 3.4f * cosf(t * .011f) + 1.1f;
    Vector3 pot = P(shuttle, 6.47f, -6);
    for (int i = -1; i <= 1; i += 2)
        bar(add(pot, P(.86f * i, 0, 0)), P(shuttle + .86f * i, 8, -6.98f), .039f, C(181324));
    DrawCylinderEx(add(pot, P(0, -1.38f, 0)), pot, .69f, 1.15f, 14, C(804137));
    bar(pot, add(pot, P(0, .14f, 0)), 1.16f, emissive(C(ff8322)));
    DrawCube(P(shuttle, 7.89f, -6.68f), 2.34f, .46f, .6f, C(34253c));
    bar(P(4, -2, -7), P(4, 11, -7), .42f, C(814023));
    DrawCube(P(.5f, 8, -7), 11, .65f, .55f, C(a7662c));
    bar(P(-5, 8, -7), P(4, 11, -7), .041f, INK);
    bar(P(-2, 8, -7), P(4, 11, -7), .041f, INK);
    bar(P(-3, 8, -7), P(-3, 5, -7), .04f, INK);
    DrawCube(P(-3, 5, -7), .5f, .61f, .46f, SUN);
    for (int i = 0; i < 16; i++) {
        float x = 21.f * sinf(i * 43.71f), r = .34f + 1.86f * fabsf(sinf(i * 2.3f)),
              h = 7 + 7 * sinf(i * 1.74f);
        Vector3 top = P(x, h, -10 - i * 1.39f);
        DrawCylinderEx(add(top, P(0, -h - 2, 0)), top, r * 1.25f, r, 12, C(372934));
        for (int j = 0; j < 3; j++) {
            Vector3 v = add(top, P(0, -j * 1.6f - .14f, 0));
            bar(v, add(v, P(0, .25f, 0)), r * 1.18f, C(152537));
            if (i % 3 == 0)
                bar(add(v, P(0, .28f, 0)), add(v, P(0, .39f, 0)), r * 1.1f, emissive(SUN));
        }
    }
    for (int i = -1; i <= 1; i += 2) {
        float x = i * 10;
        for (int j = 0; j < 4; j++) {
            float z = -3 - 5 * j;
            DrawCube(P(x, 6, z), .67f, 21, .71f, C(754535));
            for (int y = 0; y < 3; y++)
                bar(P(x, y * 5, z), P(x, y * 5 + 5, z - 5), .19f, C(353244));
            bar(P(x + 1.6f * i, 10, z), P(x + 1.6f * i, -2, z), .42f, C(322333));
        }
        // Overhead feed line with a large, slowly turning shutoff valve.
        Vector3 valve = P(i * 8.58f, i > 0 ? 5.25f : 3.48f, -4.33f);
        Color brass = C(926040);
        conduit(P(valve.x, -1, valve.z), add(valve, P(0, 3.21f, 0)), .37f, brass);
        conduit(add(valve, P(0, 3.21f, 0)), P(i * 12.6f, valve.y + 3.21f, valve.z), .37f, brass);
        bar(valve, add(valve, P(0, 0, .72f)), .55f, C(17212e));
        bar(valve, add(valve, P(0, 0, .82f)), .46f, C(9d4321));
        for (int k = 0; k < 10; k++) {
            float a = k * PI / 5 + i * t * .005f;
            Vector3 rim = add(valve, P(.98f * cosf(a), .98f * sinf(a), .86f));
            Vector3 next = add(valve, P(.98f * cosf(a + PI / 5), .98f * sinf(a + PI / 5), .86f));
            bar(rim, next, .11f, brass);
            if (k % 2 == 0)
                bar(rim, add(valve, P(0, 0, .83f)), .073f, brass);
        }
        float h = i > 0 ? 7.8f : 6.8f;
        Vector3 lip = P(x * .93f, h, -2);
        bar(lip, P(i * 12, h, -3), .91f, C(2c2839));
        DrawCylinderEx(add(lip, P(0, -9, 0)), lip, .51f, .79f, 15, (Color){255, 90, 10, 106});
        DrawCylinderEx(lip, add(lip, P(0, .92f, 0)), 1.22f, 1.6f, 14, C(462b2a));
        for (int j = 0; j < 6; j++) {
            float a = j * PI / 5;
            Vector3 v = add(lip, P(1.24f * cosf(a), 0, 1.24f * sinf(a)));
            bar(v, add(v, P(.36f * cosf(a), .86f, .36f * sinf(a))), .093f, C(944c26));
        }
        bar(add(lip, P(0, .08f, 0)), add(lip, P(0, .16f, 0)), 1.32f, emissive(C(ff5d16)));
        bar(P(x * .91f, -.4f, 2), P(i * 5, -.8f, 14), .46f, C(3d3753));
    }
    for (int i = 0; i < 3; i++) {
        float y = 10.2f + i * 1.4f;
        bar(P(-17, y, -5), P(17, y, -5), .32f, C(31293b));
        for (int j = -5; j < 6; j++)
            bar(P(j * 3, y, -5), P(j * 3 + 3, y + 1.4f, -5), .12f, C(713b2d));
    }
    for (int i = 0; i < 183; i++) {
        float ax = i * 18.54f;
        float y = fmodf(t * (.014f + .006f * sinf(ax)) + i * 21.6f, 13) - 1;
        Vector3 p = P(13 * sinf(ax) + .92f * cosf(ax + y), y, 6 * cosf(i * 3.91f));
        bar(p, add(p, P(.012f, .08f + .07f * sinf(ax), 0)), .012f, emissive(i % 3 ? SUN : ROSE));
    }
}
static void casing(Slab s, int i) {
    Color panel[] = {C(725655), C(875342), C(534855), C(4e6876), C(593d34)};
    Vector3 p = s.p;
    DrawCube(p, 1.16f, .98f, 1.06f, C(171824));
    p.z = .53f;
    DrawCube(p, 1.08f, .90f, .13f, panel[(i * 17 + s.column * 23) % 5]);
    // Rolled metal lip with a recessed gasket, scuffed hinges and corner screws.
    DrawCube(add(p, P(0, .431f, .08f)), 1.04f, .036f, .057f, C(c2936b));
    DrawCube(add(p, P(0, -.396f, .084f)), 1.02f, .054f, .061f, C(221b25));
    if (s.kind == 1 && fittings[i] == 9)
        DrawCube(add(p, P(.308f, -.405f, .12f)), .31f, .029f, .02f, emissive(C(e35b1e)));
    if (s.kind == 1 && fittings[i] == 8) {
        float side = i % 2 ? 1 : -1;
        for (int j = -1; j <= 1; j += 2) {
            Vector3 hinge = add(p, P(.492f * side, .229f * j, .105f));
            bar(hinge, add(hinge, P(0, .14f, 0)), .054f, C(945e40));
        }
        if (i % 5 == 2) {
            DrawCube(add(p, P(-.061f, .17f, .087f)), .292f, .23f, .051f, C(221f2c));
            for (int j = 0; j < 3; j++)
                DrawCube(add(p, P(-.111f + .072f * j, .159f, .12f)), .043f, .116f, .01f,
                         j == 0 ? emissive(SUN) : C(ad7153));
        }
    }
    if (s.kind == 3) {
        powderCell(p);
    } else if (s.kind == 2) {
        Color col = C(34efff);
        bar(p, add(p, P(0, 0, .14f)), .405f, C(171b2d));
        bar(p, add(p, P(0, 0, .15f)), .338f, emissive(col));
        bar(p, add(p, P(0, 0, .16f)), .272f, C(132136));
        DrawSphereEx(add(p, P(0, 0, .18f)), .2f, 8, 10, emissive(col));
        for (int j = 0; j < 7; j++) {
            float a = PI * 2 * j / 7 + tick * .021f;
            Vector3 spot = add(p, P(.37f * cosf(a), .37f * sinf(a), .158f));
            bar(spot, add(spot, P(0, 0, .046f)), .04f, C(c5945c));
        }
        for (int j = -1; j <= 1; j += 2)
            DrawCube(add(p, P(.48f * j, 0, .09f)), .063f, .84f, .06f, emissive(col));
    } else {
        for (int j = -1; j <= 1; j += 2) {
            float off = i % 3 == 0 ? .27f : .39f;
            DrawCube(add(p, P(off * j, 0, .09f)), .1f, .91f, .09f, C(34323a));
            for (int k = -1; k <= 1; k += 2)
                DrawCube(add(p, P(off * j, .33f * k, .16f)), .07f, .06f, .05f, SUN);
        }
        panelDetail(p, i);
    }
}
static void turbine(void) {
    Vector3 core = slabs[0].p;
    if (!slabs[0].kind)
        return;
    for (int i = 1; i < 6; i++) {
        if (!slabs[i].kind)
            continue;
        Vector3 d = sub(slabs[i].p, core);
        Vector3 n = mul(Vector3Normalize(P(-d.y, d.x, 0)), .29f);
        Vector3 elbow = add(add(core, mul(d, .48f)), add(n, P(0, 0, -.64f)));
        bar(core, elbow, .37f, C(bf6437));
        bar(elbow, slabs[i].p, .34f, C(543f4c));
        bar(add(elbow, n), add(slabs[i].p, n), .068f, emissive(SUN));
        bar(elbow, add(elbow, P(0, 0, .5f)), .49f, C(432d36));
        bar(elbow, add(elbow, P(0, 0, .57f)), .27f, emissive(C(ff5f31)));
        bar(slabs[i].p, add(slabs[i].p, P(0, 0, .42f)), .93f, C(bd6938));
    }
    smoothOrb(core, 1.34f, 21, 28, C(312538));
    Color col = emissive(reactors > 1 ? ROSE : SEA);
    for (int i = 0; i < 18; i++) {
        float a = i * PI / 9 + tick * .026f;
        Vector3 d = P(cosf(a), sinf(a), 0);
        Vector3 p = add(core, mul(d, 1.35f));
        Vector3 lug = add(p, P(0, 0, .48f));
        bar(p, lug, .29f, C(875632));
        bar(lug, add(lug, mul(d, .34f)), .11f, col);
        if (i % 6 < heart * 2)
            bar(lug, add(lug, P(0, 0, .15f)), .16f, col);
    }
    bar(core, add(core, P(0, 0, 1.31f)), 1.11f, C(86634a));
    bar(core, add(core, P(0, 0, 1.34f)), 1.03f, col);
    bar(core, add(core, P(0, 0, 1.36f)), .87f, C(1b222f));
    smoothOrb(add(core, P(0, 0, 1.34f)), .56f + .06f * sinf(.19f * tick), 17, 20, col);
}
static void cannon(void) {
    Vector3 base = P(aim.x * .35f, 2.4f, 12);
    Vector3 forward = Vector3Normalize(sub(aim, base)),
            side = Vector3Normalize(Vector3CrossProduct(forward, P(0, 1, 0)));
    Color glow = emissive(magnet ? SEA : C(ff912b));
    bar(add(base, P(0, -1.2f, 0)), base, .96f, C(2a3041));
    base = sub(base, mul(forward, .42f * recall / 13));
    Color trim = C(c78336), steel = C(354554);
    bar(base, add(base, mul(forward, 2.63f)), .47f, steel);
    bar(base, add(base, mul(forward, 1.06f)), .49f, trim);
    for (int i = 0; i < 6; i++) {
        Vector3 a = add(base, mul(forward, i * .2f + 1.08f));
        bar(a, add(a, mul(forward, .15f)), .52f, C(1d2434));
        bar(a, add(a, mul(forward, .032f)), .54f, glow);
    }
    for (int i = -1; i <= 1; i += 2) {
        Vector3 a = add(base, mul(side, i * .59f));
        bar(a, add(a, mul(forward, 2.74f)), .163f, steel);
        for (int j = 0; j < 3; j++) {
            Vector3 q = add(a, mul(forward, .82f * j));
            bar(q, add(q, mul(forward, .16f)), .198f, trim);
            bar(q, add(q, mul(forward, .036f)), .20f, glow);
        }
        DrawCube(a, .38f, .68f, .55f, C(62391d));
        DrawCube(add(a, P(0, .338f, 0)), .28f, .041f, .39f, steel);
        bar(add(a, P(0, .19f, .28f)), add(a, P(0, .19f, .33f)), .076f, glow);
    }
    // A helical winding around the breech. The second contact rides the
    // recoil slide while the two hydraulic return lines flex at the elbow.
    Vector3 radialUp = Vector3CrossProduct(side, forward);
    Vector3 prior = {0};
    for (int j = 0; j <= 128; j++) {
        float u = j / 128.f, a = u * PI * 8.6;
        Vector3 normal = add(mul(side, cosf(a)), mul(radialUp, sinf(a)));
        Vector3 v = add(add(base, mul(forward, .183f + .8f * u)), mul(normal, .509f));
        if (j)
            smoothTube(prior, v, .038, .038, 8, C(b76739));
        prior = v;
    }
    for (int j = -1; j <= 1; j += 2) {
        Vector3 rail = add(base, mul(side, j * .66f));
        Vector3 socket = add(rail, mul(radialUp, .195f));
        for (int i = 0; i <= 19; i++) {
            float u = i / 19.f;
            Vector3 tip = add(socket, mul(forward, .23 + 1.81 * u));
            tip = add(tip, mul(side, j * (.057 + .11 * sinf(u * PI))));
            tip=add(tip,mul(radialUp,(.083+.004*recall)*sinf(u*PI)-.08*u));
            if(i) smoothTube(prior,tip,.042,.042,9,C(241f2b));
            if(i==1 || i==18) smoothTube(tip,add(tip,mul(forward,.09)),.067,.058,12,trim);
            prior=tip;
        }
        for(int n=0;n<3;n++){
            Vector3 pin=add(rail,P(j*.094f,.164-.153*n,.294));
            smoothTube(pin,add(pin,P(0,0,.046)),.047,.041,12,trim);
            smoothTube(add(pin,P(0,0,.047)),add(pin,P(0,0,.05)),.021,.021,6,C(11121c));
        }
    }
    Vector3 dial = add(base, P(0, .37f, .25f));
    bar(base, dial, .32f, C(121c2f));
    bar(dial, add(dial, P(0, 0, .036f)), .28f, trim);
    bar(dial, add(dial, P(0, 0, .042f)), .247f, emissive(C(101421)));
    float pointer = 3.14159f * rest / 172.f;
    bar(add(dial, P(0, 0, .05f)), add(dial, P(.185f * cosf(pointer), .185f * sinf(pointer), .05f)),
        .015f, glow);
    for (int j = 0; j < 9; j++) {
        float a = PI * j / 8;
        Vector3 v = P(cosf(a), sinf(a), 0);
        bar(add(add(dial, P(0, 0, .055f)), mul(v, .19f)),
            add(add(dial, P(0, 0, .055f)), mul(v, .228f)), .009f, emissive(j > 5 ? ROSE : MILK));
    }
    if (flight && magnet) {
        Vector3 up = Vector3CrossProduct(side, forward);
        for (int i = 0; i < 2; i++) {
            Vector3 prev = shell;
            for (int j = 1; j <= 23; j++) {
                float u = j / 23.f, a = u * 11 + i * PI + tick * .37f;
                Vector3 radial = add(mul(side, cosf(a)), mul(up, sinf(a)));
                Vector3 p = add(sub(shell, mul(dir, 6 * u)), mul(radial, .53f * sinf(u * PI)));
                bar(prev, p, .026f, emissive(i ? SEA : MILK));
                prev = p;
            }
        }
    }
    if (flight) {
        smoothOrb(shell, .32f, 9, 15, glow);
        DrawCylinderEx(shell, sub(shell, mul(dir, 3)), .24f, .016f, 10, emissive(MILK));
    }
}
#include "ironworks/rig.h"
static void render(void) {
    static Shader sky, metal;
    if (!sky.id) {
        sky = LoadShader(NULL, "fumes.fs");
        metal = LoadShader("foundry.vs", "foundry.fs");
    }
    float t = mode == TITLE ? age : tick, seconds = t / 60;
    Vector4 pulse = {blast.x, blast.y, blast.z + 1,
                     squeeze  ? -2.5f
                     : magnet ? -heat * .15f
                              : heat * .17f};
    if (crane.carrying)
        pulse = (Vector4){crane.p.x, crane.p.y, crane.p.z + .85f, .37f + .086f * sinf(t * .4f)};
    float zone = stage;
    SetShaderValue(sky, GetShaderLocation(sky, "zone"), &zone, SHADER_UNIFORM_FLOAT);
    SetShaderValue(sky, GetShaderLocation(sky, "clock"), &seconds, SHADER_UNIFORM_FLOAT);
    BeginShaderMode(sky);
    DrawRectangle(0, 0, 800, 450, WHITE);
    EndShaderMode();
    EndMode2D();
    Camera3D cam = {P(0, 5, 17), P(0, 3.2f, 0), P(0, 1, 0), 44, CAMERA_PERSPECTIVE};
    cam.position.x += kick * .018f * cosf(t * 1.7f);
    cam.position.y += kick * .013f * sinf(t * 2.31f);
    cam.fovy += .097f * kick;
    BeginMode3D(cam);
    BeginShaderMode(metal);
    SetShaderValue(metal, GetShaderLocation(metal, "zone"), &zone, SHADER_UNIFORM_FLOAT);
    SetShaderValue(metal, GetShaderLocation(metal, "clock"), &seconds, SHADER_UNIFORM_FLOAT);
    SetShaderValue(metal, GetShaderLocation(metal, "blast"), &pulse, SHADER_UNIFORM_VEC4);
    // One column is represented by its actual lower and upper faces. As
    // blocks rise or fall the contact shadows shrink back onto the rail.
    Vector4 occluders[13] = {0};
    if (stage < 3)
        for (int i = 0; i < blockCount; i++) {
            Slab s = slabs[i];
            if (!s.kind)
                continue;
            Vector4 *q = &occluders[s.column];
            if (!q->z) {
                q->x = s.p.x;
                q->y = s.p.y - .49f;
            }
            q->z = s.p.y + .49f;
            if (s.kind == 2)
                q->w = s.p.y;
        }
    SetShaderValueV(metal, GetShaderLocation(metal, "stacks[0]"), occluders, SHADER_UNIFORM_VEC4,
                    13);
    factory(t);
    if (stage == 3)
        turbine();
    for (int i = stage == 3; i < blockCount; i++)
        if (slabs[i].kind)
            casing(slabs[i], i);
    for (int i = 0; i < 360; i++)
        if (bits[i].life) {
            Cinder b = bits[i];
            if (b.size > .14f)
                DrawCubeV(b.p, P(b.size, b.size * .6f, b.size), C(915448));
            else
                DrawCylinderEx(b.p, sub(b.p, mul(b.v, 2)), b.size, .001f, 4,
                               emissive(stage == 1 && b.size == .065f ? SEA : b.life > 30 ? MILK : SUN));
        }
    // Billowing steam catches firelight where each stream meets the slag pool.
    for (int side = -1; stage < 2 && side <= 1; side += 2) {
        float x = side * 9.3f;
        Vector3 a = P(x - 3, -1.46f, -1.44f), b = P(x + 3, -1.46f, -1.44f);
        Vector3 c = add(b, P(0, 10, 0)), d = add(a, P(0, 10, 0));
        Color vapor = {74, 133, 251, 211};
        DrawTriangle3D(a, b, c, vapor);
        DrawTriangle3D(a, c, d, vapor);
    }
    if (crane.carrying)
        drawCrane();
    cannon();
    if (squeeze) {
        float r = (charged ? 3.35f : 2.45f) * squeeze / 12.f;
        DrawSphereEx(blast, r, 26, 44, (Color){21, 255, 255, 192});
        for (int i = 0; i < 19; i++) {
            float a = i * 2.54f + tick * .14f;
            Vector3 p = add(blast, P(cosf(a) * r, sinf(a) * r, 1.17f));
            bar(p, add(p, P(-sinf(a) * .71f, cosf(a) * .71f, 0)), .026f, emissive(SEA));
        }
    }
    for (int i = 0; i < 12; i++) {
        Detonation b = blasts[i];
        if (!b.life)
            continue;
        float g = b.life / 32.f;
        Color c = b.blue ? SEA : SUN;
        c.a = 144 + (int)(42 * g);
        DrawSphereEx(b.p, b.radius * (1.06f - g * g), 22, 40, c);
    }
    EndShaderMode();
    EndMode3D();
    beginLayout();
    for (int i = 0; i < 12; i++) {
        Detonation b = blasts[i];
        if (!b.life)
            continue;
        Vector2 p = GetWorldToScreenEx(b.p, cam, 800, 450);
        float r = b.radius * b.life;
        glow(p.x, p.y, r, b.blue ? SEA : C(ff6429));
        line(V(p.x - r, p.y), V(p.x + r, p.y), r * .022f, b.blue ? SEA : SUN);
    }
    if (hideHud())
        return;
    Vector2 target = GetWorldToScreenEx(aim, cam, 800, 450);
    Color color = crane.carrying ? SUN : magnet ? SEA : MILK;
    for (int i = 0; i < 4; i++) {
        DrawRing(target, 18, 22, t * 2 + i * 90, t * 2 + i * 90 + 45, 9, INK);
        DrawRing(target, 19, 21, t * 2 + i * 90, t * 2 + i * 90 + 45, 9, color);
    }
    DrawCircleV(target, 3, INK);
    DrawCircleV(target, 1.8f, color);
    if (flight) {
        Vector3 projected = add(shell, mul(dir, flight));
        Vector2 center = GetWorldToScreenEx(projected, cam, 800, 450);
        float r = charged ? 109 : magnet ? 80 : 51;
        DrawRing(center, r, r + 1, 0, 360, 66, Fade(magnet ? SEA : SUN, .76f));
    }
    craneHud(cam);
    if (reward)
        text("DOUBLE   +1 SHELL", 400, 66, 21, SUN);
    else if (timing)
        text("PERFECT MAGNET", 400, 66, 19, SEA);
    else if (!rest && flight && flight <= 9)
        text("MAGNET NOW", 400, 66, 20, SEA);
    pill(16, 14, 170, 41, Fade(INK, .86f));
    text(TextFormat("REACTORS   %02d", reactors), 101, 25, 18, SEA);
    pill(617, 14, 166, 41, Fade(INK, .86f));
    text(TextFormat("%07d", score), 700, 25, 19, MILK);
    text(stage == 3 ? (reactors > 1 ? "BREAK THE ARMS" : TextFormat("CORE   %d / 3", heart))
                    : (const char *[]){"01   SMELTER", "02   WATERWORKS", "03   SKY DOCK"}[stage],
         400, 23, 19, WHITE);
    pill(15, 387, 183, 49, Fade(INK, .87f));
    wcGlyph(WC_SOUTH, 36, 400, 22, "");
    text("SHELLS", 87, 393, 15, SUN);
    for (int i = 0; i < rounds; i++)
        DrawRectangle(29 + i * 10, 414, 7, 14, SUN);
    pill(608, 387, 175, 49, Fade(INK, .87f));
    wcGlyph(WC_EAST, 631, 400, 22, "");
    text("MAGNET", 693, 393, 15, SEA);
    DrawRectangle(621, 416, 148 * (172 - rest) / 172, 7, rest ? SUN : SEA);
    if (delay && mode == PLAY)
        text("MELTDOWN", 400, 87, 31, SUN);
}
