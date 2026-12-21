#pragma once
// Votive instruments built by the flooded city. Lights and changing shapes
// both indicate whether the switch has been turned.
static void hoop(Vector3 center, float r, float lean, float width, Color c) {
    Vector3 last = Vector3Add(center, P(r * cosf(lean), 0, r * sinf(lean)));
    for (int i = 1; i <= 22; i++) {
        float a = i * PI / 11;
        Vector3 v =
            Vector3Add(center, P(r * cosf(a) * cosf(lean), r * sinf(a), r * cosf(a) * sinf(lean)));
        link3(last, v, width, width, c);
        last = v;
    }
}
static void lockBell(Vector2 p, float t) {
    Color gold = C(d08b4c), frame = Fade(C(283052), .46f);
    for (int j = -1; j <= 1; j += 2) {
        Vector3 base = P(p.x + j * 1.53f, 0, p.y);
        column(base, Vector3Add(base, P(0, 3.95f, 0)), .258f, .184f, 7, frame);
        link3(Vector3Add(base, P(0, 3.86f, 0)), heightAt(p, 4.39f), .24f, .19f, gold);
    }
    float swing = sinf(t * 1.95f) * (unsealed(1) ? .39f : .11f);
    Vector3 bell = Vector3Add(heightAt(p, 1.55f), P(swing, 0, 0));
    link3(heightAt(p, 4.36f), bell, .099f, .115f, gold);
    column(bell, heightAt(p, 3.23f), 1.04f, .48f, 11, has(ECHO) ? SEA : C(35647d));
    link3(bell, Vector3Add(bell, P(0, .136f, 0)), 1.18f, 1.18f, gold);
    ball(Vector3Add(bell, P(.12f, -.29f, .13f)), .31f, SUN);
    if (has(ECHO) && !unsealed(1)) {
        for (int i = 0; i < 9; i++) {
            float a = i * 2.4f + t * 1.93f;
            ball(Vector3Add(bell, P(1.46f * cosf(a), .62f * cosf(2 * a), 1.46f * sinf(a))), .071f,
                 MILK);
        }
    }
}
static void sealProps(int r, float t) {
    if (r == 1) {
        lockBell(keySpot(r, 0), t);
        return;
    }
    if (r == 2) {
        Vector2 p = keySpot(2, 0);
        float h = unsealed(2) ? .29f : 1.58f;
        Vector3 center = heightAt(p, h);
        Color hue = has(SHELL) ? SUN : C(854892);
        hoop(center, 1.47f, -.44f, .18f, hue);
        if (!unsealed(2)) {
            for (int j = 0; j < 6; j++) {
                float a = t * .76f + j * PI / 3;
                link3(center,
                      Vector3Add(center, P(1.28f * cosf(a), 1.28f * sinf(a), -.58f * cosf(a))),
                      .13f, .071f, hue);
            }
            ball(center, .36f, ROSE);
        }
        return;
    }
    if (r == 3) {
        for (int j = 0; j < 3; j++) {
            Vector2 p = keySpot(3, j);
            bool lit = j <= flower;
            Color c = flower > j ? SEA : lit ? SUN : C(be63ba);
            Vector3 a = heightAt(p, .16f);
            column(heightAt(p, -.12f), a, 1.15f, 1.32f, 10, C(228b7f));
            for (int k = 0; k < 9; k++) {
                float angle = k * 2.4f + j;
                Vector3 b = Vector3Add(
                    a, P(.89f * cosf(angle), flower > j ? .27f : .71f, .89f * sinf(angle)));
                link3(a, b, .36f, .061f, c);
            }
            for (int k = 0; k <= j; k++) {
                Vector3 mark =
                    Vector3Add(a, P((k - j * .5f) * .67f, 1.46f + .18f * sinf(t * 3 + j), 0));
                for (int dir = -1; dir <= 1; dir += 2)
                    link3(mark, Vector3Add(mark, P(0, dir * .51f, 0)), .31f, 0, c);
            }
            if (flower == j)
                for (int k = 0; k < 16; k++) {
                    float a = t * 2 + k * 2.4f;
                    ball(P(p.x + 1.48f * cosf(a), .48f + .26f * sinf(t + k), p.y + 1.48f * sinf(a)),
                         .089f, MILK);
                }
        }
        return;
    }
    for (int j = 0; j < 2; j++) {
        Vector2 p = keySpot(4, j);
        Color c = (gateMask & (1 << j)) ? SEA : C(ff5829);
        Vector3 hub = heightAt(p, 1.37f);
        hoop(hub, 1.46f, 1.04f, .21f, C(533146));
        hoop(hub, 1.31f, 1.04f, .11f, c);
        for (int i = 0; i < 21; i++) {
            float a = i * 2.4f + t * (j ? 1 : -1);
            Vector3 flare = Vector3Add(hub, P(.76f * cosf(a), 1.57f * sinf(a), 1.36f * cosf(a)));
            float size = .17f + .23f * sinf(t * 5 + i);
            link3(flare, Vector3Add(flare, P(.13f, .28f + size, .07f)), .14f, 0, c);
        }
    }
}
// Wreck of a royal ferry, the broken lock wheel and a collapsed gallery.
static void sunkenCity(float t) {
    if (Vector2Distance(hull, lake[0]) < 23) {
        Vector3 stern = P(-5, .16f, -5.2f), bow = P(2, 1.34f, -8);
        Color plank = C(93502e);
        for (int i = -1; i <= 1; i += 2) {
            Vector3 start = Vector3Add(stern, P(.47f * i, 0, 1.19f * i));
            link3(start, bow, .47f, .17f, plank);
            link3(Vector3Add(start, P(0, .44f, 0)), Vector3Add(bow, P(0, .28f, 0)), .09f, .06f,
                  SUN);
            for (int j = 0; j < 5; j++) {
                Vector3 rail = Vector3Lerp(start, bow, j * .19f);
                link3(rail, Vector3Add(rail, P(0, .53f, 0)), .076f, .066f, plank);
            }
        }
        Vector3 mast = P(-3, 5.11f, -6);
        link3(P(-1, .16f, -6), mast, .19f, .087f, plank);
        link3(stern, mast, .035f, .035f, MILK);
        for (int i = 0; i < 6; i++) {
            float f = i / 6.f;
            Vector3 foot = P(-2 + f * 2.31f, 1.57f, -5.7f + .49f * sinf(f * PI + t * .33f));
            Color c = i == 2 || i == 3 ? ROSE : C(ffda93);
            DrawTriangle3D(mast, foot, Vector3Add(foot, P(.46f, 0, 0)), c);
            DrawTriangle3D(mast, Vector3Add(foot, P(.46f, 0, 0)), foot, c);
        }
    }
    if (Vector2Distance(hull, lake[4]) < 23) {
        Vector3 axis = P(20, 3.68f, 7);
        hoop(axis, 3.43f, .05f, .19f, C(a05134));
        hoop(axis, 2.96f, .05f, .078f, C(ff652d));
        ball(axis, .74f, C(b87642));
        for (int i = 0; i < 11; i++) {
            float a = i * 2 * PI / 11 + t * (unsealed(4) ? .79f : .19f);
            Vector3 spoke = Vector3Add(axis, P(3.38f * cosf(a), 3.38f * sinf(a), 0));
            link3(axis, spoke, .086f, .13f, C(9c492e));
            link3(spoke, Vector3Add(spoke, P(0, 0, .79f)), .235f, .22f, SUN);
        }
    }
    if (Vector2Distance(hull, lake[2]) < 25) {
        for (int j = -1; j <= 1; j += 2) {
            Vector3 tip = P(18 + j * 2.91f, 2.95f, -21);
            column(P(18 + j * 7.5f, .34f, -19.45f), tip, .87f, .76f, 7, C(4e4485));
            Vector3 prev = tip;
            for (int k = 0; k < 7; k++) {
                Vector3 p = Vector3Add(prev, P(-j * .29f, -.39f, .07f * sinf(t + k)));
                link3(prev, p, .093f, .094f, k % 2 ? SUN : C(8262c1));
                prev = p;
            }
        }
    }
}
static void gearFx(float t) {
    for (int k = 0; k < HARPOONS; k++)
        if (quiver[k].life) {
            Spear s = quiver[k];
            Vector3 tip = heightAt(s.p, .91f), dir = heightAt(s.v, 0);
            Vector3 base = Vector3Subtract(tip, Vector3Scale(dir, 3.71f));
            link3(base, tip, .04f, .087f, SEA);
            link3(Vector3Subtract(tip, dir), tip, .24f, .013f, SUN);
            for (int j = -1; j <= 1; j += 2)
                link3(tip,
                      Vector3Add(Vector3Subtract(tip, dir),
                                 P(j * dir.z * .39f, 0, -j * dir.x * .39f)),
                      .089f, .01f, MILK);
            for (int i = 1; i < 9; i++)
                ball(Vector3Subtract(base, Vector3Scale(dir, i * .53f)), .063f * (1 - i * .1f),
                     SEA);
        }
    if (orbitTime)
        for (int k = 0; k < 2; k++) {
            Vector3 center = heightAt(sawPos(k), .74f);
            link3(center, Vector3Add(center, P(0, .19f, 0)), .72f, .69f, C(556fa3));
            ball(center, .32f, ROSE);
            for (int i = 0; i < 12; i++) {
                float a = i * PI / 6 + t * 13;
                Vector3 tooth = Vector3Add(center, P(1.08f * cosf(a), .12f, 1.08f * sinf(a)));
                link3(Vector3Add(center, P(.61f * cosf(a - .35f), .13f, .61f * sinf(a - .35f))),
                      tooth, .194f, .028f, SUN);
                float b = bladeAngle + k * PI - .137f * i;
                ball(Vector3Add(heightAt(hull, .58f), P(2.8f * cosf(b), 0, 2.8f * sinf(b))),
                     .17f * (1 - i / 12.f), ROSE);
            }
        }
    if (armored() && turbo)
        for (int i = -8; i <= 8; i++) {
            float a = i * .172f;
            ball(localPt(sinf(a) * 1.68f, .59f, 1.88f * cosf(a)), .175f, SUN);
        }
}
static void fitting(float t) {
    if (weapon == HARPOON) {
        for (int dir = -1; dir <= 1; dir += 2) {
            link3(localPt(.52f * dir, .94f, -.28f), localPt(.52f * dir, .94f, 1.68f), .14f, .105f,
                  C(864a23));
            link3(localPt(.52f * dir, .94f, 1.68f), localPt(.52f * dir, .94f, 2.34f), .25f, 0, SUN);
        }
    } else if (weapon == SAWS) {
        for (int dir = -1; dir <= 1; dir += 2)
            ball(localPt(1.18f * dir, .73f, .13f), .23f, ROSE);
    }
    if (charm) {
        Color c = armored() ? SUN : SEA;
        for (int j = 0; j < 6; j++) {
            float a = j * PI / 3 + t;
            ball(localPt(.67f * cosf(a), 1.1f, .67f * sinf(a)), .073f, c);
        }
    }
}
