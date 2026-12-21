#pragma once
// Fold each petal over a midrib. The lip curls back at the tip, with
// different radial profiles for the six flower species.
static void petalFace(Vector3 a, Vector3 b, Vector3 c, Color color) {
    DrawTriangle3D(a, b, c, color);
    DrawTriangle3D(c, b, a, color);
}
static void windflower(int k, float t) {
    Perch b = platform(ROOST + 1 + k, tick);
    if (Vector2Distance(b.p, den) > 26 || height < 4)
        return;
    Vector3 o = xyz(b.p, b.y);
    int count = (int[]){10, 15, 7, 18, 12, 9}[k];
    Color tone = (Color[]){C(ed485d), C(784cb8), C(ee7121), C(3285ab), C(ce438e), C(e5961e)}[k];
    Color tip = (Color[]){C(ffc792), C(faa1ee), C(fff279), C(8affed), C(feb5c1), C(fff4be)}[k];
    bool lit = k < sung, target = k == sung;
    float pulse = lit && k == sung - 1 ? bell / 45.f : 0;
    float r = b.radius;
    rod(Vector3Add(o, P(0, -1.02, 0)), Vector3Add(o, P(0, -.18, 0)), .39, r, 24, C(305665));
    rod(Vector3Add(o, P(0, -.29, 0)), o, r * .91, r, 27, Fade(lit ? C(ef9630) : C(529970), .97));
    for (int j = 0; j < count; j++) {
        int seed = 931 * k + 67 * j;
        float a = j * 2 * PI / count + 1.85 * k + .055 * sinf(t + k);
        float reach = r * (1.06 + .19 * rand01(seed) + .12 * pulse);
        float curl = .08 + .34 * rand01(seed + 40) + .15 * sinf(2.3 * t + j) + .37 * pulse;
        Vector3 mid = {0}, left = {0}, right = {0};
        for (int i = 0; i <= 6; i++) {
            float u = i / 6.f;
            float radius = Lerp(.3 * r, reach, u);
            float h = -.04 + .08 * sinf(u * PI) + curl * u * u * u;
            float w = sin(PI * powf(u, .75 + .12 * k)) * r * 3.5 / count;
            Vector3 m = Vector3Add(o, P(radius * cosf(a), h, radius * sinf(a)));
            Vector3 l = Vector3Add(m, P(-w * sinf(a), -.23 * w, w * cosf(a)));
            Vector3 q = Vector3Add(m, P(w * sinf(a), -.27 * w, -w * cosf(a)));
            Color color = ColorLerp(tone, tip, u * u);
            if (i) {
                petalFace(mid, left, l, color);
                petalFace(mid, l, m, color);
                Color shade = ColorLerp(color, tone, .31);
                petalFace(mid, right, q, shade);
                petalFace(mid, q, m, shade);
                if (j % 3 != 1)
                    rod(mid, m, .015, .012, 4, tip);
            }
            mid = m;
            left = l;
            right = q;
        }
        if (rand01(seed + 6) > .56) {
            Vector3 root = Vector3Add(o, P(.51 * r * cosf(a), -.62, .51 * r * sinf(a)));
            Vector3 end = Vector3Add(
                root, P(.19 * sinf(t + j), -1.4 * rand01(seed + 19) - .3, .13 * cosf(t + j)));
            rod(root, end, .047, .012, 4, C(266967));
            stone(end, .071, Fade(tip, .54));
        }
    }
    for (int j = 0; j < 66; j++) {
        float a = 2.39996 * j, d = (.085f + .079f * sqrtf(j)) * r;
        stone(Vector3Add(o, P(d * cosf(a), .021, d * sinf(a))), .084 + .047 * rand01(23 * j + k),
              lit ? SUN : ColorLerp(C(b35734), C(ffa539), rand01(61 * j + k)));
    }
    if (target || pulse > 0) {
        for (int j = 0; j < 38; j++) {
            float u = fmodf(.47 * t + rand01(48 * j), 1);
            float a = j * 2.39996 + u * 1.7;
            float d = pulse > 0 ? (1 - pulse) * 3.4 : r * (.29 + .43 * u);
            stone(Vector3Add(o, P(d * cosf(a), u * (pulse > 0 ? 3.1 : 1.75), d * sinf(a))),
                  .09 * sinf(u * PI), Fade(SUN, .54));
        }
        if (target)
            firebird(Vector3Add(o, P(.34 * cosf(t), 2 + .23 * sinf(t * 3), -1)), t, .56);
    }
    if (height >= b.y && onBranch(ROOST + k + 1, den)) {
        rod(xyz(den, b.y + .146), xyz(den, b.y + .16), .42, .42, 16, C(563043));
    }
}
