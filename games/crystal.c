#define STYLE 2
#define SHOWCASE 4
#define NAME "CRYSTAL DEPTHS"
#define RULE "Power Starwell. Turn its prisms and defeat the hydra."
#define TIP "Switch weapons with West or E. Explore the shrines for keys."
#define MOVE "Walk"
#define PRIMARY "Attack"
#define SECONDARY "Dash"
#define PROMPT "Enter"
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})
#include "crystal/logic.h"
static bool hydraMusic(void) { return fight && !victory && remaining > 0; }
static float fraction(unsigned k) {
    k ^= k >> 16;
    k *= 0x7feb352d;
    k ^= k >> 15;
    k *= 0x846ca68b;
    k ^= k >> 16;
    return (k >> 8) * (1.f / 16777216.f);
}
static void column(Vector3 a, Vector3 b, float r, float top, int facets, Color color) {
    DrawCylinderEx(a, b, r, top, facets, color);
    a.y = -a.y;
    b.y = -b.y;
    DrawCylinderEx(a, b, r, top, facets, color);
}
static void gem(Vector3 a, Vector3 b, float r, Color c) {
    unsigned k = (unsigned)(3500 + 23 * a.x + 31 * a.z);
    float cut = .52f + .34f * fraction(k);
    Vector3 middle = Vector3Lerp(a, b, cut);
    int sides = 4 + (int)(fraction(k + 8) * 5);
    float shoulder = r * (.47f + fraction(k + 1) * .56f);
    column(a, middle, r, shoulder, sides, c);
    column(middle, b, shoulder, 0, sides, c);
}
static void titleCavern(float t) {
    DrawCube(P(0, 25, 0), 125, 4, 125, Fade(C(130e30), .46f));
    Color ore[] = {C(3961ff), C(13f4da), C(d953ff), C(8bd6ff), C(8f5aff)};
    for (int i = 0; i < 55; i++) {
        unsigned k = 731 * i + 400;
        float a = i * 2.399963f, r = 33 + fraction(k) * 5;
        float x = cosf(a) * r, z = sinf(a) * r;
        float radius = 4 + fraction(k + 7) * 4;
        Color rock = Fade(ColorLerp(C(100e29), C(192848), fraction(k + 1)), .46f);
        column(P(x, 0, z), P(x * 1.26f, 24, z * 1.26f), radius, radius * 2, 8, rock);
        for (int j = 0; j < 5; j++) {
            unsigned id = k + 3 + j * 19;
            float size = 1 + fraction(id) * 4;
            float dx = x * .92f + fraction(id + 1) * 5 - 2.5f,
                  dz = z * .92f + fraction(id + 2) * 5 - 2.5f;
            column(P(dx, 0, dz), P(dx, 1 + fraction(id + 3) * 9, dz), size, size * .7f, 6, rock);
            DrawCylinderEx(P(dx, 23, dz), P(dx * 1.05f, 7 + fraction(id + 13) * 12, dz * 1.05f),
                           size * 1.57f, .13f, 6, rock);
        }
        if (i == 4 || i == 18 || i == 39 || i == 52 || i == 15) {
            for (int u = -10; u < 10; u++) {
                float m = .67f + fraction(k + u + 13) * .048f;
                float ox = x * m - sinf(a) * u * .21f, oz = z * m + cosf(a) * u * .21f;
                column(P(ox, 0, oz), P(ox * 1.18f, 16 + fraction(k + u) * 4, oz * 1.18f), .23f,
                       .18f, 5, Fade(WHITE, .24f));
                DrawSphereEx(P(ox, .32f + .2f * sinf(t * 9 + u), oz), .83f, 4, 6,
                             Fade(WHITE, .24f));
            }
        } else if (fraction(k + 13) > .23f) {
            Color c = Fade(ore[(int)(fraction(k + 27) * 5)], .74f);
            for (int j = 0; j < 4 + (int)(fraction(k + 22) * 7); j++) {
                unsigned id = k + j * 804;
                float size = .24f + fraction(id) * (1.1f + .64f * fraction(k + 4));
                float dx = cosf(a) * (25 + fraction(id + 1) * 4) + sinf(a) * cosf(id) * 3;
                float dz = sinf(a) * (25 + fraction(id + 1) * 4) - cosf(a) * cosf(id) * 3;
                gem(P(dx, 0, dz),
                    P(dx + 6 * fraction(id + 2) - 3, size * 6 + fraction(id + 11) * 3,
                      dz + 6 * fraction(id + 6) - 3),
                    size, c);
            }
        }
        for (int j = 0; j < 2; j++) {
            float m = 1 + fraction(k + j + 4) * .4f;
            DrawCylinderEx(P(x * .45f, 25, z * .45f),
                           P(x * .38f * m, 10 + fraction(k + j + 6) * 12, z * .38f * m), 3 * m, 0,
                           7, rock);
        }
    }
    for (int i = 0; i < 240; i++) {
        float x = 52 * fraction(i + 531) - 26, z = 52 * fraction(i * 8 + 180) - 26;
        float y = fmodf(13 * fraction(i + 799) + .38f * t, 13);
        DrawSphereEx(P(x + .63f * sinf(t * .7f + i), y, z), .023f + .031f * fraction(i * 57), 3, 4,
                     i % 3 ? SEA : MILK);
    }
}
static Vector3 localPt(float x, float y, float z) {
    return P(hull.x + x * cosf(yaw) + z * sinf(yaw), y, hull.y + x * sinf(yaw) - z * cosf(yaw));
}
static Vector3 heightAt(Vector2 p, float y) { return P(p.x, y, p.y); }
static void link3(Vector3 a, Vector3 b, float r, float r2, Color c) {
    smoothTube(a, b, r, r2, r > .22f ? 16 : 9, c);
}
static void ball(Vector3 p, float r, Color c) {
    smoothOrb(p, r, r > .37f ? 14 : 6, r > .37f ? 24 : 10, c);
}
#include "crystal/optics.h"
#include "crystal/stones.h"
#include "crystal/delver.h"
static void ridge(float t) {
    // Generate only the visible shoreline. Low foreground cliffs preserve sightlines.
    Color ore[] = {C(53dcff), C(50ffd2), C(da6eff), C(5addba),
                   C(ff876a), C(857cff), C(ffbe63), C(aa70fa)};
    for (int i = (int)floorf(hull.x / 2) - 12; i <= hull.x / 2 + 12; i++)
        for (int j = (int)floorf(hull.y / 2) - 14; j <= hull.y / 2 + 10; j++) {
            unsigned id = (i + 128) * 1351u + (j + 128) * 919u;
            Vector2 v = V(2 * i + fraction(id) * 1.03f, 2 * j + fraction(id + 57) * 1.03f);
            float d = coast(v, true);
            if (d < .72f)
                continue;
            float near = 1000;
            int k = 0;
            for (int m = 0; m < ROOMS; m++) {
                float r = Vector2DistanceSqr(lake[m], v);
                if (r < near) {
                    near = r;
                    k = m;
                }
            }
            float roof = Clamp((hull.y - v.y + 6) * .12f, .04f, 1);
            float nearSide = Clamp((fabsf(v.x - hull.x) - 2.1f) * .36f, 0, 1);
            float clear = Clamp((hull.y - v.y + 1.1f) * .34f, 0, 1);
            roof *= fmaxf(nearSide, clear);
            float w = fraction(id + 21);
            float h = .28f + roof * (1.1f + w * 3.17f + 1.3f * sinf(.47f * v.x + .36f * v.y));
            h = fmaxf(h, .45f);
            Color rock = Fade(ColorLerp(C(111029), C(274164), .66f * fraction(id + 99)), .46f);
            float r = Clamp(d + .56f, 1.4f, 2.31f);
            Vector3 root = heightAt(v, -.48f), top = heightAt(v, h);
            link3(root, top, r, r * (.66f + w * .31f), rock);
            if (d < 2.64f && roof > .15f)
                link3(root, heightAt(v, -h), r, r * (.72f + w * .26f), rock);
            if (d > 5.4f || roof < .18f)
                continue;
            Color hue = ColorLerp(ore[k], C(4775ff), fraction(id + 511) * .5f);
            if (d < 3.5f && w < .32f && roof > .51f && (k == 1 || k == 6 || k == 0)) {
                for (int u = -4; u <= 4; u++) {
                    float x = v.x + u * .19f;
                    float z = v.y + 1.22f + fraction(id + u) * .44f;
                    column(P(x, 0, z), P(x, h + .04f, z - .5f), .14f, .12f, 5, Fade(WHITE, .24f));
                    DrawSphereEx(P(x, .13f + .11f * sinf(t * 9 + u), z), .34f, 3, 6,
                                 Fade(WHITE, .24f));
                }
            } else if (d < 4.1f && ((k == 3 && w > .46f) || w > .89f)) {
                // The garden's trumpet fungi sprout in eccentric whorls.
                for (unsigned a = 0; a < 3 + id % 5; a++) {
                    float phi = a * 2.4f + w * 7;
                    Color cap = ColorLerp(hue, C(dd709f), fraction(id + 501) * .73f);
                    Vector3 base = Vector3Add(top, P(.91f * cosf(phi), -.27f, .91f * sinf(phi)));
                    float size = (.31f + .81f * fraction(id + 137 * a)) * roof;
                    Vector3 tip =
                        Vector3Add(base, P(.32f * cosf(phi), .32f + size, .32f * sinf(phi)));
                    link3(base, tip, .089f, .086f, C(264852));
                    link3(tip, Vector3Add(tip, P(0, .23f, 0)), .56f * size, .14f * size, cap);
                    link3(tip, Vector3Add(tip, P(0, -.09f, 0)), .55f * size, .22f * size, SUN);
                }
            } else if (fraction(id + 19) < .47f) {
                for (unsigned m = 0; m < 2 + id % 4; m++) {
                    float phi = m * 2.4f + id;
                    float size = (.28f + fraction(id + m * 69 + 13) * .84f) * (.31f + .94f * roof);
                    Vector3 b = Vector3Add(top, P(cosf(phi) * .74f, -.71f, .74f * sinf(phi)));
                    gem(b,
                        Vector3Add(b, P(size * cosf(phi), size * (1.4f + 2.2f * fraction(id + 85)),
                                        size * sinf(phi))),
                        size * .43f, Fade(hue, .74f));
                }
            }
        }
    for (int i = 0; i < 196; i++) {
        float x = fraction(i * 311) * 40, z = fraction(i * 831) * 32;
        x -= 40 * floorf((x - hull.x + 20) / 40);
        z -= 32 * floorf((z - hull.y + 16) / 32);
        float y = fmodf(7 * fraction(i * 49) + t * .4f, 7);
        DrawSphereEx(P(x + .44f * sinf(t + i), y, z), .023f + .042f * fraction(i * 17), 3, 4,
                     i % 3 ? SEA : SUN);
    }
}
static void relicsOfTheFlood(float t) {
    // Half-sunken colonnades crown the northern bank. Caps follow broken arches.
    for (int m = 0; m < ROOMS; m++) {
        if (Vector2Distance(lake[m], hull) > 27)
            continue;
        bool garden = m == 1 || m == 3;
        int count = m == 7 ? 9 : m == 0 ? 4 : 5;
        Vector3 last = P(0, 0, 0);
        for (int i = 0; i < count; i++) {
            unsigned seed = 1197 * m + 336 * i;
            float u = i / (float)(count - 1);
            float angle = (u - .5f) * 1.67f;
            float r = radius[m] - .62f;
            Vector2 x = Vector2Add(lake[m], V(r * sinf(angle), -r * cosf(angle)));
            if (garden) {
                unsigned id = seed + 371;
                if (i == 1 || i == count - 1) {
                    // Curled fern fiddleheads catch the reflected water.
                    int stems = i == 1 ? 5 : 3;
                    for (int j = 0; j < stems; j++) {
                        float bend = 1.91f * fraction(id + 71 * j) - .92f;
                        Vector3 tip = heightAt(x, 0);
                        int height = 7 + 6 * fraction(id + j * 281);
                        for (int k = 0; k < height; k++) {
                            float w = k / (float)height;
                            Vector3 p =
                                Vector3Add(tip, P(.23f * bend + .085f * sinf(t * .69f + w * 4 + j),
                                                  .41f, .12f * sinf(j * 3.5f)));
                            link3(tip, p, .072f, .057f, C(208074));
                            if (k > 1)
                                link3(p,
                                      Vector3Add(
                                          p, P((k % 2 ? 1 : -1) * (.58f - .33f * w), .24f, .15f)),
                                      .119f, 0, k % 2 ? C(298782) : C(199d96));
                            tip = p;
                        }
                        ball(tip, .143f, j % 3 ? C(ffa76f) : SEA);
                    }
                } else {
                    int stalks = 3 + 6 * fraction(id * 7);
                    for (int j = 0; j < stalks; j++) {
                        float a = j * 2.4f + i;
                        float h = 1.12f + 3.31f * fraction(id + j);
                        Vector3 b = heightAt(x, 0);
                        Vector3 tip =
                            Vector3Add(b, P(1.3f * cosf(a) + .3f * sinf(t + a), h, 1.3f * sinf(a)));
                        link3(b, tip, .18f, .04f, C(137368));
                        link3(tip, Vector3Add(tip, P(.29f * cosf(a), .42f, .29f * sinf(a))), .18f,
                              0, j % 3 ? C(60ceba) : SUN);
                    }
                }
                continue;
            }
            if (m == 7 || m == 0) {
                x.y -= 1.15f;
            }
            float h = 1.38f + 3.88f * fraction(seed + 11);
            if (m == 7)
                h += 2;
            Vector3 top = heightAt(x, h);
            Color c = Fade(C(41507a), .46f);
            column(heightAt(x, 0), top, .56f, .46f, 8, c);
            column(heightAt(x, .45f), heightAt(x, .75f), .78f, .68f, 8, c);
            column(heightAt(x, h - .22f), top, .57f, .78f, 8, c);
            column(top, heightAt(x, h + .16f), .72f, .71f, 8, SUN);
            if (i && fraction(seed + 18) > .32f) {
                link3(last, top, .29f, .32f, c);
                Vector3 mid = Vector3Lerp(last, top, .5f);
                Vector3 chain = Vector3Add(mid, P(.22f * sinf(t + i), -1.32f, .12f * cosf(t)));
                link3(mid, chain, .046f, .053f, C(c1834c));
                link3(chain, Vector3Add(chain, P(0, -.66f, 0)), .21f, .27f, C(ff9123));
                ball(Vector3Add(chain, P(0, -.71f, 0)), .29f, SUN);
            }
            last = top;
        }
        // Schools of lantern fish swim below the layer of refraction.
        for (int f = 0; f < 12; f++) {
            float a = t * (.44f + m * .015f) + .031f * f + m;
            float r = radius[m] * (.48f + .29f * fraction(f * 53 + m));
            Vector3 fish =
                P(lake[m].x + r * cosf(a), -.38f + .09f * sinf(f + t), lake[m].y + r * sinf(a));
            Vector3 tip = Vector3Add(fish, P(.63f * sinf(a), 0, -.63f * cosf(a)));
            link3(fish, tip, .138f, .014f, f % 3 ? SEA : C(ff8798));
            link3(tip, Vector3Add(tip, P(.19f * sinf(a + t * 7), 0, -.21f * cosf(a))), .014f, .129f,
                  SUN);
        }
    }
}
static void doors(void) {
    if (unlocked())
        return;
    for (int i = 8; i < 10; i++) {
        Vector2 v = Vector2Normalize(delta(i));
        Vector2 m = Vector2Add(lake[routes[i][0]], Vector2Scale(v, 10.2f));
        for (int j = -5; j <= 5; j++) {
            Vector2 p = Vector2Add(m, V(.58f * v.y * j, -.58f * v.x * j));
            float h = 2.82f + .4f * cosf(j);
            gem(heightAt(p, 0), heightAt(p, h), .53f, Fade(C(ff2571), .74f));
        }
        for (int j = -1; j <= 1; j++) {
            Vector2 p = Vector2Add(m, V(1.24f * v.y * j, -1.24f * v.x * j));
            ball(heightAt(p, 3.2f), .34f, j < beamEnd() - 1 ? SUN : INK);
        }
    }
}
#include "crystal/relics.h"
static void relic(int i, float t) {
    Vector2 p = lake[i];
    bool live = !(treasures & (1 << i));
    Color c = live ? (i <= 4 ? SUN : SEA) : C(24609c);
    if (i <= 4 && !unsealed(i)) {
        c = C(774480);
        for (int j = 0; j < 7; j++) {
            float a = j * 2 * PI / 7;
            Vector3 root = P(p.x + cosf(a) * 1.11f, .21f, p.y + sinf(a) * 1.11f);
            link3(root, heightAt(p, 3.39f), .136f, .051f, C(965069));
        }
    }
    Vector3 base = heightAt(p, .22f);
    column(heightAt(p, 0), base, 1.62f, 1.47f, 9, C(33273b));
    column(base, heightAt(p, .38f), 1.33f, 1.29f, 9, c);
    for (int a = 0; a < 7; a++) {
        float phi = a * 2 * PI / 7;
        Vector3 v = Vector3Add(base, P(cosf(phi), 0, sinf(phi)));
        gem(v, Vector3Add(v, P(.59f * cosf(phi), live ? 1.29f : .31f, .59f * sinf(phi))), .23f, c);
    }
    if (!live)
        return;
    Vector3 pos = heightAt(p, 2 + .31f * sinf(t * 2));
    if (i <= 4) {
        ball(pos, .76f, C(ffb830));
        ball(Vector3Add(pos, P(-.29f, .55f, .40f)), .14f, MILK);
    } else
        for (int j = -1; j <= 1; j += 2)
            link3(pos, Vector3Add(pos, P(0, 1.2f * j, 0)), .84f, 0, c);
    for (int j = 0; j < 14; j++) {
        float a = j * 2.39996f + t;
        ball(Vector3Add(pos, P(1.41f * cosf(a), .69f * sinf(2 * a + t), 1.41f * sinf(a))), .077f,
             MILK);
    }
}
// Sweep a continuous neck along a moving arc. Adjacent rings share
// tangent frames so scale highlights can travel from heart to jaw.
static Vector3 spinePoint(Vector3 a, Vector3 b, int id, float t, float u) {
    Vector3 p = Vector3Lerp(a, b, u);
    p.y += sinf(u * PI) * (id == 1 ? 3.94f : 2.58f);
    p.x += sinf(u * PI) * ((id - 1) * 2 + .67f * sinf(t * 2 + u * PI + id));
    return p;
}
static void serpent(Vector3 heart, Vector3 head, int id, float t, Color hide, Color glow) {
    Vector3 prev[25], normal[25], side = {1, 0, 0};
    for (int i = 0; i <= 36; i++) {
        float u = i / 36.f;
        Vector3 p = spinePoint(heart, head, id, t, u);
        Vector3 axis = Vector3Normalize(Vector3Subtract(spinePoint(heart, head, id, t, u + .01f),
                                                        spinePoint(heart, head, id, t, u - .01f)));
        Vector3 top = Vector3Normalize(Vector3CrossProduct(axis, side));
        side = Vector3CrossProduct(top, axis);
        float r = .98f - .36f * u + .039f * sinf(PI * (u * 15 - id));
        Vector3 last = {0}, ln = {0}, old = {0}, on = {0};
        rlBegin(RL_TRIANGLES);
        for (int k = 0; k <= 24; k++) {
            float a = PI * k / 12;
            Vector3 n = Vector3Add(Vector3Scale(side, cosf(a)), Vector3Scale(top, sinf(a)));
            Vector3 v = Vector3Add(p, Vector3Scale(n, r));
            if (k && i) {
                Color c = k >= 16 && k <= 21 ? Fade(ColorLerp(hide, C(f5b974), .38), .69) : hide;
                rlColor4ub(c.r, c.g, c.b, c.a);
                smoothVertex(old, on);
                smoothVertex(prev[k], normal[k]);
                smoothVertex(last, ln);
                smoothVertex(last, ln);
                smoothVertex(prev[k], normal[k]);
                smoothVertex(v, n);
            }
            if (i) {
                old = prev[k];
                on = normal[k];
            }
            last = prev[k] = v;
            ln = normal[k] = n;
        }
        rlTexCoord2f(0, 0);
        rlEnd();
        if (i >= 4 && i < 32 && i % 4 == 0) {
            Vector3 root = Vector3Add(p, Vector3Scale(top, .73f * r));
            Vector3 tip = Vector3Add(root, Vector3Subtract(Vector3Scale(top, 1.08f - .44f * u),
                                                           Vector3Scale(axis, .54f)));
            smoothTube(root, tip, .26, .01, 10, glow);
        }
    }
}
static void hydra(float t) {
    Vector3 heart = heightAt(lake[7], 1.34f);
    heart.z -= 4;
    Color black = Fade(C(351959), .74f), scale = Fade(C(8a479a), .74f);
    ball(heart, 2.76f, black);
    for (int i = 0; i < 17; i++) {
        float a = i * 2.39996f;
        Vector3 spine = Vector3Add(heart, P(cosf(a) * 2, 1.36f, sinf(a) * 1.88f));
        gem(spine, Vector3Add(spine, P(cosf(a), 2.8f + 1.15f * sinf(i * 7 + t * .82f), sinf(a))),
            .63f, scale);
    }
    for (int i = 0; i < 3; i++) {
        if (!heads[i])
            continue;
        Vector2 p = headPos(i);
        Vector3 head = heightAt(p, 2.63f + .28f * sinf(t * 4 + i));

        bool ready = fight && i == exposed() && breath() >= 32 && breath() < 111;
        Color enamel = (Color[]){C(176c82), C(752f86), C(94284c)}[i];
        Color glow = ready ? SUN : (Color[]){C(4dffe7), C(de8bff), C(ff386b)}[i];
        Color hide = Fade(ready ? C(ce671a) : enamel, .69f);
        if (ready || (fight && i == exposed() && breath() < 32)) {
            if (!ready) glow = ROSE;
            for (int j = 0; j < 20; j++) {
                float a = t * 3 + j * PI * .1f;
                ball(
                    Vector3Add(head, P(1.78f * cosf(a), .7f + .21f * sinf(a * 2), 1.78f * sinf(a))),
                    .087f, glow);
            }
        }
        serpent(heart,head,i,t,hide,glow);
        ball(head, 1.24f, hide);
        // The middle crown is a fan, the western head has long barbels,
        // and the eastern head has two pairs of curled tusks.
        if (i == 1)
            for (int j = -3; j <= 3; j++) {
                float a = .35f * j;
                Vector3 root = Vector3Add(head, P(.92f * sinf(a), .84f * cosf(a), -.25f));
                Vector3 point = Vector3Add(root, P(1.7f * sinf(a), 1.65f * cosf(a), -1.2f));
                link3(root, point, .35f, .035f, hide);
                link3(Vector3Lerp(root, point, .75f), point, .123f, .01f, glow);
            }
        Vector3 jaw = Vector3Add(head, P(0, -.39f, 1.08f));
        link3(jaw, Vector3Add(jaw, P(0, .49f, 0)), 1, .83f, hide);
        float gape = fight && i == exposed() ? .58f * Clamp(1 - fabsf(breath() - 17.f) / 17, 0, 1) : 0;
        Vector3 chin = Vector3Add(jaw, P(0, -.48f - gape, .09f));
        link3(chin, Vector3Add(chin, P(0, .22f, .11f)), .73f, .93f, hide);
        ball(Vector3Add(jaw, P(0, -.13f, .61f)), .52f, glow);
        for (int dir = -1; dir <= 1; dir += 2) {
            Vector3 eye = Vector3Add(head, P(.66f * dir, .52f, .88f));
            ball(eye, .298f, SUN);
            Vector3 brow = Vector3Add(eye, P(-.22f * dir, .1f, .145f));
            link3(brow, Vector3Add(brow, P(.78f * dir, .56f, -.23f)), .145f, .046f, black);
            link3(Vector3Add(eye, P(0, .21f, .18f)), Vector3Add(eye, P(0, -.014f, .284f)), .089f,
                  .058f, INK);
            if (i == 0) {
                Vector3 root = Vector3Add(jaw, P(.68f * dir, .03f, .51f));
                for (int k = 1; k <= 10; k++) {
                    float u = k * .1f;
                    Vector3 tip = Vector3Add(jaw, P(dir * (.68f + u * 2.39f),
                        .48f * sinf(5 * u + t * 2) * u - .78f * u, .51f + 1.61f * sinf(3 * u)));
                    link3(root, tip, .093f - .056f * u, .076f - .046f * u, glow);
                    root = tip;
                }
                ball(root, .14f, SEA);
            } else if (i == 2) {
                Vector3 base = Vector3Add(chin, P(.71f * dir, 0, .39f));
                Vector3 bend = Vector3Add(base, P(.57f * dir, .38f, .64f));
                link3(base, bend, .26f, .17f, MILK);
                link3(bend, Vector3Add(bend, P(-.12f * dir, .83f, -.12f)), .17f, .01f, MILK);
            }
            Vector3 horn = Vector3Add(head, P(.71f * dir, .7f, -.35f));
            if (i != 1)
                link3(horn, Vector3Add(horn, P(dir * (i ? .67f : 1.12f), i ? 1.55f : .73f, -.74f)),
                      .41f, .017f, ready ? SUN : glow);
            Vector3 tooth = Vector3Add(jaw, P(.58f * dir, .1f, .65f));
            for (int toothNo = 0; toothNo < 3; toothNo++) {
                Vector3 cusp = Vector3Add(jaw, P((.13f + .14f * toothNo) * dir, .079f, .91f));
                link3(cusp, Vector3Add(cusp, P(0, -.33f, .087f)), .093f, 0, MILK);
            }
            for (int j = 0; j < 4; j++) {
                Vector3 frill = Vector3Add(head, P(dir * .82f, .36f - .21f * j, .37f));
                link3(frill, Vector3Add(frill, P(dir * (.99f - .16f * j), .46f - .26f * j, -.36f)),
                      .21f, 0, ready ? SUN : ROSE);
            }
            link3(tooth, Vector3Add(tooth, P(0, -.65f, .15f)), .18f, .007f, MILK);
        }
        for (int k = 0; k < heads[i]; k++)
            ball(Vector3Add(head, P((k - (heads[i] - 1) * .5f) * .39f, 1.96f, .87f)), .145f, glow);
    }
}
static void hunters(float t) {
    for (int i = 0; i < PACK; i++) {
        Hunter a = creatures[i];
        if (!a.life || Vector2Distance(hull, a.p) > 24)
            continue;
        Vector3 center = heightAt(a.p, .86f + .167f * sinf(t * 4 + i));
        Color c = a.hit ? MILK : C(ff2758);
        ball(center, .71f, C(6d1748));
        if (a.kind == 3) {
            for (int side = -1; side <= 1; side += 2) {
                Vector3 wing = Vector3Add(center, P(side * 1.62f, .33f * sinf(t * 4), -.41f));
                link3(center, wing, .55f, .08f, C(975eff));
                link3(wing, Vector3Add(center, P(0, .13f, .67f)), .067f, .14f, ROSE);
                ball(wing, .19f, SUN);
            }
        } else if (a.kind == 4) {
            bool warning = (tick + i * 17) % 104 > 75;
            for (int dir = -1; dir <= 1; dir += 2) {
                Vector3 claw = Vector3Add(center, P(dir * 1.16f, .22f, .64f));
                link3(center, claw, .173f, .12f, C(af2d3e));
                for (int j = -1; j <= 1; j += 2)
                    link3(claw, Vector3Add(claw, P(.31f * j, .13f, .63f)), .23f, .041f,
                          warning ? SUN : ROSE);
                for (int k = -1; k <= 1; k++)
                    link3(center, Vector3Add(center, P(dir, -.61f, .46f * k)), .12f, .03f, ROSE);
            }
        } else if (a.kind == 2) {
            Vector2 tail = Vector2Normalize(Vector2Subtract(a.p, hull));
            for (int j = 1; j < 7; j++)
                ball(Vector3Add(center,
                                P(tail.x * .34f * j, .27f * sinf(t * 8 + j), tail.y * .34f * j)),
                     .57f - .071f * j, j % 2 ? c : INK);
        } else
            for (int j = 0; j < 8; j++) {
                float phi = j * PI / 4 + t * .84f;
                Vector3 tip =
                    Vector3Add(center, P(1.37f * cosf(phi), a.kind ? .95f : .47f * sinf(t * 3 + j),
                                         1.37f * sinf(phi)));
                link3(center, tip, .32f, .05f, c);
                if (a.kind)
                    ball(tip, .136f, SUN);
            }
        ball(Vector3Add(center, P(0, .43f, .42f)), .42f, c);
        ball(Vector3Add(center, P(0, .61f, .68f)), .17f, MILK);
    }
    for (int i = 0; i < SHOTS; i++)
        if (shots[i].ttl) {
            Vector3 v = heightAt(shots[i].p, .5f);
            link3(v, Vector3Subtract(v, Vector3Scale(heightAt(shots[i].v, 0), 9)), .28f, .02f,
                  ROSE);
            ball(v, .37f, C(ff1740));
            ball(Vector3Add(v, P(0, .19f, .19f)), .23f, SUN);
        }
}
static void fx(float t) {
    if (pulse > 11) {
        float q = (36 - pulse) / 25.f;
        for (int i = 0; i < 63; i++) {
            float a = i * 2.39996f;
            float r = .07f + q * (range() + fraction(i) * .34f);
            Vector3 base = P(source.x + r * cosf(a), .09f, source.y + r * sinf(a));
            link3(base,
                  Vector3Add(base,
                             P(-.29f * cosf(a), .15f + (1 - q) * fraction(i + 1), -.29f * sinf(a))),
                  .082f * (1 - q), .004f, i % 4 ? SEA : MILK);
        }
    }
    if (flash) {
        float q = 1 - flash / 38.f;
        for (int i = 0; i < 51; i++) {
            float a = i * 2.39996f;
            float r = (2.4f + fraction(i + 77) * 3.25f) * q;
            float h = .083f + (1 - q) * (fraction(i + 51) * 2 + q * (7 + 11 * fraction(i)));
            Vector3 b = P(burst.x + r * cosf(a), h, burst.y + r * sinf(a));
            Vector3 dir =
                P(.37f * sinf(t * 11 + i), .57f * cosf(t * 8 + i), .47f * sinf(t * 9 + i));
            link3(b, Vector3Add(b, Vector3Scale(dir, 1 - q)), .144f * (1 - q), 0,
                  i % 3 ? SUN : SEA);
        }
    }
}
static Vector2 chart(Vector2 v) { return V(691 + v.x * 1.85f, 98 + v.y * 1.49f); }
static void render(void) {
    static Shader basin;
    static int loc[6], overlayDepthLoc, rayLoc;
    if (!basin.id) {
        basin = LoadShader("basin.vs", "basin.fs");
        rayLoc = GetShaderLocation(basin, "rays[0]");
        overlayDepthLoc = GetShaderLocation(basin, "overlayDepth");
        const char *uniforms[] = {"eye", "beacon", "lantern", "sound", "t", "lagoon"};
        for (int i = 0; i < 6; i++)
            loc[i] = GetShaderLocation(basin, uniforms[i]);
    }
    float t = mode == TITLE ? GetTime() : tick / 60.f;
    foundations();
    Vector3 look = heightAt(hull, 1.21f);
    if (powered() && !fight) {
        float f = Clamp((13.f - Vector2Length(hull)) / 6.f, 0, 1);
        look = Vector3Lerp(look, P(0, 1, 1.5f), .87f*f*f*(3-2*f));
    }
    if (fight) {
        float f = Clamp((17 - Vector2Distance(hull, lake[HYDRA])) / 10, 0, 1);
        look = Vector3Lerp(look, heightAt(lake[HYDRA], 2.25f), .76f * f * f * (3 - 2 * f));
    }
    Vector3 eye = Vector3Add(look, P(0, 28, 39.598f));
    Camera3D cam = {eye, look, P(0, 1, 0), 19.3f + .56f * sinf(PI * turbo / 12.f),
                    CAMERA_ORTHOGRAPHIC};
    if (mode == TITLE) {
        eye = localPt(-2.08f + .39f * sinf(t * .4f), 2.53f, -4.85f);
        cam = (Camera3D){eye, localPt(-.77f, 1.73f, 1.45f), P(0, 1, 0), 60, CAMERA_PERSPECTIVE};
    }
    Vector2 target = lake[HYDRA];
    if (!unlocked())
        for (int i = 1; i <= 4; i++)
            if (!(treasures & (1 << i)) &&
                Vector2Distance(hull, lake[i]) < Vector2Distance(hull, target))
                target = lake[i];
    if (powered() && !unlocked())
        target = post(beamEnd());
    if (mode == TITLE)
        target = V(-6, -13);
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(basin);
    float overlayDepth = 0;
    SetShaderValue(basin, overlayDepthLoc, &overlayDepth, SHADER_UNIFORM_FLOAT);
    Vector3 values[] = {eye, heightAt(target, harvest * 1.4f), localPt(0, .5f, 0),
                        P(source.x, source.y, pulse > 11 ? (36 - pulse) * range() / 25.f : 0)};
    for (int i = 0; i < 4; i++)
        SetShaderValue(basin, loc[i], &values[i], SHADER_UNIFORM_VEC3);
    SetShaderValue(basin, loc[4], &t, SHADER_UNIFORM_FLOAT);
    Vector3 palette[] = {P(.08f, .63f, 1), P(.01f, 1, .84f), P(.68f, .29f, 1), P(.16f, .91f, .52f),
                         P(1, .27f, .19f), P(.32f, .53f, 1), P(1, .56f, .14f), P(.79f, .09f, .43f)};
    Vector3 dye = P(0, 0, 0);
    float weight = 0;
    for (int i = 0; i < ROOMS; i++) {
        float d = Vector2DistanceSqr(hull, lake[i]);
        float w = 1.f / ((d + 19) * (d + 19));
        dye = Vector3Add(dye, Vector3Scale(palette[i], w));
        weight += w;
    }
    dye = Vector3Scale(dye, 1.f / weight);
    SetShaderValue(basin, loc[5], &dye, SHADER_UNIFORM_VEC3);
    Vector4 rays[4] = {0};
    if (mode != TITLE && powered() && Vector2Length(hull) < 24) {
        rays[0] = (Vector4){0,4,post(0).x,post(0).y};
        for (int i=0; i<3 && i<=beamEnd(); i++) {
            Vector2 q = post(i), b = rayTip(i);
            rays[i+1] = (Vector4){q.x,q.y,b.x,b.y};
        }
    }
    if (thread.planted) {
        rays[0] = (Vector4){thread.origin.x, thread.origin.y, hull.x, hull.y};
        rays[1] = (Vector4){0};
    }
    SetShaderValueV(basin,rayLoc,rays,SHADER_UNIFORM_VEC4,4);
    if (mode == TITLE) {
        titleCavern(t);
        gem(P(-6, 0, -12), P(-5.4f, 4, -12), .64f, SUN);
    } else {
        ridge(t);
        relicsOfTheFlood(t);
        sunkenCity(t);
        for (int r = 1; r <= 4; r++)
            if (Vector2Distance(hull, lake[r]) < 25)
                sealProps(r, t);
        gearFx(t);
        doors();
        starwell(t);
        for (int i = 1; i < HYDRA; i++)
            if (Vector2Distance(hull, lake[i]) < 24)
                relic(i, t);
        if (unlocked() && Vector2Distance(hull, lake[7]) < 21)
            hydra(t);
        prismLine(t);
        hunters(t);
        fx(t);
    }
    streets();
    DrawPlane(P(0, 0, 0), V(175, 175), Fade(BLUE, .08f));
    if (mode != TITLE)
        trails();
    // Keep the delver visible behind near cliffs and tall relics, retaining its own depth.
    if (mode != TITLE) {
        EndShaderMode();
        BeginShaderMode(basin);
        overlayDepth = 1;
        SetShaderValue(basin, overlayDepthLoc, &overlayDepth, SHADER_UNIFORM_FLOAT);
    }
    delver(t);
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (hideHud())
        return;
    if (grace > 60)
        DrawRectangle(0, 0, 800, 450, Fade(ROSE, .17f));
    pill(17, 14, 207, 74, Fade(INK, .85f));
    text(unlocked() ? "GATES OPEN" : powered() ? TextFormat("LIGHT   %d/3", beamEnd())
                                                : TextFormat("POWER   %d/2", harvest),
         118, 25, 19, unlocked() ? SEA : SUN);
    for (int i = 0; i < shield; i++)
        star(35 + i * 18, 67, 8, SEA);
    pill(592, 17, 192, 123, Fade(INK, .8f));
    for (int i = 0; i < CHANNELS; i++)
        line(chart(lake[routes[i][0]]), chart(lake[routes[i][1]]), 3,
             i >= 8 && !unlocked() ? ROSE : C(58788d));
    for (int i = 0; i < ROOMS; i++) {
        Vector2 at = chart(lake[i]);
        DrawCircleV(at, 8, i == HYDRA ? ROSE : C(286b88));
        if (i > 0 && i < 7 && !(treasures & (1 << i)))
            star(at.x, at.y, 6, i <= 4 ? SUN : SEA);
    }
    if (powered() && !unlocked())
        star(691, 98, 12+2*sinf(5*t), SUN);
    DrawCircleV(chart(hull), 4.6f, MILK);
    if (fight) {
        pill(275, 16, 250, 49, Fade(INK, .88f));
        text("VAULT HYDRA", 400, 23, 17, MILK);
        if (remaining)
            pill(285, 46, 230.f * remaining / ((int[]){6, 9, 12, 15}[difficulty]), 10, ROSE);
    } else {
        pill(280, 16, 240, 34, Fade(INK, .78f));
        text(names[room], 400, 24, 17, SEA);
    }
    if (message) {
        int y = fight ? 74 : 54;
        pill(252, y, 296, 31, Fade(INK, .77f));
        text(caption, 400, y + 8, 15, SUN);
    }
    if (!victory) {
        pill(237, 388, 326, 39, Fade(INK, .86f));
        if (inVault()) {
            float reach = Vector2Distance(thread.origin, hull);
            text(!thread.planted ? "R / F   PLANT A PRISM"
                 : reach > 11 ? "R / F   MOVE PRISM"
                 : thread.recharge ? "SHIELD ACTIVE"
                                   : "CROSS THE GOLD HEAD",
                 400, 398, 16, MILK);
            if (thread.planted) {
                pill(243, 423, 314 * reach / THREAD_LIMIT, 4, reach > 11 ? ROSE : SEA);
                if (thread.recharge)
                    pill(243, 389, 314 * (1 - (float)thread.recharge / REFRACT), 4, SUN);
            }
        } else
            text(hint(), 400, 398, 16, MILK);
        if (gateTime && room == 4)
            pill(243, 424, 314 * gateTime / 216.f, 4, ROSE);
    }
    pill(16, 315, 201, 38, Fade(INK, .85f));
    wcGlyph(WC_WEST, 39, 334, 23, "");
    text(armory[weapon], 129, 325, 16, weapon == SONAR ? SEA : weapon == HARPOON ? SUN : ROSE);
    if (charm) {
        pill(585, 341, 197, 36, Fade(INK, .85f));
        if (has(ECHO) && has(SHELL))
            wcGlyph(WC_NORTH, 607, 359, 23, "");
        text(armored() ? "SHELL RAM" : "ECHO WAVE", 696, 351, 16, armored() ? SUN : SEA);
    }
    pill(19, 94, 170, 23, Fade(INK, .77f));
    text(TextFormat("RANK %d", rank()), 62, 99, 13, MILK);
    pill(106, 101, 73, 8, C(465674));
    if (rankKills)
        pill(106, 101, 73 * Clamp(rankKills / 8.f, 0, 1), 8, SEA);
    for (int j = 0; j < 2; j++) {
        Vector2 c = V(54 + j * 66, 389);
        DrawCircleV(c, 27, INK);
        float q = j ? 1 - boostWait / 56.f : Clamp(1 - cooldown / (float)weaponDelay(), 0, 1);
        DrawRing(c, 21, 25, 0, 360 * q, 36, j ? ROSE : SEA);
        wcGlyph(j ? WC_EAST : WC_SOUTH, c.x, c.y, 26, "");
    }
    pill(633, 389, 150, 38, Fade(INK, .83f));
    text(TextFormat("%06d", score), 708, 399, 19, MILK);
}
