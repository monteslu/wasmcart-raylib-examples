#pragma once
static void firebird(Vector3 p, float t, float size) {
    Color flame = Fade(C(ff7628), .54f), gold = Fade(SUN, .54f);
    stone(p, size * .38f, C(c83924));
    stone(Vector3Add(p, P(0, -.08f * size, .18f * size)), size * .27f, gold);
    Vector3 head = Vector3Add(p, P(0, .32f * size, .24f * size));
    stone(head, .31f * size, flame);
    rod(head, Vector3Add(head, P(0, -.13f * size, .58f * size)), .16f * size, 0, 6, SUN);
    for (int s = -1; s <= 1; s += 2) {
        Vector3 eye = Vector3Add(head, P(s * .15f * size, .07f * size, .24f * size));
        stone(eye, .083f * size, INK);
        stone(Vector3Add(eye, P(0, .03f * size, .068f * size)), .025f * size, MILK);
        rod(head, Vector3Add(head, Vector3Scale(P(.17f * s, .63f, -.19f), size)), .17f * size, 0, 6,
            ROSE);
        Vector3 elbow = Vector3Add(p, Vector3Scale(P(s * .8f, .38f + .32f * sinf(6 * t), 0), size));
        rod(p, elbow, .24f * size, .145f * size, 7, flame);
        for (int i = 0; i < 8; i++) {
            float f = i / 7.f;
            Vector3 root = Vector3Lerp(p, elbow, .22f + .78f * f);
            Vector3 tip =
                Vector3Add(root, Vector3Scale(P(s * (.32f + .93f * f),
                                                f * (.86f + .8f * sinf(6 * t - .72f)) - .46f,
                                                f - 1 + .54f * (f - 1)),
                                              size));
            rod(root, tip, .16f * size, .019f * size, 5, i < 3 ? ROSE : flame);
            rod(Vector3Lerp(root, tip, .66f), tip, .07f * size, 0, 5, gold);
        }
    }
    for (int i = -2; i <= 2; i++) {
        Vector3 prev = p;
        for (int j = 1; j <= 8; j++) {
            float f = j / 8.f;
            Vector3 tip = Vector3Add(p, Vector3Scale(P(f * (.28f * i + .31f * sinf(3 * t + 4 * f)),
                                                       -f * (2.16f - .31f * abs(i)), -1.21f * f),
                                                     size));
            rod(prev, tip, .11f * size * (1.1f - f), .09f * size * (1 - f), 5, i ? flame : gold);
            prev = tip;
        }
    }
}
static void songNest(Vector3 top, float t) {
    for (int i = 0; i < 61; i++) {
        float a = i * 2.39996f, h = .08f + .26f * rand01(i + 384);
        float r = 1.23f + .52f * h + .12f * rand01(i + 27);
        float b = a + .28f + rand01(i + 401) * .67f;
        Vector3 u = Vector3Add(top, P(cosf(a) * r, h, sinf(a) * r));
        Vector3 v = Vector3Add(top, P(cosf(b) * r, .45f - h, sinf(b) * r));
        rod(u, v, .098f, .042f, 5, ColorLerp(C(663535), C(e5a752), rand01(i + 22)));
        if (i % 6 == 0) {
            Vector3 tip =
                Vector3Add(u, P(.39f * cosf(a), .41f + .17f * sinf(t + i), .39f * sinf(a)));
            rod(u, tip, .154f, 0, 5, i % 4 ? SUN : ROSE);
        }
    }
}
static void highTrail(float t, Camera3D cam) {
    Vector2 eye = V(cam.position.x, cam.position.z);
    for (int i = 0; i <= ROOST; i++) {
        Perch b = canopy[i];
        if (Vector2Distance(b.p, den) > 44)
            continue;
        // Cut away overhead branches between the player and the lens.
        Vector2 sight = Vector2Subtract(eye, den);
        float f = Clamp(
            Vector2DotProduct(Vector2Subtract(b.p, den), sight) / Vector2LengthSqr(sight), 0, 1);
        Vector2 onLine = Vector2Lerp(den, eye, f);
        if (height < b.y - .65f && (f > .02f || onBranch(i, den)) &&
            Vector2Distance(b.p, onLine) < b.radius + .51f &&
            b.y < Lerp(height + 1, cam.position.y, f) + 2.6f)
            continue;
        Vector3 top = xyz(b.p, b.y);
        float s = i % 2 ? 1 : -1;
        Vector3 root = Vector3Add(top, P(4.2f * s, -b.y, -.8f));
        Vector3 bend = Vector3Add(top, P(3 * s, -1.16f, -.3f));
        Color bark = Fade(C(814144), .9f);
        rod(root, bend, .85f, .48f, 9, bark);
        rod(bend, Vector3Add(top, P(0, -.86f, 0)), .45f, .57f, 7, bark);
        rod(Vector3Add(top, P(0, -.94f, 0)), Vector3Add(top, P(0, -.08f, 0)), .8f, b.radius, 21,
            bark);
        Color moss = (Color[]){C(55aa57), C(25ad94), C(859d43), C(cb7140)}[i];
        rod(Vector3Add(top, P(0, -.16f, 0)), top, b.radius + .13f, b.radius, 21, Fade(moss, .97f));
        for (int j = 0; j < 23; j++) {
            int k = 235 * i + j * 67 + 90;
            float a = 2.39996f * j + i;
            Vector3 edge = Vector3Add(top, P(b.radius * cosf(a), -.18f, b.radius * sinf(a)));
            if (rand01(k) > .34f)
                tuft(edge, .23f + .48f * rand01(k + 1), moss, k, 15);
            else {
                Vector3 end =
                    Vector3Add(edge, P(.2f * sinf(t + a), -.5f - 1.33f * rand01(k + 2), 0));
                rod(edge, end, .04f, .023f, 4, moss);
                stone(end, .074f + .06f * rand01(k + 4), Fade(i == ROOST ? SUN : SEA, .54f));
            }
        }
        // Wildflowers grow along the edge facing away from the launch.
        for (int j = 0; j < 42; j++) {
            unsigned k = 389 * i + 31 * j;
            float a = 2.4f * j + .37f * i, r = b.radius * (.77f + .21f * rand01(k + 31));
            Vector3 u = Vector3Add(top, P(r * cosf(a), 0, r * sinf(a)));
            float h = .11f + .34f * rand01(k + 16);
            Vector3 tip = Vector3Add(u, P(.15f * cosf(a + t), h, .12f * sinf(a)));
            rod(u, tip, .066f, .01f, 4, wind(C(9ac824)));
            if (rand01(k + 3) < .32f) {
                for (int petal = 0; petal < 5; petal++) {
                    float a = petal * 1.25664f;
                    Vector3 v = Vector3Add(tip, P(.153f * cosf(a), .086f, .153f * sinf(a)));
                    rod(tip, v, .087f, .036f, 5, j % 2 ? MILK : C(ff89af));
                }
                stone(tip, .086f, SUN);
            }
        }
        if (i == ROOST)
            songNest(top, t);
        if (height >= b.y && onBranch(i, den)) {
            Vector3 shadow = xyz(den, b.y + .035f);
            rod(xyz(den, b.y + .02f), shadow, .38f, .39f, 14, C(233342));
        }
        if (i == ROOST && highest < ROOST)
            firebird(Vector3Add(top, P(1.03f, 2.29f + .27f * sinf(3 * t), -1.38f)), t, 1.2f);
        if (highest < ROOST && i == nextPerch)
            for (int j = 0; j < 25; j++) {
                float a = j * 2.4f + t;
                float h = fmodf(rand01(197 * j) + .36f * t, 1);
                stone(Vector3Add(top, P(1.4f * cosf(a), h * 2, 1.4f * sinf(a))),
                      .076f * sinf(PI * h), Fade(SUN, .54f));
            }
    }
    if (featherFlash)
        firebird(
            Vector3Add(xyz(den, height + 2.17f + (85 - featherFlash) * .05f), P(1.1f, 0, -1.48f)),
            t, .87f);
}
