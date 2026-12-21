#pragma once
// Work in the animal's local frame (+Z towards the tail). A ring of
// control points carries its surface normal and coat colour through the gait.
typedef struct {
    Vector3 v, n;
    Color c;
} Pelt;
static void hairVertex(Pelt p) {
    rlColor4ub(p.c.r, p.c.g, p.c.b, p.c.a);
    smoothVertex(pose(p.v), P(p.n.x * cs - p.n.z * sn, p.n.y, p.n.x * sn + p.n.z * cs));
}
static void stitchPelt(Pelt *a, Pelt *b, int count) {
    rlBegin(RL_TRIANGLES);
    for (int i = 0; i < count; i++) {
        hairVertex(a[i]);
        hairVertex(a[i + 1]);
        hairVertex(b[i]);
        hairVertex(b[i]);
        hairVertex(a[i + 1]);
        hairVertex(b[i + 1]);
    }
    rlTexCoord2f(0, 0);
    rlEnd();
}
static Color plush(Color c) { return Fade(c, .63); }
// A tapered oval muscle with an arbitrary long axis and an oval cross-section.
static void muscle(Vector3 a, Vector3 b, float width, float depth, float taper, Color c) {
    Vector3 span = Vector3Subtract(b, a);
    float len = Vector3Length(span);
    if (len < .001)
        return;
    Vector3 axis = Vector3Scale(span, 1 / len);
    Vector3 side =
        Vector3Normalize(Vector3CrossProduct(fabsf(axis.z) > .85 ? P(0, 1, 0) : P(0, 0, 1), axis));
    Vector3 cross = Vector3CrossProduct(axis, side);
    int rows = width > .145 ? 13 : 8, sides = width > .145 ? 22 : 12;
    Pelt strip[2][23];
    for (int i = 0; i <= rows; i++) {
        float a1 = PI * i / rows, f = (1 - cosf(a1)) * .5, r = sinf(a1),
              scale = 1 + taper * (.5 - f);
        Vector3 center = Vector3Lerp(a, b, f);
        float slope = cosf(a1) * scale - .5 * taper * r * r;
        for (int j = 0; j <= sides; j++) {
            float angle = 2 * PI * j / sides, x = cosf(angle), y = sinf(angle);
            Vector3 offset =
                Vector3Add(Vector3Scale(side, width * x), Vector3Scale(cross, depth * y));
            Vector3 normal =
                Vector3Add(Vector3Scale(side, x / width), Vector3Scale(cross, y / depth));
            normal = Vector3Normalize(
                Vector3Subtract(Vector3Scale(normal, r), Vector3Scale(axis, 2 * slope / len)));
            strip[i % 2][j] =
                (Pelt){Vector3Add(center, Vector3Scale(offset, scale * r)), normal, c};
        }
        if (i)
            stitchPelt(strip[1 - i % 2], strip[i % 2], sides);
    }
}
static void puff(Vector3 v, float w, float h, float d, Color c) {
    muscle(Vector3Add(v, P(0, -h, 0)), Vector3Add(v, P(0, h, 0)), w, d, 0, c);
}
static void longEar(Vector3 head, int s, bool rabbit, float gait, float run, Color fur) {
    Pelt strip[2][25];
    float flick = sinf(gait * .41 + s) * .072 + .033 * cosf(tick * .107 + s);
    for (int i = 0; i <= 19; i++) {
        float u = i / 19.f;
        float curve = rabbit ? (.23 * run + .09 + flick + .118 * s) * u * u : .065 * u;
        float h = rabbit ? .86f - .13f * run + .045f * s : .466f;
        Vector3 center =
            Vector3Add(head, P(s * (.138 + (.17 + flick) * u), .124 + h * u, .014 + curve));
        float w = rabbit ? .134 * sqrtf(1 - u * u) * (.55 + 1.25 * u) : .164 * powf(1 - u, .76);
        for (int j = 0; j <= 24; j++) {
            float a = 2 * PI * j / 24, x = cosf(a), z = -sinf(a);
            float bowl = fmaxf(0, -z);
            Vector3 p = Vector3Add(
                center, P(w * x, 0, w * (.57 * z + .46 * bowl * bowl * bowl + s * .47 * x)));
            Vector3 n = Vector3Normalize(P(.62 * x - s * .35 * z, .27 * u - .21 * curve, z));
            Color dye = fur;
            if (z < -.54f && u > .12 && u < .9)
                dye = ColorLerp(C(b04c53), C(ffb5a0), u);
            else if (u > (rabbit ? .87 : .74))
                dye = rabbit ? C(b0785b) : C(422537);
            strip[i % 2][j] = (Pelt){p, n, plush(dye)};
        }
        if (i)
            stitchPelt(strip[1 - i % 2], strip[i % 2], 24);
    }
}
static void muzzle(Vector3 head, bool hare, Color fur, float gait, float run) {
    Color cream = plush(C(fff0d7)), black = C(21152a);
    puff(head, .322, .302, .318, plush(fur));
    float blink = Clamp(
        (cosf((mode == TITLE ? 1.7f + GetTime() * 2.2f : tick * .036f) + (hare ? 2 : 0)) - .985f) *
            65,
        0, 1);
    for (int s = -1; s <= 1; s += 2) {
        longEar(head, s, hare, gait, run, fur);
        Vector3 cheek = Vector3Add(head, P(.172 * s, -.094, -.139));
        puff(cheek, .146, .137, .159, cream);
        if (!hare)
            for (int k = 0; k < 4; k++) {
                Vector3 tip = Vector3Add(cheek, P((.237 - .024 * k) * s, .11 - .069 * k, .173));
                muscle(cheek, tip, .086, .067, 1.13, k == 0 ? plush(fur) : cream);
            }
        Vector3 eye = Vector3Add(head, P(.211 * s, .043, -.223));
        puff(Vector3Add(eye, P(-.007 * s, .024, .017)), .087, .089, .075,
             plush(hare ? C(c07c48) : C(853526)));
        puff(eye, .073, .078 - .069 * blink, .068, black);
        if (blink < .55) {
            Vector3 iris = Vector3Add(eye, P(.036 * s, -.006, -.041));
            puff(iris, .042, .051, .038, hare ? C(337f8c) : C(c06521));
            puff(Vector3Add(iris, P(.013 * s, .004, -.012)), .031, .043, .03, black);
            stone(Vector3Add(iris, P(.024 * s, .028, -.034)), .018, Fade(WHITE, .54));
            stone(Vector3Add(iris, P(.027 * s, -.017, -.034)), .007, WHITE);
        }
        muscle(Vector3Add(eye, P(.034 * s, .099, .022)), Vector3Add(eye, P(-.059 * s, .111, -.039)),
               .018, .017, .42, cream);
        Vector3 lip = Vector3Add(head, P(.058 * s, -.095, hare ? -.307 : -.413));
        puff(lip, .092, .083, .102, cream);
        for (int k = 0; k < 3; k++) {
            Vector3 a = Vector3Add(lip, P(.052 * s, .025 - .019 * k, -.048));
            Vector3 b = Vector3Add(a, P(s * (.18 + .016 * k), .039 - .038 * k, .071));
            rod(a, b, .005, .001, 4, cream);
        }
    }
    if (!hare)
        muscle(Vector3Add(head, P(0, .024, -.194)), Vector3Add(head, P(0, -.063, -.519)), .115,
               .098, .61, plush(fur));
    Vector3 nose = Vector3Add(head, P(0, -.051, hare ? -.396 : -.514));
    puff(nose, .064, .048, .046, hare ? C(b54f56) : black);
    stone(Vector3Add(nose, P(-.019, .026, -.029)), .011, MILK);
}
static Vector3 brushCenter(float u, float gait, float y) {
    return P(-.39 * u + .21 * u * sinf(gait * .5 + u * 2),
             y + .57 + .19 * u + .26 * sinf(4.9 * u + 2.16) + .094 * u * sinf(gait * .63),
             .37 + 1.26 * u);
}
static void brush(float gait, float y) {
    Pelt strip[2][25];
    for (int i = 0; i <= 29; i++) {
        float u = i / 29.f;
        Vector3 center = brushCenter(u, gait, y);
        Vector3 axis = Vector3Normalize(
            Vector3Subtract(brushCenter(u + .01, gait, y), brushCenter(u - .01, gait, y)));
        Vector3 side = Vector3Normalize(Vector3CrossProduct(P(0, 1, 0), axis)),
                up = Vector3CrossProduct(axis, side);
        float r = .238 * powf(fmaxf(0, sinf(PI * u)), .69);
        for (int j = 0; j <= 24; j++) {
            float a = j * PI / 12;
            Vector3 n = Vector3Add(Vector3Scale(side, cosf(a)), Vector3Scale(up, sinf(a)));
            Vector3 v = Vector3Add(center, Vector3Scale(n, r));
            Color fur = ColorLerp(C(a4321c), C(ff8c38), .58 + .38 * n.y);
            if (u > .71 + .054 * sinf(a * 7))
                fur = C(fff2cc);
            strip[i % 2][j] = (Pelt){
                v, Vector3Normalize(Vector3Subtract(n, Vector3Scale(axis, .56 * cosf(PI * u)))),
                plush(fur)};
            if (i > 3 && i < 26 && j < 24 && rand01(i * 111 + j * 37) > .72) {
                Vector3 tip =
                    Vector3Add(v, Vector3Add(Vector3Scale(axis, .115), Vector3Scale(n, .037)));
                rod(Vector3Subtract(v, Vector3Scale(n, .018)), tip, .022, 0, 4, plush(fur));
            }
        }
        if (i)
            stitchPelt(strip[1 - i % 2], strip[i % 2], 24);
    }
}
static void trailScarf(Vector3 neck, float t) {
    Color silk = C(c01026);
    puff(neck, .316, .112, .296, silk);
    puff(Vector3Add(neck, P(.172, -.026, .208)), .117, .109, .125, C(f02d35));
    Vector3 left = {0}, right = {0};
    for (int i = 0; i <= 28; i++) {
        float u = i / 28.f;
        Vector3 v = Vector3Add(neck, P(.18 + u * (.46 + .16 * sinf(t * 5 - u * 4)),
                                       u * (.23 + .21 * sinf(u * 7 - t * 6)), .16 + 1.26 * u));
        Vector3 w = P(.052 * cosf(7 * u + t * 4), .08, .021);
        Vector3 a = pose(Vector3Add(v, w)), b = pose(Vector3Subtract(v, w));
        if (i) {
            Color c = i == 25 || i == 27 ? SUN : C(f42432);
            DrawTriangle3D(left, right, b, c);
            DrawTriangle3D(left, b, a, c);
            DrawTriangle3D(left, b, right, c);
            DrawTriangle3D(left, a, b, c);
        }
        left = a;
        right = b;
    }
}
static void trailAnimal(bool hare, float h, float gait, float run, bool leads) {
    float t = mode == TITLE ? GetTime() : tick / 60.f;
    float bounce = (hare ? .146 : .067) * fabsf(sinf(gait)) * run;
    Color coat = hare ? C(e1ac72) : C(e66425);
    Color fur = plush(coat), cream = plush(C(fff0d7)), foot = hare ? cream : plush(C(422135));
    float y = h + bounce;
    if (leads && invul && tick % 10 < 4)
        fur = plush(C(ffbc84));
    Vector3 rear = P(0, y + (hare ? .37 : .55), hare ? .196 : .354);
    Vector3 neck = P(0, y + (hare ? .565 : .78), hare ? -.293 : -.433);
    Vector3 head = Vector3Add(neck, P(.025 * sinf(3 * t), .192 + .019 * sinf(4 * t), -.141));
    muscle(Vector3Add(rear, P(0, 0, .251)), neck, hare ? .292 : .261, .283, .04, fur);
    puff(rear, .264, .28, .27, fur);
    muscle(Vector3Add(neck, P(0, -.039, .03)), head, .267, .252, .48, fur);
    puff(Vector3Add(neck, P(0, -.148, -.034)), .236, .242, .248, cream);
    if (hare)
        puff(Vector3Add(rear, P(0, .085, .273)), .142, .137, .148, cream);
    else
        brush(gait, y);
    for (int s = -1; s <= 1; s += 2)
        for (int leg = -1; leg <= 1; leg += 2) {
            bool back = leg > 0;
            float phase = gait + (hare ? 0 : s * 1.47) + leg * 1.57;
            float reach = run * sinf(phase) * (hare ? .204 : .269);
            Vector3 root = P(.146 * s, y + (hare ? .38 : .549), back ? rear.z : neck.z + .095);
            Vector3 paw = P(.179 * s, h + .082 + fmaxf(0, cosf(phase)) * .16 * run, root.z + reach);
            Vector3 knee = Vector3Lerp(root, paw, .47);
            knee.z += back ? -.127 : .071;
            Vector3 heel = Vector3Lerp(knee, paw, .56);
            heel.z += back ? .125 : .02;
            muscle(Vector3Add(root, P(0, .146, 0)), Vector3Add(knee, P(0, -.063, 0)),
                   back ? .129 : .098, back ? .169 : .116, .38, fur);
            muscle(Vector3Add(knee, P(0, .079, 0)), Vector3Add(heel, P(0, -.046, 0)), .077, .083,
                   .28, fur);
            muscle(Vector3Add(heel, P(0, .035, 0)), Vector3Add(paw, P(0, -.029, 0)), .052, .057, 0,
                   foot);
            puff(Vector3Add(paw, P(0, 0, -.043)), .079, .063, hare && back ? .172 : .113, foot);
            for (int j = -1; j <= 1; j++)
                puff(Vector3Add(paw, P(j * .037, -.016, hare && back ? -.164 : -.116)), .029, .036,
                     .048, foot);
        }
    muzzle(head, hare, coat, gait, run);
    if (leads)
        trailScarf(neck, t);
}
