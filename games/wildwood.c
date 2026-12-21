#define SHOWCASE 3
#define STYLE 2
#define NAME "WILDWOOD"
#define RULE "Gather sunbuds. Leap or bark to clear logs."
#define TIP "Bark in midair to dash. Catch four blue fireflies to recharge."
#define MOVE "Steer"
#define PRIMARY "Leap"
#define SECONDARY "Bark"
#define PROMPT "Run"
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})

enum { ROWS = 40 };
typedef struct {
    float d, x, w, bloom;
    bool gone, picked, missed, sky;
    unsigned caught;
} Clearing;
static Clearing trail[ROWS];
static int dash, wave, glitter, skyWins, broken, finale;
static Vector3 burst, footprints[24];
static int reward, needed, buds, hp, invul, echo, chain, queued;
static float s, side, height, vy, vx, pace, clockRun, originX, originZ;
static float bend(float z) { return sinf(z * .069f) * 2.4f + sinf(z * .041f) * 2.1f; }
static float rand01(unsigned key) {
    key ^= key >> 16;
    key *= 0x7feb352d;
    key ^= key >> 15;
    key *= 0x846ca68b;
    key ^= key >> 16;
    return (key >> 8) * (1.f / 16777216.f);
}
static void reset(void) {
    dash = wave = glitter = skyWins = broken = finale = 0;
    needed = (int[]){10, 16, 22, 24}[difficulty];
    hp = (int[]){6, 4, 3, 3}[difficulty];
    reward = buds = invul = echo = chain = queued = score = 0;
    s = side = height = vy = vx = clockRun = 0;
    for (int i = 0; i < ROWS; i++) {
        float x = i == 0 ? 0 : (rand01(i + (difficulty == REMIX ? 247 : 772)) - .5f) * 5;
        float logx = fabsf(x) < 1.5f ? 2.25f * (i % 2 ? 1 : -1) : -x * .66f;
        if (i % 5 == 3)
            logx = x;
        trail[i] = (Clearing){14 + i * 13.f + rand01(i + 79) * 2,
                              logx,
                              1.35f + rand01(i + 101) * 1.4f,
                              x,
                              i < 2,
                              false,
                              false,
                              i == 1 || (i > 3 && rand01(i + 941) > .62f),
                              0};
    }
}
static void step(void) {
    if (dash)
        dash--;
    if (wave)
        wave--;
    if (glitter)
        glitter--;
    if (broken)
        broken--;
    if (reward)
        reward--;
    if (invul)
        invul--;
    if (echo)
        echo--;
    if (pressed(A, KEY_SPACE))
        queued = 9;
    if (queued && height < .001f) {
        vy = .22f;
        queued = 0;
        ping(5);
    }
    if (queued)
        queued--;
    height += vy;
    vy -= .012f;
    if (height < 0)
        height = vy = 0;
    if (!echo && pressed(B, KEY_X)) {
        originX = bend(s) + side;
        originZ = -s;
        echo = 158;
        wave = 20;
        if (height > .01f) {
            dash = 21;
            vy = 0;
            ping(9);
        } else
            ping(2);
    }
    if (dash) {
        height = Lerp(height, 2.14f, .31f);
        vy = 0;
    }
    float rate = (float[]){.148f, .187f, .213f, .226f}[difficulty];
    pace = rate * (1 + .28f * s / 535 - .14f * axis(1));
    pace += dash * .016f;
    s += pace;
    clockRun += pace;
    vx = Lerp(vx, .156f * axis(0), .24f);
    side = Clamp(side + vx, -3.64f, 3.64f);
    footprints[tick % 24] = P(bend(s) + side, height + .54f, -s);
    if (s > 512 && buds >= needed) {
        int note = (int)((s - 512) / 4.f) + 1;
        if (note > finale) {
            finale = note;
            ping(4 + note % 8);
        }
    }
    for (int i = 0; i < ROWS; i++) {
        Clearing *r = trail + i;
        float dz = r->d - s;
        if (r->sky && dash && fabsf(side - r->bloom) < 1.16f) {
            for (int j = 0; j < 4; j++) {
                if (fabsf(dz - (5.4f - 1.46f * j)) > .82f || (r->caught & (1 << j)))
                    continue;
                r->caught |= 1 << j;
                score += 100;
                ping(8 + j);
                spray(V(400, 237), SEA, 8);
                if (r->caught == 15) {
                    skyWins++;
                    glitter = 54;
                    score += 400;
                    echo = 0;
                }
            }
        }
        bool pulse = wave && dz >= -1 && dz < 6;
        if (!r->gone && pulse) {
            r->gone = true;
            burst = P(bend(r->d) + r->x, .4f, -r->d);
            broken = 22;
            score += 60;
            ping(3);
        }
        if (!r->gone && fabsf(dz) < .56f && height < .87f && fabsf(side - r->x) < r->w + .2f) {
            r->gone = true;
            if (!invul) {
                invul = 66;
                hp--;
                chain = 0;
                ping(0);
                if (!hp) {
                    finish("CAUGHT IN THORNS", false);
                    return;
                }
            }
        }
        if (!r->picked && (pulse || (fabsf(dz) < .98f && fabsf(side - r->bloom) < .94f))) {
            r->picked = true;
            buds++;
            chain++;
            if (chain % 5 == 0) {
                reward = 59;
                if (hp < 6)
                    hp++;
                else
                    score += 500;
                echo = 0;
            }
            score += 100 + 20 * Clamp(chain, 0, 8);
            ping(6 + chain % 6);
            spray(V(400, 253), SUN, 10);
        }
        if (!r->picked && !r->missed && dz < -1) {
            r->missed = true;
            chain = 0;
        }
    }
    if (s >= 540) {
        if (buds >= needed)
            score += hp * 500;
        finish(buds >= needed ? "THE GROVE AWAKES" : "TOO FEW SUNBUDS", buds >= needed);
    }
}
static void rod(Vector3 a, Vector3 b, float r, float r2, int sides, Color c) {
    DrawCylinderEx(a, b, r, r2, sides, c);
}
static void stone(Vector3 v, float radius, Color c) { DrawSphereEx(v, radius, 4, 7, c); }
static Color wind(Color c) {
    c.a = 181;
    return c;
}
// Each crown has a shaded core under a broken fringe of individually folded
// leaves.
static void tuft(Vector3 v, float radius, Color color, unsigned seed, int density) {
    stone(v, radius * .82f, Fade(color, .77f));
    for (int i = 0; i < density; i++) {
        unsigned id = seed + 433 * i;
        float angle = i * 2.39996f + rand01(id);
        float y = rand01(id + 45) * 1.9f - .96f;
        float extent = sqrtf(1 - y * y);
        Vector3 dir = P(cosf(angle) * extent, y, sinf(angle) * extent);
        Vector3 tip = Vector3Add(v, Vector3Scale(dir, radius * (.87f + .38f * rand01(id + 21))));
        tip.y -= .17f * radius;
        Vector3 root = Vector3Add(v, Vector3Scale(dir, .49f * radius));
        Vector3 mid = Vector3Lerp(root, tip, .49f);
        mid.y += radius * .085f;
        Vector3 edge =
            Vector3Scale(P(-sinf(angle), .6f * rand01(id + 77), cosf(angle)), radius * .21f);
        Vector3 left = Vector3Subtract(mid, edge), right = Vector3Add(mid, edge);
        Color hue = wind(ColorLerp(color, C(ffe569), rand01(id + 20) * .29f));
        DrawTriangle3D(root, left, tip, hue);
        DrawTriangle3D(root, tip, left, hue);
        DrawTriangle3D(root, right, tip, wind(color));
        DrawTriangle3D(root, tip, right, wind(color));
    }
}
// The crossing, the festival clearing, the autumn shrine, the lantern pass.
static void landmarks(float t) {
    const float gates[] = {34, 173, 314, 449};
    for (int i = 0; i < 4; i++) {
        float d = gates[i];
        if (d < s - 3 || d > s + 51)
            continue;
        float x = bend(d);
        Color wood = Fade(i == 2 ? C(d54929) : C(762d37), .90f);
        Color gold = Fade(SUN, .54f);
        for (int j = -1; j <= 1; j += 2) {
            Vector3 foot = P(x + j * 5.55f, 0, -d);
            Vector3 high = P(x + j * 5.26f, 6.5f, -d);
            rod(foot, high, .43f, .32f, 8, wood);
            rod(foot, Vector3Lerp(foot, high, .24f), .59f, .44f, 7, C(364256));
            for (int b = 0; b < 3; b++) {
                float u = .23f + b * .31f;
                rod(Vector3Lerp(foot, high, u), Vector3Lerp(foot, high, u + .022f), .49f - .04f * b,
                    .49f - .04f * b, 9, gold);
            }
            if (i == 2 || i == 0) {
                Vector3 v = P(x + j * 6.98f, 6.65f, -d);
                rod(v, P(x, 6.1f, -d), .35f, .32f, 7, wood);
                rod(Vector3Add(v, P(j * .36f, .54f, 0)), P(x, 6.41f, -d), .24f, .28f, 7, C(24304a));
            }
        }
        Vector3 prev = P(x - 5.6f, 5.6f, -d);
        for (int b = 1; b <= 18; b++) {
            float q = b / 18.f;
            Vector3 v =
                P(x - 5.6f + 11.2f * q, 5.66f - .83f * sinf(q * PI), -d + .17f * sinf(q * 5 + t));
            rod(prev, v, .053f, .043f, 4, C(804534));
            prev = v;
            if ((b + i) % 3 == 0) {
                Vector3 end =
                    Vector3Add(v, P(.13f * sinf(b + t * 2), -.39f - rand01(81 * i + b) * .45f, 0));
                rod(v, end, .024f, .023f, 4, SUN);
                stone(end, .33f, i % 2 ? gold : Fade(C(ff6541), .54f));
                rod(Vector3Add(end, P(0, .27f, 0)), Vector3Add(end, P(0, .37f, 0)), .25f, .12f, 6,
                    C(412444));
                rod(Vector3Add(end, P(0, -.32f, 0)),
                    Vector3Add(end, P(.11f * sinf(t * 4 + b), -.71f, 0)), .06f, .017f, 4, ROSE);
            } else if (i == 1 || i == 3) {
                Vector3 tail = Vector3Add(v, P(.29f * cosf(b + t * 2), -.85f, .29f * sinf(b + t)));
                Color c = b % 2 ? C(f28a49) : C(44bbbc);
                DrawTriangle3D(v, tail, Vector3Add(v, P(.34f, 0, 0)), c);
                DrawTriangle3D(v, Vector3Add(v, P(.34f, 0, 0)), tail, c);
            }
        }
    }
}
static void forest(float time, Camera3D cam) {
    DrawPlane(P(0, -.021f, -s - 20), V(160, 140), (Color){0, 0, 0, 51});
    // Skip entire clusters outside the chase camera's horizontal cone.
    Vector3 facing = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    float roof = tanf(atan2f(facing.y, -facing.z) + cam.fovy * DEG2RAD * .5f);
    Color trunks = Fade(C(71433f), .90f);
    Color leaf[] = {C(dbae27), C(92be33), C(ed6c29), C(38885a), C(90af19), C(f2be39)};
    for (int i = (int)(s / 2) - 4; i < s / 2 + 30; i++)
        for (int j = -1; j <= 1; j += 2) {
            unsigned k = (unsigned)(i + 51) * 2831 + j * 397;
            float d = 2 * i + rand01(k) * 1.65f;
            float dz = d + cam.position.z;
            if (dz < -2)
                continue;
            float edge = bend(d);
            if ((d > 71 && d < 126 && j < 0) || (d > 227 && d < 291 && j > 0) ||
                (d > 483 && d < 526)) {
                // Bankside reeds and drifting paper lights replace the understory.
                if (d < s + 37) {
                    for (int q = 0; q < 5; q++) {
                        float off = rand01(k + q * 131);
                        float u = rand01(k + q + 322);
                        Vector3 v = P(edge + j * (3.49f + off * .79f), 0, -d - u * 2);
                        rod(v, Vector3Add(v, P(.2f * sinf(u + time), .22f + .72f * u, 0)), .066f,
                            .009f, 4, C(7bb963));
                    }
                    if (rand01(k + 176) > .44f) {
                        Vector3 v = P(edge + j * (5.1f + rand01(k + 32) * 9), .08f, -d);
                        rod(v, Vector3Add(v, P(0, .09f, 0)), .41f, .46f, 5, C(893f33));
                        rod(Vector3Add(v, P(0, .09f, 0)),
                            Vector3Add(v, P(0, .52f + .09f * sinf(time + k), 0)), .21f, .26f, 6,
                            Fade(SUN, .54f));
                    }
                }
                continue;
            }
            float x = edge + j * (5.3f + rand01(k + 1) * 7 + Clamp((d - 470) * .45f, 0, 23));
            float r = .39f + rand01(k + 2) * .78f;
            float h = 7.45f + rand01(k + 3) * 4;
            Vector3 base = P(x, -.5f, -d), top = P(x + (rand01(k + 8) - .5f) * 4, h, -d + 1);
            Color c = leaf[(int)(rand01(k + 6) * 6)];
            if (d > 42 && d < 136)
                c = ColorLerp(C(eb6494), C(ffe8c4), rand01(k + 13));
            float dx = x - cam.position.x;
            float lateral = fabsf(dx * facing.z + dz * facing.x);
            float ahead = dx * facing.x - dz * facing.z;
            bool visible = lateral < 1.18f * ahead + 4;
            if (visible)
                rod(base, top, r, r * .43f, 8, trunks);
            if (cam.position.y + roof * (ahead + 7) > 3.8f && lateral < 1.18f * ahead + 10)
                for (int b = 0; b < 3; b++) {
                    Vector3 v = P(top.x + (rand01(k + b * 11) - .68f) * j * 6,
                                  h - 1 + rand01(k + b * 21) * 3, -d + rand01(k + b * 17) * 6 - 3);
                    rod(Vector3Lerp(base, top, .47f + b * .13f), v, r * .38f, .1f, 6, trunks);
                    float rad = 1.38f + rand01(k + b * 33) * 1.29f;
                    tuft(v, rad, b == 1 ? leaf[(int)(rand01(k + 40) * 6)] : c, k + 17 * b,
                         d < s + 25 ? 27 : 5);
                    if (d < s + 30)
                        for (int a = 0; a < 3; a++) {
                            unsigned id = k + b * 421 + a * 563;
                            Vector3 branch =
                                Vector3Add(v, P(sinf(7.4f * a + b) * 2, rand01(id + 8) - 1.65f,
                                                cosf(2.4f * a + b) * 2));
                            branch.y = fmaxf(5.4f, branch.y);
                            rod(Vector3Lerp(v, top, .47f), branch, .118f, .037f, 5, trunks);
                            tuft(branch, .6f + rand01(id + 79) * .66f, c, id, d < s + 17 ? 17 : 6);
                        }
                }
            stone(P(x + j * 10, 3, -d - 1), 4 + rand01(k + 9) * 3, C(226151));
            if (d > s + 42)
                continue;
            if (visible)
                for (int a = 0; a < 4; a++) {
                    float angle = k + a * 1.56f;
                    rod(Vector3Lerp(base, top, .21f),
                        P(x + cosf(angle) * r * 2.5f, -.17f, -d + sinf(angle) * r * 3), r * .54f,
                        .12f, 6, trunks);
                }
            for (int a = 0; a < 6; a++) {
                unsigned q = k + 81 * a;
                Vector3 bush =
                    P(edge + j * (5.00f + rand01(q + 12) * 4), -.25f, -d - rand01(q + 31) * 2);
                float size = .55f + rand01(q + 2) * 1.32f;
                tuft(bush, size, ColorLerp(C(105049), C(8cc939), rand01(q + 1)), q,
                     d < s + 17 ? 30 : 6);
            }
            if (d > s + 21)
                continue;
            for (int a = 0; a < 18; a++) {
                unsigned q = k + 323 * a;
                Vector3 v =
                    P(edge + j * (2.67f + rand01(q + 91) * 3.2f), 0, -d - rand01(q + 24) * 2);
                float scale = .17f + rand01(q + 2) * .52f;
                Color green = wind(ColorLerp(C(2a903d), C(c9da3d), rand01(q + 1)));
                for (int b = -2; b <= 2; b++) {
                    float z = v.z + b * .04f;
                    DrawTriangle3D(P(v.x - .11f, 0, z), P(v.x + .12f, 0, z),
                                   P(v.x + b * .24f, scale * (1 - b * b * .13f), z - .13f), green);
                }
                if (rand01(q + 32) > .66f)
                    stone(P(v.x, scale - .04f, v.z), .097f, wind((a % 3 == 0) ? MILK : C(ff8082)));
            }
            for (int a = 0; a < 7; a++) {
                unsigned q = k + a * 77;
                Vector3 pt = P(edge + 4.7f * sinf(q * 3.8f + time * .54f),
                               .4f + fmodf(rand01(q + 1) * 5 + 100 - time * .58f, 5), -d);
                float a = time * 2.2f + q;
                Vector3 tip = Vector3Add(pt, P(.18f * sinf(a), .15f, .18f * cosf(a)));
                Vector3 middle = Vector3Lerp(pt, tip, .5f);
                Vector3 raised = Vector3Add(middle, P(0, .04f, 0));
                for (int l = -1; l <= 1; l += 2) {
                    Vector3 wing =
                        Vector3Add(middle, P(l * .071f * cosf(a), 0, -l * .071f * sinf(a)));
                    Color hue = wind(l == 1 ? SUN : C(ef6e10));
                    DrawTriangle3D(pt, wing, raised, hue);
                    DrawTriangle3D(tip, raised, wing, hue);
                    DrawTriangle3D(raised, wing, pt, hue);
                    DrawTriangle3D(wing, raised, tip, hue);
                }
            }
        }
}
static void fox(float x, float y, float z, float t) {
    Color fur = invul && tick % 10 < 4 ? ROSE : Fade(C(e9d5ca), .63f);
    Color dark = C(3c2934);
    float leap = height > .08f ? .8f : sinf(t);
    y += .073f * fabsf(leap);
    Vector3 hip = P(x, y + .52f, z + .19f), head = P(x + vx, y + .75f, z - .52f);
    rod(hip, head, .31f, .24f, 9, fur);
    stone(hip, .307f, fur);
    stone(head, .34f, fur);
    for (int i = -1; i <= 1; i += 2) {
        Vector3 ear = P(head.x + i * .34f, head.y + .56f, head.z);
        rod(P(head.x + .20f * i, head.y + .095f, head.z), ear, .145f, .018f, 5, dark);
        rod(P(head.x + .20f * i, head.y + .105f, head.z + .057f), Vector3Lerp(head, ear, .91f),
            .125f, 0, 5, fur);
        for (int j = -1; j <= 1; j += 2) {
            Vector3 h = P(x + .175f * i, y + .54f, z + j * .32f - .06f);
            Vector3 paw = P(h.x, y + .108f + .13f * fabsf(leap), h.z + .35f * j * leap + .094f * i);
            Vector3 knee = Vector3Lerp(h, paw, .48f);
            knee.z -= .13f * j;
            rod(h, knee, .143f, .10f, 8, fur);
            rod(knee, paw, .1f, .066f, 7, fur);
            stone(paw, .079f, dark);
            rod(paw, P(paw.x, paw.y - .10f, paw.z - .059f), .089f, .073f, 6, dark);
        }
    }
    Vector3 scarf = P(head.x, head.y - .10f, head.z + .185f);
    rod(scarf, Vector3Add(scarf, P(0, .155f, 0)), .374f, .343f, 12, C(eb272c));
    Vector3 last = scarf, a = hip;
    for (int k = 1; k <= 10; k++) {
        float q = k * .10f;
        Vector3 b = P(x + (.25f * cosf(t * .5f - q) - vx * 2 - .86f) * q,
                      y + .54f + q * .43f - .19f * sinf(q * 4 + t * .44f), z + .19f + q * .84f);
        float width = .04f + .20f * sinf(PI * q);
        Color tuft = k < 8 ? Fade(C(e18944), .63f) : fur;
        rod(a, b, .04f + .20f * sinf(PI * (q - .1f)), width, 10, tuft);
        for (int l = 0; l < 7; l++) {
            float ang = l * 2 * PI / 7 + k * .3f;
            Vector3 direction = P(0, cosf(ang), sinf(ang));
            Vector3 root = Vector3Add(b, Vector3Scale(direction, width * .72f));
            Vector3 tip = Vector3Add(b, Vector3Scale(direction, width * 1.26f));
            tip.x -= .152f;
            rod(root, tip, .059f, 0, 4, tuft);
        }
        a = b;
        Vector3 c = P(scarf.x + .20f + q * (.64f + .16f * sinf(t * .46f + q * 4)),
                      scarf.y + q * (.28f + .21f * sinf(q * 8 + t * .68f)), scarf.z + q * 1.35f);
        rod(last, c, .075f, .063f, 4, k == 9 ? SUN : C(ff2738));
        last = c;
    }
}
// The last grove opens into a clearing watched by the two keepers.
static void keeper(float x, float z, int dir, float t) {
    Color gold = Fade(SUN, .54f), silver = Fade(C(9ef8ff), .54f);
    Vector3 shoulders = P(x, 1.68f, z), hip = P(x - dir * 1.69f, 1.65f, z - .23f);
    rod(hip, shoulders, .49f, .57f, 9, silver);
    stone(shoulders, .57f, silver);
    stone(hip, .49f, silver);
    for (int j = -1; j <= 1; j += 2)
        for (int k = 0; k < 2; k++) {
            Vector3 top = k ? hip : shoulders;
            top.z += j * .22f;
            Vector3 joint = P(top.x + (k ? .32f : -.04f) * dir, 1.f, top.z);
            Vector3 hoof = P(top.x - .21f * j, .02f, top.z);
            rod(top, joint, .3f, .12f, 7, silver);
            rod(joint, hoof, .115f, .075f, 6, gold);
        }
    float bow = buds >= needed ? Clamp((s - 527) / 10, 0, 1) : 0;
    Vector3 head =
        P(x + dir * (.52f + bow * .65f), 3.16f + .095f * sinf(t * 1.68f) - bow * 1.15f, z + .16f);
    rod(shoulders, head, .46f, .22f, 9, silver);
    stone(head, .36f, silver);
    rod(head, Vector3Add(head, P(dir * .41f, -.18f, .47f)), .31f, .14f, 7, silver);
    for (int j = -1; j <= 1; j += 2) {
        stone(Vector3Add(head, P(.147f * dir, .07f, j * .295f)), .066f, INK);
        rod(head, Vector3Add(head, P(-dir * .48f, .43f, j * .45f)), .15f, .02f, 6, gold);
        Vector3 a = head;
        for (int k = 1; k <= 5; k++) {
            Vector3 b =
                Vector3Add(head, P(j * (.14f * k + .23f * sinf(.81f * k)), .32f * k, j * .20f * k));
            rod(a, b, .098f - k * .012f, .081f - k * .012f, 6, gold);
            if (k > 1)
                rod(a, Vector3Add(a, P(-dir * .56f, .48f, j * .21f)), .07f, .004f, 5, gold);
            a = b;
        }
    }
}
static void home(float t) {
    for (int j = -1; j <= 1; j += 2)
        keeper(bend(540) + j * 4, -545, j * -1, t);
    if (buds >= needed && s > 509) {
        float u = Clamp((s - 509) / 28, 0, 1);
        for (int i = 0; i < buds; i++) {
            float f = fmodf(t * .53f + rand01(i * 142), 1);
            float a = rand01(i * 231) * 2 * PI + f * 4;
            float r = sin(f * PI) * (1.55f + rand01(i * 64) * 2);
            Vector3 start = P(bend(s) + side, height + .81f, -s);
            Vector3 end = P(bend(540) + (i % 2 ? 3 : -3), 3.8f, -545);
            Vector3 flower = Vector3Lerp(start, end, f);
            flower.x += cosf(a) * r;
            flower.y += r * (1 + .7f * sinf(a));
            stone(flower, .132f * u, Fade(SUN, .54f));
            flower.y += .20f * u;
            stone(flower, .062f * u, Fade(MILK, .54f));
        }
    }
    for (int i = 0; i < 230; i++) {
        float a = rand01(i * 11) * PI, r = 4.32f + rand01(i * 51) * 1.36f;
        float x = bend(540) + r * cosf(a), y = r * sinf(a) + .5f * sinf(i + t * 2);
        stone(P(x, y, -540 + rand01(i * 57) * 2), .02f + .071f * rand01(i),
              Fade(i % 3 ? SUN : MILK, .54f));
    }
}

