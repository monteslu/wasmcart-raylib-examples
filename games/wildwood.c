#define SHOWCASE 3
#define STYLE 2
#define NAME "WILDWOOD"
#define RULE "Rescue four friends and lift the curse on Alder."
#define TIP "Bark to open cages. Call a friend to fight beside you."
#define MOVE "Move"
#define PRIMARY "Leap"
#define SECONDARY "Bark"
#define PROMPT "Explore"
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})

static float bend(float z) { return sinf(z * .069f) * 2.4f + sinf(z * .041f) * 2.1f; }
static float rand01(unsigned key) {
    key ^= key >> 16;
    key *= 0x7feb352d;
    key ^= key >> 15;
    key *= 0x846ca68b;
    key ^= key >> 16;
    return (key >> 8) * (1.f / 16777216.f);
}
#include "wildwood/valley.h"

static bool posing;
static Vector2 pivot;
static float cs, sn;
static void orient(Vector2 p, float angle) {
    posing = true;
    pivot = p;
    cs = cosf(angle);
    sn = sinf(angle);
}
static Vector3 pose(Vector3 p) {
    if (!posing)
        return p;
    return P(pivot.x + p.x * cs - p.z * sn, p.y, pivot.y + p.x * sn + p.z * cs);
}
static void rod(Vector3 a, Vector3 b, float r, float r2, int sides, Color c) {
    DrawCylinderEx(pose(a), pose(b), r, r2, sides, c);
}
static void stone(Vector3 v, float radius, Color c) { DrawSphereEx(pose(v), radius, 4, 7, c); }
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
static void titleForest(float time, Camera3D cam) {
    const float s = 0;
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
    float vx = 0;
    Color fur = leader < 0 && invul && tick % 10 < 4 ? ROSE : Fade(C(e9d5ca), .63f);
    Color dark = C(3c2934);
    float leap = y > .08f ? .8f : sinf(t);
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
    for (int j = -1; j <= 1; j += 2) {
        stone(Vector3Add(head, P(j * .152f, .057f, -.286f)), .059f, dark);
        stone(Vector3Add(head, P(j * .158f, .079f, -.335f)), .016f, WHITE);
    }
    Vector3 muzzle = Vector3Add(head, P(0, -.085f, -.445f));
    rod(head, muzzle, .22f, .074f, 9, fur);
    stone(muzzle, .067f, dark);
    Vector3 scarf = P(head.x, head.y - .10f, head.z + .185f);
    if (leader < 0)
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
        if (leader < 0)
            rod(last, c, .075f, .063f, 4, k == 9 ? SUN : C(ff2738));
        last = c;
    }
}
// The last grove opens into a clearing watched by the two keepers.
static void keeper(float x, float z, int dir, float t) {
    Color gold = Fade(C(ffb647), .54f), silver = Fade(C(8ec6d6), .63f);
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
            stone(joint, .127f, silver);
            rod(hoof, Vector3Add(hoof, P(.09f * dir, .16f, .01f)), .124f, .092f, 7, INK);
        }
    stone(Vector3Lerp(hip, shoulders, .51f), .59f, silver);
    stone(Vector3Add(shoulders, P(.13f * dir, -.18f, 0)), .43f, silver);
    rod(hip, Vector3Add(hip, P(-dir * .61f, -.45f, .093f * sinf(t * 3))), .194f, .063f, 7, MILK);
    for (int i = 0; i < 7; i++) {
        float phase = 1.81f * i;
        stone(Vector3Add(hip, P(.13f + i * .11f * dir, .16f + .15f * sinf(phase), .48f)),
              .043f + .036f * rand01(i + 61), gold);
    }
    float bow = Clamp(arrival / 66.f, 0, 1);
    Vector3 head =
        P(x + dir * (.52f + bow * .65f), 3.16f + .095f * sinf(t * 1.68f) - bow * 1.15f, z + .16f);
    rod(shoulders, head, .46f, .22f, 9, silver);
    for (int i = 0; i < 6; i++) {
        Vector3 mane = Vector3Lerp(head, shoulders, .21f + i * .11f);
        rod(mane, Vector3Add(mane, P(-dir * (.41f + i * .033f), -.21f, .06f * sinf(t * 3 + i))),
            .18f, .035f, 6, C(646c92));
    }
    stone(Vector3Add(head, P(dir * .41f, -.18f, .47f)), .138f, INK);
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
        keeper(j * 3.9f, -2.82f, -j, t);
    if (saved < 4 || binding)
        return;
    for (int i = 0; i < 114; i++) {
        float a = rand01(i + 147) * PI, r = 4.16f + rand01(i * 41) * 1.26f;
        stone(P(r * cosf(a), r * sinf(a) + .34f * sinf(i + t * 2), -2 + rand01(i * 117) * 2),
              .027f + .079f * rand01(i), Fade(i % 3 ? SUN : MILK, .54f));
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

static Vector3 xyz(Vector2 p, float h) { return P(p.x, h, p.y); }
static void undergrowth(Camera3D cam, float t) {
    // Distant ridges wrap around the camera as the player orbits.
    Vector3 away = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    Vector3 center = Vector3Add(cam.position, Vector3Scale(away, 140));
    Vector3 wing = Vector3Scale(Vector3Normalize(Vector3CrossProduct(away, cam.up)), 170);
    Vector3 up = Vector3Scale(Vector3Normalize(Vector3CrossProduct(wing, away)), 98);
    Vector3 a = Vector3Subtract(center, wing), b = Vector3Add(center, wing);
    Color sky = {0, 0, 0, 1};
    DrawTriangle3D(Vector3Subtract(a, up), Vector3Subtract(b, up), Vector3Add(b, up), sky);
    DrawTriangle3D(Vector3Subtract(a, up), Vector3Add(b, up), Vector3Add(a, up), sky);
    DrawPlane(P(0, -.021f, 0), V(240, 240), (Color){0, 0, 0, 51});
    Color trunks = Fade(C(78524c), .90f);
    Vector2 forward = V(sinf(orbit), -cosf(orbit));
    Vector2 eye = V(cam.position.x, cam.position.z);
    for (int i = 0; i < treeCount; i++) {
        Tree tr = trees[i];
        Vector2 rel = Vector2Subtract(tr.p, eye);
        float d = Vector2Length(rel), depth = Vector2DotProduct(rel, forward);
        float lateral = fabsf(rel.x * forward.y - rel.y * forward.x);
        if (depth < -1 || d > 61 || lateral > 1.36f * depth + 6)
            continue;
        if (depth < 8 && lateral < 1.8f)
            continue;
        if (depth < 4 && lateral < 4.6f)
            continue;
        unsigned k = tr.key;
        float h = 7.35f + 4 * rand01(k + 3), r = tr.radius;
        Vector3 base = xyz(tr.p, -.55f),
                top = Vector3Add(base, P(2 * rand01(k + 201) - 1, h, .83f));
        Color leaf = tr.p.x > 0   ? ColorLerp(C(e35617), C(fed946), rand01(k + 9))
                     : tr.p.y < 0 ? ColorLerp(C(ea6289), C(ffe2c6), rand01(k + 14))
                                  : ColorLerp(C(12705e), C(a5bf21), rand01(k + 11));
        rod(base, top, r, r * .39f, 8, trunks);
        for (int b = 0; b < (d < 32 ? 4 : 2); b++) {
            float phi = 2.4f * b + k;
            Vector3 end = Vector3Add(
                top, P(cosf(phi) * 2.34f, -1.3f + rand01(k + 79 * b) * 2.7f, sinf(phi) * 2.9f));
            if (end.x < -6 && end.x > -20 && end.z < -4 && end.z > -32)
                end.x += end.x > -13 ? 3.6f : -3.6f;
            rod(Vector3Lerp(base, top, .58f), end, r * .42f, .13f, 6, trunks);
            float crown = 1.73f + rand01(k + 17 * b) * 1.46f;
            tuft(end, crown, leaf, k + b * 711, d < 28 ? 23 : 5);
            if (d < 30)
                for (int leaflet = 0; leaflet < 6; leaflet++) {
                    int id = k + b * 97 + leaflet * 31;
                    float a = leaflet * 2.4f + phi;
                    Vector3 tip = Vector3Add(end, Vector3Scale(
                        P(.7f * cosf(a), rand01(id) * 1.21f - .51f, .7f * sinf(a)), crown));
                    stone(tip, crown * (.23f + .36f * rand01(id + 11)),
                          Fade(ColorLerp(leaf, C(fff08a), .28f*rand01(id + 71)), .77f));
                }
        }
        if (d > 30)
            continue;
        for (int b = 0; b < 4; b++) {
            float phi = k + b * 1.58f;
            Vector3 end = Vector3Add(base, P(cosf(phi) * r * 2.22f, .39f, sinf(phi) * r * 3));
            rod(Vector3Lerp(base, top, .23f), end, r * .54f, .12f, 6, trunks);
            tuft(end, .57f + rand01(k + b * 91) * .92f,
                 ColorLerp(C(185747), C(b1bf22), rand01(k + b * 72)), k + b * 31, d < 15 ? 18 : 6);
        }
    }
    for (int x = (int)den.x - 20; x < den.x + 21; x += 1)
        for (int z = (int)den.y - 20; z < den.y + 21; z += 1) {
            unsigned k = (x + 91) * 3731 + (z + 91) * 23;
            if (rand01(k) < .57f)
                continue;
            Vector2 v = V(x + rand01(k + 3), z + rand01(k + 41));
            if (Vector2DotProduct(Vector2Subtract(v, eye), forward) < 1)
                continue;
            float h = .13f + .51f * rand01(k + 44);
            if (lane(v) < 2 || fabsf(fabsf(v.x) - fabsf(v.y)) < 2)
                h *= .31f;
            float dx = (fabsf(v.x) - 18) * .92f, dz = (fabsf(v.y) - 18) * 1.22f;
            if (v.x * v.y < 0 && dx * dx + dz * dz < 81)
                continue;
            int blades = 2 + (int)(5 * rand01(k + 82));
            Color grass = ColorLerp(C(358758), C(bdc535), rand01(k + 35));
            for (int j = 0; j < blades; j++) {
                unsigned seed = k * 57 + j * 7;
                float a = rand01(seed + 1) * 2 * PI;
                float r = .03f + h * rand01(seed + 2) * .67f;
                float width = .02f + h * .14f * rand01(seed + 3);
                float reach = h * (.36f + .78f * rand01(seed + 4));
                Vector3 b = xyz(v, 0);
                b.x += r * .36f * cosf(a);
                b.z += r * .36f * sinf(a);
                Vector3 side = P(width * cosf(a + .82f), 0, width * sinf(a + .82f));
                Vector3 tip = P(r * cosf(a) + .04f * sinf(t * 2 + v.x), reach, r * sinf(a));
                DrawTriangle3D(Vector3Subtract(b, side), Vector3Add(b, side), Vector3Add(b, tip),
                               wind(grass));
            }
            if (h > .29f && rand01(k + 85) > .53f)
                stone(xyz(v, h), .086f, wind(k % 2 ? MILK : C(ff8082)));
        }
    for (int i = 0; i < 146; i++) {
        float x = 32 * rand01(i * 301), z = 32 * rand01(i * 79 + 72);
        x -= 32 * floorf((x - den.x + 16) / 32);
        z -= 32 * floorf((z - den.y + 16) / 32);
        float y = fmodf(t * .56f + 6 * rand01(i + 81), 6);
        Vector3 mote = P(x + .53f * sinf(t + i), y, z);
        float fade = Clamp((Vector3Distance(mote, cam.position) - 1.2f) * .6f, 0, 1);
        if (fade > 0)
            stone(mote, fade * (.017f + .037f * rand01(i + 53)),
                  Fade(i % 3 ? SUN : MILK, .54f));
    }
}
static void moonGate(Vector2 p, float t) {
    Color wood = Fade(C(a12d26), .9f);
    float x = p.x, z = p.y;
    for (int j = -1; j <= 1; j += 2) {
        float a = x + j * 4.3f;
        rod(P(a, 0, z), P(a, 5.64f, z), .33f, .24f, 8, wood);
        rod(P(a, 0, z), P(a, 1, z), .46f, .36f, 7, C(383249));
        rod(P(x, 5.28f, z), P(x + 5.48f * j, 5.87f, z), .32f, .21f, 7, C(302643));
    }
    rod(P(x - 4.8f, 4.48f, z), P(x + 4.8f, 4.48f, z), .19f, .19f, 7, wood);
    for (int j = -3; j <= 3; j++) {
        float y = 3.89f + .19f * cosf(t + j);
        rod(P(x + j, 4.49f, z), P(x + j, y, z), .026f, .026f, 4, SUN);
        stone(P(x + j, y, z), .23f, Fade(j % 2 ? SUN : ROSE, .54f));
    }
}
static void friendShape(int id, Vector2 p, float t) {
    float run = freed[id] ? Clamp(Vector2Length(speed) * 6, 0, 1) : 0;
    float hop = cast && spell == id ? .64f * sinf(cast * PI / 28) : 0;
    if (id == leader)
        hop = height;
    float gait = clockRun + 1.37f * id;
    float y = (float[]){.33f, .31f, 1.09f, .56f}[id] + hop + .035f * sinf(t * 4 + id);
    y += id == 2 ? .126f * sinf(t * 6) : run * (id == 0 ? .21f : .08f) * fabsf(sinf(gait));
    Color coat = (Color[]){C(ffebc5), C(817884), C(b75d31), C(d7824f)}[id];
    Color dark = (Color[]){C(ab654d), C(28213b), C(572944), C(7c4133)}[id];
    orient(p, freed[id] ? heading + Clamp(arrival / 44.f, 0, 1) * PI : PI);
    Vector3 head = P(0, y + (id == 3 ? .53f : .35f), id == 2 ? -.09f : -.35f);
    Vector3 rump = P(0, y, id == 3 ? .31f : .17f);
    if (id == leader) {
        Vector3 neck = Vector3Add(head, P(0, -.21f, .07f));
        Color silk = invul && tick % 10 < 4 ? MILK : C(ff2738);
        rod(neck, Vector3Add(neck, P(0, .143f, 0)), .32f, .305f, 12, silk);
        Vector3 last = neck;
        for (int j = 1; j <= 14; j++) {
            float u = j / 14.f;
            Vector3 tail = Vector3Add(neck, P(.48f * sinf(4 * u - t * 6) * u,
                u * (.32f + .15f * cosf(t * 9 - u * 7)), 1.52f * u));
            rod(last, tail, .082f, .078f, 5, j == 12 ? SUN : silk);
            last = tail;
        }
    }
    stone(rump, id == 1 ? .36f : .31f, coat);
    rod(rump, P(0, y + .09f, -.24f), .296f, .27f, 9, coat);
    rod(P(0, y, -.24f), head, .232f, .146f, 8, coat);
    stone(head, id == 2 ? .39f : .314f, coat);
    bool glide = id == 2 && gliding;
    float flap = glide ? .14f : 1;
    bool charging = id == 3 && leader == 3 && !height && Vector2LengthSqr(speed) > .27f * .27f;
    if (charging || glide) {
        // Wind spills off Wisp's primaries. Fern throws a narrow wake of embers.
        for (int side = -1; side <= 1; side += 2) {
            float span = glide ? .92f : .32f;
            Vector3 edge = P(span * side, y + (glide ? .21f : -.23f), .17f);
            for (int j = 1; j <= 13; j++) {
                float u = j / 13.f;
                Vector3 next = P(side * (span + .28f * u), edge.y + .047f * sinf(t * 16 - u * 7),
                                 .17f + u * (glide ? 2.1f : 1.53f));
                rod(edge, next, .026f * (1.1f - u), .026f * (1 - u), 4,
                    Fade(glide ? SEA : SUN, .54f));
                edge = next;
            }
        }
    }
    for (int j = -1; j <= 1; j += 2) {
        if (id == 2) {
            Vector3 elbow = P(j * .54f, y + .27f + .26f * flap * sinf(11 * t), .08f);
            rod(head, elbow, .239f, .152f, 8, coat);
            for (int f = 0; f < 4; f++)
                rod(elbow,
                    P(j * (.95f - .061f * f), y + .21f + .53f * flap * sinf(11 * t - .6f),
                      .03f + f * .129f),
                    .123f, .023f, 6, f % 2 ? dark : coat);
            stone(Vector3Add(head, P(.166f * j, .06f, -.267f)), .184f, MILK);
            rod(head, Vector3Add(head, P(j * .32f, .449f, .041f)), .17f, .005f, 6, dark);
            stone(Vector3Add(head, P(.151f * j, .054f, -.43f)), .087f, INK);
            stone(Vector3Add(head, P(.157f * j, .08f, -.51f)), .032f, MILK);
            continue;
        }
        Vector3 ear = Vector3Add(head, P(.14f * j, .14f, 0));
        Vector3 tip = Vector3Add(head, P((id == 3 ? .59f : .31f) * j,
                                         id == 0 ? .83f + .092f * cosf(t * 5 + j) : .384f,
                                         .061f + run * .12f));
        rod(ear, tip, .142f, .035f, 7, id == 1 ? dark : coat);
        rod(Vector3Add(ear, P(0, .035f, -.094f)), Vector3Add(tip, P(0, -.054f, -.04f)), .081f,
            .021f, 6, id == 0 ? C(ec9485) : dark);
        if (id == 3) {
            rod(head, Vector3Add(head, P(.264f * j, .71f, 0)), .077f, .015f, 5, SUN);
            rod(Vector3Add(head, P(.15f * j, .36f, 0)), Vector3Add(head, P(.41f * j, .54f, 0)),
                .046f, .009f, 6, SUN);
            for (int f = 0; f < 4; f++)
                stone(P(.257f * j, y + .143f + .044f * sinf(f * 4), .24f - .139f * f), .044f, MILK);
        }
        if (id == 1) {
            rod(Vector3Add(head, P(.13f * j, .235f, -.12f)),
                Vector3Add(head, P(.165f * j, -.071f, -.319f)), .109f, .064f, 7, dark);
            rod(Vector3Add(head, P(.055f * j, .22f, .09f)), Vector3Add(head, P(0, -.087f, -.33f)),
                .115f, .069f, 7, MILK);
        }
        for (int k = -1; k <= 1; k += 2) {
            float stride = run * sinf(gait) * .183f * k * (id == 0 ? 1 : j);
            Vector3 leg = P(.157f * j, y, .23f * k);
            Vector3 foot = P(.173f * j, .061f + hop + fmaxf(0, stride) * .67f, .23f * k + stride);
            rod(leg, foot, id == 3 ? .084f : .13f, id == 3 ? .046f : .071f, 6, coat);
            stone(foot, .079f, id == 0 ? MILK : dark);
        }
        Vector3 eye = Vector3Add(head, P(.19f * j, .037f, -.242f));
        stone(eye, .066f, INK);
        stone(Vector3Add(eye, P(.019f * j, .026f, -.049f)), .024f, MILK);
    }
    if (id == 2)
        rod(head, Vector3Add(head, P(0, -.127f, -.512f)), .115f, .021f, 6, SUN);
    else {
        stone(Vector3Add(head, P(0, -.091f, -.25f)), .144f, MILK);
        stone(Vector3Add(head, P(0, -.066f, -.383f)), .069f, id == 0 ? C(dc7661) : INK);
    }
    stone(Vector3Add(rump, P(0, .098f, .259f)), .126f, MILK);
    posing = false;
    if (freed[id])
        return;
    for (int j = 0; j < 12; j++) {
        float a = j * PI / 6;
        Vector3 b = P(p.x + 1.36f * cosf(a), 0, p.y + 1.36f * sinf(a));
        Vector3 tip =
            P(p.x + 1.17f * cosf(a + .42f), 1.42f + rand01(j) * .66f, p.y + 1.17f * sinf(a + .42f));
        rod(b, tip, .14f, .039f, 6, C(7f1f4c));
        rod(Vector3Lerp(b, tip, .57f), Vector3Add(tip, P(.22f, .18f, .24f)), .086f, 0, 6, ROSE);
    }
    for (int i = 0; i < price; i++)
        stone(P(p.x + .41f * (i - .5f * (price - 1)), 2.8f + .11f * cosf(t * 3 + i), p.y), .147f,
              Fade(i < buds ? SUN : ROSE, .54f));
}
static void wolfShape(Thorn w, float t, bool caster) {
    float angle = atan2f(w.direction.x, -w.direction.y);
    orient(w.p, angle);
    Color coat = w.hit ? ROSE : caster ? C(55449c) : C(40263e);
    float y = .63f + .05f * sinf(8 * t);
    Vector3 head = P(0, y + .36f, -.67f);
    rod(P(0, y, .51f), head, .42f, .34f, 9, coat);
    stone(head, .4f, coat);
    rod(head, P(0, y + .24f, -1.22f), .26f, .136f, 8, coat);
    for (int j = -1; j <= 1; j += 2) {
        rod(head, P(.34f * j, y + .97f, -.53f), .19f, .016f, 6, coat);
        stone(P(.19f * j, y + .42f, -1.01f), .083f, Fade(w.windup ? SUN : ROSE, .54f));
        for (int k = -1; k <= 1; k += 2)
            rod(P(j * .19f, y, .41f * k), P(j * .26f, .09f, .41f * k + .23f * sinf(t * 9) * j * k),
                .17f, .081f, 6, coat);
    }
    for (int i = 0; i < 6; i++)
        rod(P(0, y + .11f, .56f - i * .16f), P(0, y + .68f + .13f * i, .88f - i * .16f), .14f, .01f,
            5, ROSE);
    if (caster) {
        stone(Vector3Add(head, P(0, .42f, 0)), .19f, Fade(w.windup > 91 ? MILK : ROSE, .54f));
        if (w.windup > 91)
            rod(P(0, .15f, -.75f), P(0, .15f, -13), .067f, .021f, 6, Fade(ROSE, .54f));
    } else if (w.windup > 22)
        rod(P(0, .09f, -.85f), P(0, .09f, -5.9f), .084f, .039f, 5, Fade(ROSE, .54f));
    posing = false;
}
#include "wildwood/elder.h"
#include "wildwood/roost.h"
static Vector2 mapPoint(Vector2 p) {
    return Vector2Add(V(711, 87), Vector2Scale(Vector2Rotate(p, -orbit), 1.41f));
}
static void render(void) {
    static Shader grove;
    static int partyLoc, eyeLoc, foxLoc, timeLoc, waveLoc, seasonLoc;
    if (!grove.id) {
        grove = LoadShader("grove.vs", "grove.fs");
        partyLoc = GetShaderLocation(grove, "allies");
        eyeLoc = GetShaderLocation(grove, "eye");
        foxLoc = GetShaderLocation(grove, "pup");
        timeLoc = GetShaderLocation(grove, "t");
        waveLoc = GetShaderLocation(grove, "bark");
        seasonLoc = GetShaderLocation(grove, "season");
    }
    float t = mode == TITLE ? GetTime() : tick / 60.f;
    float reunion = Clamp(arrival / 78.f, 0, 1);
    float duel = battle && binding ? Clamp((18 - Vector2Distance(den, alder)) / 9.f, 0, 1) : 0;
    Vector2 back = Vector2Rotate(V(0, 6.41f + .21f * perchView + reunion * 1.41f + duel * 3), orbit);
    Vector3 view = P(den.x + back.x, 4.26f + .41f * height, den.y + back.y);
    view.y += reunion * 1.26f + duel * 3;
    view.y += perchView * .76f;
    Camera3D cam = {view, P(den.x - .29f * back.x, .77f + .34f * height + .65f * perchView, den.y - .29f * back.y),
                    P(0, 1, 0), 61, CAMERA_PERSPECTIVE};
    Vector3 pup = xyz(den, height);
    if (mode == TITLE) {
        view = P(-2.12f + .16f * sinf(t * .5f), 1.42f, 2.85f);
        cam.position = view;
        cam.target = P(-.11f, 1.22f, -3.5f);
        pup = P(0, 0, 0);
    }
    float season = mode == TITLE ? -1.f : saved;
    DrawRectangleGradientV(0, 0, 800, 450, saved >= 3 ? C(55377d) : C(ffefb4),
                           saved >= 3 ? C(ff9079) : C(63c4c4));
    if (saved >= 3)
        DrawCircle(549, 49, 32, MILK);
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(grove);
    SetShaderValue(grove, eyeLoc, &view, SHADER_UNIFORM_VEC3);
    SetShaderValue(grove, foxLoc, &pup, SHADER_UNIFORM_VEC3);
    SetShaderValue(grove, timeLoc, &t, SHADER_UNIFORM_FLOAT);
    SetShaderValue(grove, seasonLoc, &season, SHADER_UNIFORM_FLOAT);
    Vector3 bark = P(origin.x, wave ? .08f + (25 - wave) * barkRadius() / 25.f : 0, origin.y);
    SetShaderValue(grove, waveLoc, &bark, SHADER_UNIFORM_VEC3);
    Vector2 partyPosition[4];
    for (int i = 0; i < 4; i++) {
        Vector2 v = freed[i] ? packTrail[i] : rescue[i];
        if (freed[i]) {
            float offset = (i % 2 ? 1 : -1) * (.51f + .17f * i);
            v.x += offset * cosf(heading);
            v.y += offset * sinf(heading);
            v = Vector2Lerp(v, V((i < 2 ? -1 : 1) * (i % 2 ? 2.33f : 1.24f), .93f + .63f * (i % 2)),
                            reunion);
        }
        if (leader != i && freed[i] && cast && spell == i && (i == 1 || i == 3))
            v = Vector2Lerp(v, den, sinf(cast * PI / 28));
        partyPosition[i] = v;
    }
    SetShaderValueV(grove, partyLoc, partyPosition, SHADER_UNIFORM_VEC2, 4);
    if (mode == TITLE) {
        titleForest(t, cam);
        portrait(t);
    } else {
        undergrowth(cam, t);
        highTrail(t, cam);
        moonGate(V(0, -16), t);
        moonGate(V(34, 17), t + 2);
        home(t);
        elder(t);
        giftEffects(t);
        for (int i = 0; i < 4; i++) {
            Vector2 v = leader == i ? den : partyPosition[i];
            if (!caught[i]) {
                float h = 2.51f + .26f * sinf(t * 2.7f + i);
                Vector3 center = xyz(wisps[i], h);
                stone(center, .155f, Fade(MILK, .54f));
                for (int j = -1; j <= 1; j += 2)
                    for (int k = -1; k <= 1; k += 2) {
                        Vector3 wing = Vector3Add(
                            center, P(j * (.34f + .23f * sinf(t * 13 + i)), .27f * k, .09f));
                        rod(center, wing, .095f, .21f, 6, Fade(k == 1 ? SEA : C(42a6ff), .54f));
                    }
                for (int j = 0; j < 11; j++) {
                    float a = j * 2.4f + t * 3;
                    stone(Vector3Add(center, P(.59f * cosf(a), -j * .2f, .59f * sinf(a))), .043f,
                          Fade(SEA, .54f));
                }
            }
            if (leader < 0 && freed[i] && captain >= 0 && order[captain] == i && !arrival) {
                stone(xyz(v, 1.84f + (i == 2 ? .78f : 0) + .17f * sinf(t * 4)), .107f,
                      Fade(SUN, .54f));
            }
            if (Vector2Distance(v, den) < 39)
                friendShape(i, v, t);
        }
        for (int i = 0; i < PACK; i++)
            if (wolves[i].hp && Vector2Distance(wolves[i].p, den) < 32)
                wolfShape(wolves[i], t, i % 3 == 2);
        for (int i = 0; i < FLOWERS; i++) {
            Vector2 p = flowers[i];
            if (picked[i] || Vector2Distance(p, den) > 38)
                continue;
            float y = 1 + .17f * sinf(t * 3 + i);
            for (int j = 0; j < 7; j++) {
                float a = t + j * 2 * PI / 7;
                rod(xyz(p, y), P(p.x + .51f * cosf(a), y + .51f * sinf(a), p.y), .132f, 0, 5,
                    Fade(SUN, .54f));
            }
            stone(xyz(p, y), .21f, Fade(MILK, .54f));
        }
        if (petals || healing || arrival) {
            int count = arrival ? 131 : petals ? 46 : 17;
            for (int i = 0; i < count; i++) {
                float q = arrival  ? fmodf(t * .61f + rand01(i + 117), 1)
                          : petals ? 1 - petals / 38.f
                                   : 1 - healing / 42.f;
                float a = i * 2.39996f + q * 2;
                float r = arrival  ? 1.6f + 3.1f * q
                          : petals ? (.49f + 2.55f * q)
                                   : (.44f + .91f * q);
                float h = arrival ? 4.6f * q : 4 * q * (1 - q) * (.7f + 2.26f * rand01(i + 97));
                Vector3 point = Vector3Add(xyz(petals ? shatter : den, h + .14f),
                                           P(cosf(a) * r, 0, sinf(a) * r));
                float w = (.15f + .07f * rand01(i + 337)) * (1 - q);
                rod(point, Vector3Add(point, P(w, .8f * w * sinf(a + t * 2), .31f * w)), .47f * w,
                    0, 4,
                    Fade(i % 3    ? SUN
                         : petals ? ROSE
                                  : SEA,
                         .54f));
            }
        }
        orient(leader < 0 ? den : partyPosition[leader], heading);
        fox(0, leader < 0 ? height : 0, 0, clockRun);
        posing = false;
        if (wave) {
            for (int j = 0; j < 48; j++) {
                float a = j * PI / 24, b = (j + 1) * PI / 24;
                rod(P(origin.x + bark.y * cosf(a), .22f, origin.y + bark.y * sinf(a)),
                    P(origin.x + bark.y * cosf(b), .22f, origin.y + bark.y * sinf(b)), .049f, .049f,
                    5, Fade(SEA, .54f));
            }
        }
    }
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (hideHud())
        return;
    giftsHUD();
    pill(17, 16, 234, 44, Fade(INK, .87f));
    text(TextFormat("FRIENDS  %d/4", saved), 127, 27, 20, MILK);
    DrawRing(V(223, 38), 9, 14, 0, 360 * (1 - echo / 51.f), 33, SEA);
    for (int i = 0; i < hp; i++)
        star(31 + 22 * i, 75, 9, ROSE);
    pill(17, 386, 166, 40, Fade(INK, .82f));
    text(TextFormat("BUDS  %02d/%d", buds, price), 101, 398, 17, SUN);
    DrawCircleV(V(711, 87), 76, Fade(INK, .8f));
    for (int i = 0; i < 4; i++) {
        Vector2 p = mapPoint(rescue[i]);
        line(p, mapPoint(shrine), 1.3f, C(625877));
        line(p, mapPoint(rescue[(i + 1) % 4]), 1.3f, C(625877));
    }
    for (int i = 0; i < FLOWERS; i++)
        if (!picked[i])
            DrawCircleV(mapPoint(flowers[i]), 1.86f, SUN);
    for (int i = 0; i < PACK; i++)
        if (wolves[i].hp)
            DrawCircleV(mapPoint(wolves[i].p), 3, ROSE);
    for (int i = 0; i < 4; i++) {
        if (!freed[i])
            DrawCircleV(mapPoint(rescue[i]), 6, SEA);
        if (!caught[i])
            DrawCircleV(mapPoint(wisps[i]), 3, C(6aafff));
        if (!caught[i] && Vector2Distance(wisps[i], den) < 4.3f && !height) {
            pill(297, 341, 206, 31, Fade(INK, .85f));
            wcHint(330, 357, 23, WC_SOUTH, "", "Leap for wisp");
        }
    }
    if (highest < ROOST) {
        Vector2 target = canopy[nextPerch].p;
        star(mapPoint(target).x, mapPoint(target).y, 6, C(ff833a));
        if (Vector2Distance(den, target) < 8 && !battle) {
            pill(279, 17, 242, 37, Fade(INK, .85f));
            text(!freed[0] ? "PIP CAN CLIMB HERE" : leader != 0 ? "LET PIP LEAD"
                 : TextFormat("DOUBLE JUMP   %d/4", nextPerch + 1), 400, 28, 15, SUN);
        }
    }
    if (feather) {
        pill(17, 92, 156, 31, Fade(INK, .86f));
        text("SECOND LIFE", 95, 100, 14, SUN);
    }
    star(711, 87, 9, saved == 4 ? SUN : MILK);
    DrawCircleV(mapPoint(den), 4.86f, WHITE);
    if (notice || saved == 4) {
        pill(223, 385, 354, 39, Fade(INK, .85f));
        text(notice    ? toast
             : binding ? battle ? "BREAK THE BINDING" : "FIND ALDER AT THE STAR"
                       : "RETURN TO THE KEEPERS",
             400, 396, 16, SUN);
    } else
        for (int i = 0; i < 4; i++)
            if (!freed[i] && Vector2Distance(den, rescue[i]) < 5) {
                pill(267, 385, 266, 38, Fade(INK, .84f));
                wcHint(287, 404, 25, WC_EAST, "", buds >= price ? "Break thorns" : "Need sunbuds");
            }
    pill(641, 388, 139, 39, Fade(INK, .86f));
    text(TextFormat("%06d", score), 711, 398, 18, MILK);
}