// The alert idle pose faces back down the path. Its cheek ruff, scarf
// pin and eye highlights have enough detail for the close title camera.
static void portrait(float t) {
    Color ivory = Fade(C(fff3de), .63f), cream = Fade(C(dac0ac), .63f);
    Color amber = Fade(C(e98b3e), .63f), coal = Fade(C(221323), .54f);
    float breath = .018f * sinf(2.5f * t);
    Vector3 hip = P(.24f, .46f, -.45f), chest = P(-.02f, .61f + breath, .08f);
    Vector3 head = P(-.06f, .993f + breath, .246f);
    Vector3 prev = hip;
    for (int i = 1; i <= 17; i++) {
        float q = i / 17.f;
        Vector3 v =
            P(.24f + 1.10f * q, .46f - .23f * sinf(q * PI) + q * q * (.213f + .086f * sinf(2 * t)),
              -.45f + .23f * q + .25f * sinf(q * 5 + t));
        float r = .042f + .204f * sinf(q * PI);
        rod(prev, v, .042f + .204f * sinf((q - 1.f / 17) * PI), r, 13, i > 12 ? ivory : amber);
        for (int j = 0; j < 9; j++) {
            float a = j * 2.4f + i;
            Vector3 tt = Vector3Add(v, P(.11f, r * cosf(a), r * sinf(a)));
            rod(v, tt, .077f, .005f, 5, i > 12 ? ivory : amber);
        }
        prev = v;
    }
    rod(hip, chest, .34f, .304f, 12, cream);
    DrawSphereEx(hip, .343f, 9, 14, cream);
    DrawSphereEx(chest, .321f, 9, 14, ivory);
    for (int i = -1; i <= 1; i += 2) {
        for (int j = 0; j < 2; j++) {
            Vector3 leg = Vector3Add(j ? hip : chest, P(i * .18f, 0, 0));
            Vector3 paw = P(leg.x - .025f, .083f, leg.z + .129f + .044f * i);
            rod(leg, paw, .16f, .077f, 10, ivory);
            DrawSphereEx(paw, .094f, 6, 9, coal);
        }
    }
    rod(chest, head, .266f, .289f, 16, ivory);
    Color silk = Fade(C(e62631), .54f);
    rod(P(-.024f, .62f, .147f), P(-.048f, .759f, .206f), .367f, .33f, 18, silk);
    prev = P(-.32f, .66f, .11f);
    for (int i = 1; i <= 19; i++) {
        float q = i / 19.f;
        Vector3 v = P(-.32f - q * .72f, .65f + .16f * q * sinf(2 * t + 4 * q), .11f - q * .83f);
        rod(prev, v, .074f, .077f, 5, i == 17 ? SUN : silk);
        prev = v;
    }
    stone(P(-.218f, .62f, .45f), .089f, SUN);
    stone(P(-.243f, .62f, .509f), .045f, SEA);
    DrawSphereEx(head, .389f, 13, 22, ivory);
    for (int i = -1; i <= 1; i += 2) {
        Vector3 base = Vector3Add(head, P(i * .232f, .197f, -.033f));
        Vector3 tip = Vector3Add(head, P(i * (.345f + .023f * sinf(3 * t + i)), .633f, -.074f));
        rod(base, tip, .164f, .009f, 8, coal);
        rod(Vector3Add(base, P(0, 0, .038f)), Vector3Lerp(base, tip, .87f), .158f, .02f, 9, amber);
        rod(Vector3Add(base, P(0, 0, .088f)),
            Vector3Add(Vector3Lerp(base, tip, .72f), P(0, 0, .06f)), .119f, .013f, 7,
            Fade(C(f49d91), .54f));
        for (int j = 0; j < 5; j++) {
            Vector3 root = Vector3Add(head, P(i * .264f, -.014f - j * .036f, .066f));
            rod(root, Vector3Add(root, P(i * (.212f - .019f * j), -.061f - .026f * j, .056f)),
                .113f, .001f, 6, j % 2 ? cream : ivory);
        }
        Vector3 cheek = Vector3Add(head, P(i * .192f - .036f, -.115f, .211f));
        DrawSphereEx(cheek, .149f, 9, 15, ivory);
        for (int j = 0; j < 3; j++) {
            Vector3 root = Vector3Add(cheek, P(.021f * i, .018f - .036f * j, .146f));
            rod(root, Vector3Add(root, P(i * (.253f - .012f * j), .034f - .045f * j, .039f)), .007f,
                .001f, 5, Fade(C(684743), .54f));
        }
        Vector3 eye = Vector3Add(head, P(i * .171f - .055f, .043f, .329f + i * .026f));
        DrawSphereEx(eye, .086f, 10, 16, coal);
        DrawSphereEx(Vector3Add(eye, P(-.025f, -.005f, .052f)), .053f, 9, 12, SEA);
        DrawSphereEx(Vector3Add(eye, P(-.039f, .004f, .069f)), .043f, 8, 12, coal);
        DrawSphereEx(Vector3Add(eye, P(-.058f, .027f, .09f)), .016f, 6, 9, WHITE);
        rod(Vector3Add(eye, P(-.049f * i, .097f, 0)), Vector3Add(eye, P(.054f * i, .109f, -.045f)),
            .024f, .007f, 6, amber);
    }
    Vector3 nose = Vector3Add(head, P(-.083f, -.079f, .527f));
    rod(Vector3Add(head, P(-.046f, -.112f, .224f)), nose, .174f, .081f, 12, ivory);
    DrawSphereEx(nose, .077f, 9, 13, coal);
    DrawSphereEx(Vector3Add(nose, P(-.027f, .048f, .045f)), .016f, 6, 9, WHITE);
}

static void render(void) {
    static Shader grove;
    static int eyeLoc, foxLoc, timeLoc, waveLoc;
    if (!grove.id) {
        grove = LoadShader("grove.vs", "grove.fs");
        waveLoc = GetShaderLocation(grove, "bark");
        eyeLoc = GetShaderLocation(grove, "eye");
        foxLoc = GetShaderLocation(grove, "pup");
        timeLoc = GetShaderLocation(grove, "t");
    }
    float t = mode == TITLE ? GetTime() : tick / 60.f;
    Vector3 pup = P(bend(s) + side, height, -s);
    Vector3 view = P(bend(s) + side * .64f, 2.86f + .22f * height, 4.54f - s);
    if (mode == TITLE)
        view = P(-2.12f + .16f * sinf(t * .5f), 1.42f, 2.85f);
    Camera3D cam = {view, P(bend(s + 7) + side * .46f, .94f, -s - 6), P(0, 1, 0), 61,
                    CAMERA_PERSPECTIVE};
    if (mode == TITLE)
        cam.target = P(-.11f, 1.22f, -3.5f);
    DrawRectangleGradientV(0, 0, 800, 450, C(ffefb4), C(63c4c4));
    if (s > 420) {
        float f = Clamp((s - 420) / 61, 0, 1);
        DrawRectangleGradientV(0, 0, 800, 450, Fade(C(272463), f), Fade(C(fc7978), f));
        for (int i = 0; i < 120; i++)
            DrawCircle(800 * rand01(i * 45), 219 * rand01(i * 73), .92f, Fade(MILK, f * .8f));
        float x = 400 + cosf(s * .036f) * 151;
        DrawCircleGradient(V(x, 93), 111, Fade(SUN, .6f * f), Fade(SUN, 0));
        DrawCircle(x, 93, 39, Fade(MILK, f));
        for (int layer = 0; layer < 3; layer++) {
            Vector2 prev = V(-12, 232);
            for (int i = 0; i < 65; i++) {
                float u = i * 13 - 13 + (s - 482) * .16f;
                float h = 158 + layer * 20 + 17 * sinf(i * .36f + layer) +
                          11 * cosf(i * .9f - layer * 4) + 17 * rand01(i * 21 + layer);
                Vector2 v = V(u, h);
                Color rock = Fade(layer == 0 ? C(e2949e) : layer == 1 ? C(9f6b91) : C(643f75), f);
                DrawTriangle(prev, V(prev.x, 280), v, rock);
                DrawTriangle(v, V(prev.x, 280), V(u, 280), rock);
                prev = v;
            }
        }
        for (int i = 0; i < 15; i++) {
            float u = fmodf(i * 1.16f + t * .11f, 1);
            Vector2 pt = V(u * 900 - 50, 95 + 40 * sinf(i * 4.23f + t * .48f));
            for (int j = -1; j <= 1; j += 2)
                line(pt, Vector2Add(pt, V(j * (3 + i % 4), sinf(5 * t + i) * 3)), 1.45f,
                     Fade(INK, f));
        }
    }
    if (mode != TITLE) {
        cam.fovy += 9 * sinf(PI * dash / 21.f);
        cam.position.y += height * .36f;
        cam.target.y += height * .39f;
        view = cam.position;
    }
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(grove);
    SetShaderValue(grove, eyeLoc, &view, SHADER_UNIFORM_VEC3);
    SetShaderValue(grove, foxLoc, &pup, SHADER_UNIFORM_VEC3);
    SetShaderValue(grove, timeLoc, &t, SHADER_UNIFORM_FLOAT);
    Vector3 bark = P(originX, wave ? .1f + (20 - wave) * .37f : 0, originZ);
    SetShaderValue(grove, waveLoc, &bark, SHADER_UNIFORM_VEC3);
    forest(t, cam);
    landmarks(t);
    if (s > 484)
        home(t);
    for (int i = 0; i < ROWS; i++) {
        Clearing r = trail[i];
        float z = -r.d, c = bend(r.d);
        if (r.d < s - 3 || r.d > s + 48)
            continue;
        if (r.sky && r.d - s < 30) {
            for (int j = 0; j < 4; j++) {
                float d = r.d - 5.4f + 1.46f * j;
                if ((r.caught & (1 << j)) || d < s - .9f)
                    continue;
                Vector3 center = P(bend(d) + r.bloom, 2.42f + .37f * sinf(j * .99f + t * 2), -d);
                stone(center, .16f, Fade(C(22eeff), .54f));
                for (int dir = -1; dir <= 1; dir += 2) {
                    Vector3 wing =
                        Vector3Add(center, P(.36f * dir, .19f + .16f * cosf(t * 19 + j), .05f));
                    rod(center, wing, .054f, .097f, 4, Fade(MILK, .54f));
                }
            }
        }
        if (!r.gone) {
            float x = r.x + c;
            rod(P(x - r.w, .35f, z), P(x + r.w, .35f, z), .39f, .34f, 10, C(6c223d));
            for (int a = 0; a < 8; a++) {
                float X = x - r.w + 2 * r.w * (a + .5f) / 8;
                rod(P(X, .51f, z + .13f), P(X - .14f, .86f + rand01(i * 8 + a) * .25f, z + .26f),
                    .145f, 0, 5, ROSE);
            }
        }
        if (!r.picked) {
            float x = r.bloom + c, y = 1 + .18f * sinf(3 * t + i);
            for (int j = 0; j < 7; j++) {
                float a = t + 2 * PI * j / 7;
                rod(P(x, y, z), P(x + .585f * cosf(a), y + .585f * sinf(a), z), .15f, 0, 5,
                    Fade(SUN, .54f));
            }
            stone(P(x, y, z + .04f), .25f, Fade(MILK, .54f));
        }
    }
    if (mode == TITLE)
        portrait(t);
    else
        fox(pup.x, height, -s, clockRun * 1.47f);
    if (mode != TITLE && (dash || wave || chain >= 3 || glitter)) {
        Vector3 prior[2] = {0};
        for (int i = 1; i < 24 && i < tick; i++) {
            int index = (tick - i + 24) % 24;
            float q = 1 - i / 24.f;
            Vector3 anchor = footprints[index];
            if (anchor.z > view.z - .81f)
                break;
            for (int dir = -1; dir <= 1; dir += 2) {
                float a = t * 12 - i * .33f;
                Vector3 point =
                    Vector3Add(anchor, P(dir * (.54f + .19f * cosf(a)), dir * .32f * sinf(a), 0));
                Color light = Fade(dash || glitter ? SEA : SUN, .54f);
                if (i > 1 && (dash || glitter))
                    rod(prior[dir > 0], point, .031f * q, .025f * q, 5, light);
                prior[dir > 0] = point;
                stone(point, (.039f + .031f * rand01(index * 69 + 54)) * q, light);
                point.x += dir * .32f * rand01(i + 43);
                point.y += .46f * rand01(i + 93);
                stone(point, .029f * q, Fade(WHITE, .54f));
            }
        }
    }
    if (broken) {
        float q = 1 - broken / 22.f;
        for (int i = 0; i < 32; i++) {
            float v = rand01(i * 34) - .5f;
            Vector3 pt =
                Vector3Add(burst, P(v * (3.41f + q * 7), q * (1 - q) * (4 + 7 * rand01(i * 97)),
                                    q * (rand01(i * 23) * 3 - 2)));
            rod(pt, Vector3Add(pt, P(.34f * cosf(q * 12 + i), .33f * sinf(q * 12 + i), .08f)),
                .112f * (1 - q), .018f, 5, i % 3 ? C(9b4541) : Fade(SUN, .54f));
        }
    }
    if (wave) {
        float radius = .1f + (20 - wave) * .37f;
        for (int i = 0; i < 42; i++) {
            float a = 2 * PI * i / 42, b = 2 * PI * (i + 1) / 42;
            rod(P(originX + radius * cosf(a), .34f, originZ + radius * sinf(a)),
                P(originX + radius * cosf(b), .34f, originZ + radius * sinf(b)), .046f, .046f, 5,
                Fade(SEA, .54f));
        }
    }
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (hideHud())
        return;
    pill(17, 16, 219, 39, Fade(INK, .83f));
    text(TextFormat("SUNBUDS  %02d/%02d", buds, needed), 125, 26, 19, SUN);
    pill(590, 16, 191, 39, Fade(INK, .83f));
    text(TextFormat("%06d", score), 673, 26, 21, MILK);
    DrawRing(V(755, 35), 9, 14, 0, 360 * (1 - echo / 158.f), 36, echo ? GRAY : SEA);
    for (int j = 0; j < hp; j++)
        star(40 + j * 24, 72, 10, ROSE);
    if (glitter || reward) {
        pill(264, 56, 272, 29, Fade(INK, .85f));
        text(glitter ? "SKY CHAIN   +800" : "CHAIN!   BARK READY", 400, 62, 16, SUN);
    }
    if (!echo && !dash && !wave && mode == PLAY) {
        for (int i = 0; i < ROWS; i++) {
            float d = trail[i].d - s;
            if (trail[i].sky && d > 5 && d < 11) {
                pill(308, 382, 184, 38, Fade(INK, .82f));
                wcHint(331, 401, 24, height > .01f ? WC_EAST : WC_SOUTH, "",
                       height > .01f ? "Sky dash" : "Leap");
            }
        }
    }
    if (chain > 1) {
        pill(698, 59, 70, 29, Fade(INK, .76f));
        text(TextFormat("x%d", chain), 733, 65, 18, SUN);
    }
    pill(287, 26, 227, 15, INK);
    pill(290, 29, 3 + 218 * s / 540, 9, SEA);
}
