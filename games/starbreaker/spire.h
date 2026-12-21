#pragma once
// The same blocks that block shots and ships supply the city's geometry.
static void highrise(Tower b, int i, float t, bool detailed) {
    float x = b.center.x, z = b.center.z, h = 2 * b.half.y, w = b.half.x, d = b.half.z;
    Color steel = {(unsigned char)(36 + 205 * yardHash(i + 19)), (unsigned char)(b.style * 30), 72,
                   103};
    Color tint[] = {C(ffc46f), C(2fdcff), C(ffa038), C(ff5096), C(879dff)};
    Color light = lit(tint[b.style]), metal = C(243047), edging = C(516281);
    DrawCubeV(b.center, mul(b.half, 2), steel);
    if (b.style == 2 && i % 3 == 2)
        light = lit(C(6cdbeb));
    if (b.style == 0) {
        // A stepped observation tower with tapering brass spandrels.
        for (int k = 0; k < 3; k++) {
            DrawCube(P(x, h - k * 2, z), w * 2 + .7f, .24f, d * 2 + .7f, k ? edging : light);
        }
        DrawCube(P(x, h + 1.25f, z), 1.6f * w, 2.5f, 1.57f * d, metal);
        DrawCube(P(x, h + 2.66f, z), w, .35f, d, light);
    } else if (b.style == 1) {
        // Forked crown with illuminated ribs.
        for (int s = -1; s <= 1; s += 2) {
            DrawCube(P(x + s * w * .84f, h * .5f + 2, z), w * .35f, h + 4, d * 2 + .9f, metal);
            float side = x + s * w * 1.021f;
            DrawCube(P(side, h * .55f, z), .23, h * .91f, 1.63 * d, steel);
            DrawCube(P(side + .14f * s, h * .58f, z - .73f * d), .13, h * .89f, .19, light);
            DrawCube(P(side + .17f * s, h * .94f, z), .21, .62, 1.7 * d, edging);
            DrawCube(P(x + s * w * .83f, h * .5f + 2, z + d + .53f), .26f, h + 4, .16f, light);
            DrawCube(P(x + s * w * .83f, h * .5f + 2, z - d - .53f), .26f, h + 4, .16f, light);
        }
        DrawCube(P(x, h + .14f, z), 1.12f * w, .29f, d * 1.27f, light);
    } else if (b.style == 2 && i % 3 == 2) {
        // Open antenna court with three offset ceramic fins.
        for (int j = -1; j <= 1; j++) {
            float rx = x + j * w * .59f, y = h + 2.2f + j * 1.31f;
            DrawCube(P(rx, y - 3, z), w * .32f, 6, d * 1.45f, edging);
            DrawCube(P(rx, y, z), w * .32f, .19, d * 1.45f, light);
            DrawCube(P(rx, y - 4, z + d * .74f), .19, 7.5, .13, light);
        }
        fuselage(P(x, h, z), P(x, h + 6, z), .36, .09, metal);
        DrawSphereEx(P(x, h + 6, z), .27, 4, 7, lit(ROSE));
    } else if (b.style == 2 && i % 3 == 1) {
        // Survey station with a rotating dish and stepped brick base.
        float a = .005 * t + i;
        DrawCube(P(x, h + .36, z), w * 1.54, .72, d * 1.65, metal);
        Vector3 base = P(x, h + 2, z), normal = P(.77 * cosf(a), .64, .77 * sinf(a));
        fuselage(P(x, h, z), base, 1.45, .62, edging);
        fuselage(base, add(base, mul(normal, 1.7)), 1.36, 3.77, metal);
        fuselage(add(base, mul(normal, 1.7)), add(base, mul(normal, 1.83)), 3.8, 3.74, light);
        fuselage(add(base, mul(normal, 1.83)), add(base, mul(normal, 2)), 3.7, 3.6, edging);
        fuselage(base, add(base, mul(normal, 4)), .49, .13, metal);
        DrawSphereEx(add(base, mul(normal, 4)), .23, 4, 6, lit(C(fffcee)));
    } else if (b.style == 2) {
        float r = fminf(w, d);
        fuselage(P(x, h, z), P(x, h + 3, z), r, r * .82f, metal);
        fuselage(P(x, h + 2.3f, z), P(x, h + 2.66f, z), r + .5f, r + .5f, light);
        fuselage(P(x, h + 3, z), P(x, h + 4, z), r * .8f, r * .5f, edging);
    } else if (b.style == 3) {
        DrawCube(P(x, h + .22f, z), w * 2.23f, .45f, d * 2.19f, metal);
        for (int s = -1; s <= 1; s += 2) {
            Vector3 p = P(x + s * w, h * .5f, z + s * d);
            DrawCube(p, .4f, h, .39f, light);
            DrawCube(add(p, P(.31f * s, 0, -.6f * s)), .27f, h, 1.8f, metal);
        }
    } else {
        DrawCube(P(x, h - 1.69f, z), 2 * w + .4f, 3.45f, 2 * d + .4f, metal);
        DrawCube(P(x, h - 3.47f, z), 2 * w + .6f, .24f, 2 * d + .6f, light);
        DrawCube(P(x, h + 1, z), w * 1.42f, 2, d * 1.58f, steel);
    }
    if (!detailed)
        return;
    // Equipment clusters break the roofline around the taller spires.
    if (i % 3 != 0)
        for (int k = 0; k < 3; k++) {
            float a = yardHash(i * 37 + k) * PI * 2;
            Vector3 p = P(x + .45f * w * cosf(a), h + 1.12f, z + .45f * d * sinf(a));
            DrawCube(p, w * .27f, 2.25f, d * .41f, metal);
            DrawCube(add(p, P(0, 1.14f, 0)), w * .23f, .17f, d * .32f, edging);
            DrawCube(add(p, P(0, 1.26f, 0)), w * .17f, .057f, .27f, light);
        }
    if (b.style == 1)
        for (int s = -1; s <= 1; s += 2) {
            float q = x + s * w * 1.02f;
            for (int j = -2; j < 3; j++) {
                Vector3 p = P(q, h * .54f, z + d * j * .37f);
                DrawCube(p, .19f, h * .77f, 1.39f, steel);
                if (j <= 0)
                    DrawCube(add(p, P(s * .11f, 0, -.76f)), .13f, h * .77f, .15f, light);
            }
            for (int j = 1; j < 5; j++) {
                DrawCube(P(q, h * j * .22f, z), .77f, .41f, d * 2, edging);
            }
        }
    int n = 1 + (int)(yardHash(i + 45) * 4);
    for (int j = 0; j < n; j++) {
        float y = h * (.19f + .65f * yardHash(31 * i + j + 42));
        DrawCube(P(x, y, z), w * 2 + .22f, .52f, d * 2 + .22f, metal);
        if (j == 0 || b.style == 0)
            DrawCube(P(x, y + .23f, z), w * 2 + .36f, .12f, d * 2 + .36f, light);
    }
    for (int s = -1; s <= 1; s += 2) {
        float a = .86f * s * w;
        DrawCube(P(x + a, h * .39f, z), .64f, h * .78f, d * 2 + .31f, edging);
        DrawCube(P(x, h * .31f, z + s * d * .69f), 2 * w + .21f, h * .62f, .34f, metal);
        Vector3 mast = P(x + w * .53f * s, h, z + d * .4f * s);
        Vector3 tip = add(mast, P(0, 4 + yardHash(96 * i + s) * 5, 0));
        fuselage(mast, tip, .38f, .056f, metal);
        if (sinf(t * .082f + i * 31) > -.43f)
            DrawSphereEx(tip, .19f, 4, 6, lit(ROSE));
    }
    if (i % 3 == 0) {
        float y = h * .78f;
        DrawCube(P(x, y, z - d - .46f), w * 1.23f, 4, .45f, metal);
        for (int j = -2; j <= 2; j++) {
            float a = .34f + .24f * sinf(.038f * t + j * 2.46f);
            DrawCube(P(x + j * w * .23f, y, z - d - .74f), .8f, 5 * a, .15f, light);
        }
    }
}
// The district line uses the same chord interpolation for carriages and deck.
static Vector3 viaduct(float slot) {
    float a = slot * PI / 20;
    return P(171 * cosf(a), 29 + 14 * sinf(a * 3) + 7 * cosf(a * 2), 171 * sinf(a));
}
static Vector3 railPoint(float slot, float height) {
    float n = floorf(slot);
    return add(Vector3Lerp(viaduct(n), viaduct(n + 1), slot - n), P(0, height, 0));
}
static void expressLine(Camera3D cam, Vector3 look, float t) {
    Color steel = C(303c52), frame = C(826454), stripe = lit(C(ffb359));
    for (int j = 0; j < 40; j++) {
        Vector3 a = viaduct(j), b = viaduct(j + 1);
        if (dot3(look, sub(a, cam.position)) < -36)
            continue;
        float f = j * PI / 20;
        Vector3 inward = P(-cosf(f), 0, -sinf(f));
        fuselage(a, b, 1.58, 1.58, steel);
        Vector3 u = add(a, mul(inward, 1.6f)), v = add(b, mul(inward, 1.6f));
        fuselage(u, v, .18, .18, lit(C(8bffec)));
        fuselage(add(u, P(0, -2, 0)), add(v, P(0, -2, 0)), .42, .42, frame);
        Vector3 foot = P(a.x, 0, a.z);
        if (j % 2 == 0) {
            fuselage(foot, a, 3.81, 1.85, steel);
            Vector3 fork = Vector3Lerp(a, foot, .42);
            fuselage(fork, railPoint(j - .38f, 0), 1.41, .8, frame);
            fuselage(fork, railPoint(j + .38f, 0), 1.41, .8, frame);
        }
        if (j == 5 || j == 16 || j == 29 || j == 34) {
            Vector3 apex = add(a, P(0, 23 + j * .38f, 0));
            for (int k = -1; k <= 1; k += 2) {
                Vector3 base = add(a, mul(inward, k * 5.3f));
                fuselage(base, apex, 1.2, .46, frame);
                fuselage(base, foot, 1.3, 2, steel);
                for (int m = 1; m <= 4; m++)
                    fuselage(apex, add(railPoint(j + k * m * .42f, 0), mul(inward, 1.6)), .115,
                             .155, steel);
            }
            DrawSphereEx(apex, .74, 5, 8, stripe);
        }
    }
    for (int route = 0; route < 3; route++) {
        float cursor = route * 13.333f + t * .024f;
        Vector3 cab = railPoint(cursor, 3.21);
        if (dot3(look, sub(cab, cam.position)) < -61)
            continue;
        Color paint = route == 0 ? C(c3521c) : route == 1 ? C(14a2b5) : C(cedeec);
        for (int j = 0; j < 5 + route; j++) {
            float a = cursor - j * .293f;
            Vector3 nose = railPoint(a, 3.21), tail = railPoint(a - .28f, 3.21);
            fuselage(tail, nose, 1.63, 1.64, paint);
            fuselage(add(tail, P(0, .56, 0)), add(nose, P(0, .56, 0)), 1.61, 1.61, C(0c1832));
            fuselage(add(tail, P(0, 1.82, 0)), add(nose, P(0, 1.82, 0)), .87, .87, steel);
            for (int i = 0; i < 3; i++) {
                float k = a - .019f - i * .083f;
                fuselage(railPoint(k, 3.89f), railPoint(k - .067f, 3.89f), 1.653, 1.653, stripe);
            }
        }
        fuselage(cab, railPoint(cursor + .21f, 3.02), 1.7, .68, paint);
        fuselage(railPoint(cursor + .21f, 3.02), railPoint(cursor + .234f, 3.02), .65, .55,
                 lit(WHITE));
    }
    // Low central maglev shuttle stays below the minimum flight envelope.
    float radius = 39;
    for (int i = 0; i < 42; ++i) {
        float a = i * PI / 21, b = (i + 1) * PI / 21;
        Vector3 p = P(radius * cosf(a), .58, radius * sinf(a)),
                q = P(radius * cosf(b), .58, radius * sinf(b));
        fuselage(p, q, .76, .76, steel);
        fuselage(add(p, P(0, .73, 0)), add(q, P(0, .73, 0)), .115, .115, lit(C(f09341)));
    }
    for (int i = 0; i < 6; i++) {
        float a = .015f * t - .123f * i, b = a - .114f;
        Vector3 p = P(radius * cosf(a), 1.95, radius * sinf(a)),
                q = P(radius * cosf(b), 1.95, radius * sinf(b));
        fuselage(p, q, .8, .8, C(dc682f));
        fuselage(add(p, P(0, .26, 0)), add(q, P(0, .26, 0)), .79, .79, C(132333));
        fuselage(add(p, P(0, .59, 0)), add(q, P(0, .59, 0)), .59, .59, C(c1cbda));
        fuselage(p, Vector3Lerp(p, q, .085), .91, .91, lit(i == 0 ? WHITE : C(5ecce3)));
    }
}
static void shipyard(Camera3D cam, float t) {
    Vector3 look = unit(sub(cam.target, cam.position));
    DrawCube(P(0, -2, 0), 950, 4, 950, (Color){1, 77, 80, 69});
    for (int i = 0; i < 46; i++) {
        Tower b = towers[i];
        Vector3 delta = sub(b.center, cam.position);
        if (dot3(look, delta) < -46)
            continue;
        highrise(b, i, t, Vector3Length(delta) < 105);
    }
    // Distant towers beyond the combat zone and silhouettes on the horizon.
    for (int i = 0; i < 122; i++) {
        float a = i * 2.4f, r = 185 + yardHash(i + 2) * 202;
        float h = 22 + 95 * yardHash(i + 19), w = 11 + 16 * yardHash(i + 8);
        Vector3 p = P(r * cosf(a), h * .5f, r * sinf(a));
        if (dot3(sub(p, cam.position), look) < 0)
            continue;
        Color skin = {(unsigned char)(26 + i), (unsigned char)(30 * (i % 5)), 72, 103};
        DrawCube(p, w, h, w * .8f, skin);
        if (i % 4 == 3) {
            Vector3 q = add(p, P(w * .19f, h * .52f, 0));
            DrawCube(q, w * .7, h * .42, w * .64, skin);
            DrawCube(add(q, P(0, h * .21f, 0)), w * .76, .66, w * .7, lit(C(59cce4)));
        } else if (i % 7 == 1) {
            Vector3 roof = add(p, P(0, h * .5, 0));
            fuselage(roof, add(roof, P(0, h * .45, 0)), w * .41, .48, C(526583));
            DrawSphereEx(add(roof, P(0, h * .45, 0)), .88, 4, 7, lit(ROSE));
        }
        if (i % 5 == 2)
            DrawCube(add(p, P(0, h * .49f, 0)), w + .1f, .58f, w * .8f + .3f, lit(C(ffa052)));
    }
    expressLine(cam, look, t);
    // Light trails stream below the combat floor.
    for (int i = 0; i < 46; i++) {
        float speed = .27f + .44f * yardHash(i + 52), r = 22 + yardHash(i + 535) * 102;
        float a = t * speed / r * (i % 2 ? 1 : -1) + i * 2.48f;
        Vector3 p = P(cosf(a) * r, 1.41f + yardHash(i + 625) * 1.2f, sinf(a) * r);
        if (dot3(sub(p, cam.position), look) < 0 || cityHit(p, 0))
            continue;
        Vector3 v = P(-sinf(a), 0, cosf(a));
        fuselage(p, add(p, mul(v, 3)), .46f, .34f, C(3d526a));
        fuselage(p, sub(p, mul(v, 5)), .13f, .016f, lit(i % 2 ? C(ff7944) : SEA));
    }
    for (int i = 0; i < 34; i++) {
        float a = i * 2.24f, r = 34 + yardHash(i + 971) * 87;
        Vector3 p = P(r * cosf(a), .41f, r * sinf(a));
        float w = 4 + 14 * yardHash(i + 324), d = 5 + 8 * yardHash(i + 724);
        DrawCube(p, w, .81f, d, C(304765));
        DrawCube(add(p, P(0, .44f, 0)), w - .4f, .11f, d - .4f, (Color){51, 33, 88, 103});
        for (int j = 0; j < 4; j++)
            DrawCube(add(p, P((j - 1.5f) * .22f * w, .64f, 0)), w * .18f, .35f, d * .72f,
                     C(172d44));
    }
}
// Canopy hardware in eye space. Local coordinates are projected from distinct
// depths so the rails have thickness and the instrument faces remain readable.
static Vector3 glassPoint(float x, float y, float depth) {
    return P((x - 400) * depth / 400, (225 - y) * depth / 400, -depth);
}
static void rib(float x, float y, float a, float b, float depth, float width, Color c) {
    smoothTube(glassPoint(x, y, depth), glassPoint(a, b, depth), width * depth / 400,
               width * depth / 400, width > 7 ? 18 : 9, c);
}
// Machine a rounded rim along a screen-aligned contour. The two ends
// have different radii so the lip catches highlights around each corner.
static void panelProfile(float x, float y, float hx, float hy, float depth, float radius,
                         float height, float lip, bool face, Color c) {
    const bool dial = hx == 0 && hy == 0;
    int steps = dial ? (radius >= 26 ? 16 : 7) : radius >= 7 ? 5 : 2;
    int slices = dial ? 4 * steps : 4 * (steps + 1);
    Vector3 lastOuter = {0}, lastInner = {0}, prevNormal = {0};
    float pitch = lip * depth / (400 * height);
    Vector3 flat = P(0, 0, 1);
    rlBegin(RL_TRIANGLES);
    rlColor4ub(c.r, c.g, c.b, c.a);
    for (int i = 0; i <= slices; i++) {
        int quadrant = (i / (steps + 1)) % 4;
        float angle =
            dial ? 2 * PI * i / slices : (quadrant + (i % (steps + 1)) / (float)steps) * PI * .5f;
        float u = cosf(angle), v = sinf(angle);
        float cx = x + (quadrant == 0 || quadrant == 3 ? hx : -hx),
              cy = y + (quadrant < 2 ? -hy : hy);
        Vector3 outer = glassPoint(cx + radius * u, cy - radius * v, depth + height);
        Vector3 inner = glassPoint(cx + (radius - lip) * u, cy - (radius - lip) * v, depth);
        Vector3 normal = unit(P(u, v, pitch + ((cx - 400) * u + (225 - cy) * v + radius) / 400));
        if (i) {
            smoothVertex(lastOuter, prevNormal);
            smoothVertex(outer, normal);
            smoothVertex(lastInner, prevNormal);
            smoothVertex(lastInner, prevNormal);
            smoothVertex(outer, normal);
            smoothVertex(inner, normal);
            if (face) {
                smoothVertex(lastInner, flat);
                smoothVertex(inner, flat);
                smoothVertex(glassPoint(x, y, depth), flat);
            }
        }
        lastOuter = outer;
        lastInner = inner;
        prevNormal = normal;
    }
    rlTexCoord2f(0, 0);
    rlEnd();
}
static void casing(float x, float y, float width, float height, float depth, Color c) {
    float r = fminf(12, .36f * fminf(width, height));
    panelProfile(x, y, width * .5f - r, height * .5f - r, depth, r, .013f, fminf(3, r * .24f), true,
                 c);
}
static void canopySpline(float start, float end, int sign, float side, float depth, float width,
                         Color c) {
    // Rounded, bowed canopy supports. Normals follow the bend instead of
    // terminating in flat cylinders at each segment.
    Vector3 last[15] = {0}, previous[15] = {0};
    rlBegin(RL_TRIANGLES);
    rlColor4ub(c.r, c.g, c.b, c.a);
    for (int h = 0; h <= 20; h++) {
        float u = h / 20.f;
        float x = Lerp(start, end, u) + sign * (side + 28 * u * (1 - u) * 4);
        Vector3 axis = unit(P(end - start + sign * 112 * (1 - 2 * u), -413, 0));
        Vector3 across = P(-axis.y, axis.x, 0);
        Vector3 p = glassPoint(x, -48 + 413 * u, depth);
        Vector3 a = {0}, n = {0}, b = {0}, m = {0};
        for (int j = 0; j <= 14; j++) {
            float q = j * PI / 7;
            Vector3 radial = add(mul(across, cosf(q)), P(0, 0, sinf(q)));
            Vector3 next = add(p, mul(radial, width * depth / 400));
            if (j && h) {
                smoothVertex(a, n);
                smoothVertex(last[j], previous[j]);
                smoothVertex(b, m);
                smoothVertex(b, m);
                smoothVertex(last[j], previous[j]);
                smoothVertex(next, radial);
            }
            a = last[j];
            n = previous[j];
            b = next;
            m = radial;
            last[j] = next;
            previous[j] = radial;
        }
    }
    rlTexCoord2f(0, 0);
    rlEnd();
}
// Flight gauntlets, cuff seals, knuckle plates and illuminated grip triggers.
static void flightGrip(int side, float t) {
    float x = 400 + side * 354 + turn * 13 + 1.8f * sinf(t * .034f);
    float y = 389 + climb * 11 + 1.2f * cosf(t * .06f + side);
    Color glove = C(33394a), pad = C(171c29), seal = C(ba5624), steel = C(929296);
    float u = 400 + side * 381;
    rib(u, 476, x, y, .365, 18, pad);
    rib(x, y + 10, x - side * 4, y - 38, .35, 15, glove);
    rib(x - side * 4, y - 37, x - side * 4, y - 42, .348, 12, steel);
    rib(x - side * 4, y - 41, x - side * 4, y - 46, .344, 8,
        lit(side > 0 ? (beam ? MILK : ROSE) : SUN));
    casing(x, y - 18, 23, 24, .326, pad);
    for (int i = 0; i < 3; i++)
        rib(x - 7, y - 25 + 4 * i, x + 6, y - 25 + 4 * i, .317, 1, lit(i ? C(138da6) : C(ffcd8f)));
    Vector3 wrist = glassPoint(u + side * 3, 441, .271), knuckle = glassPoint(x, y + 8, .295);
    smoothTube(glassPoint(u + side * 41, 490, .241), wrist, .024, .019, 22, seal);
    smoothTube(wrist, knuckle, .017, .016, 18, glove);
    for (int j = 0; j < 4; j++) {
        Vector3 a = Vector3Lerp(wrist, knuckle, .066f * j);
        smoothTube(a, Vector3Lerp(a, knuckle, .061), .019, .019, 18, j == 1 ? steel : pad);
    }
    smoothOrb(knuckle, .016, 10, 20, glove);
    rib(x + side * 4, y + 24, x + side * 11, y + 36, .254, 6.8, pad);
    rib(x + side * 2, y + 24, x + side * 11, y + 34, .246, 3.8, seal);
    rib(x + side * 1, y + 26, x + side * 10, y + 36, .24, 1.13, steel);
    rib(x + side * 12, y + 7, x + side * 19, y + 29, .249, 4.3, glove);
    for (int i = 0; i < 4; ++i) {
        float fy = y - 5 + 8 * i;
        float fx = x - side * (19 - 1.2f * i);
        Color plate = i ? C(52576a) : seal;
        rib(fx, fy, fx - side * 1.5f, fy + 6, .294, 4.3, pad);
        rib(fx, fy, x + side * 7, fy - 2, .284, 4.5, glove);
        rib(fx + side * 4, fy - 1, fx + side * 13, fy - 2, .274, 3.7, plate);
        rib(fx + side * 9, fy - 4, fx + side * 15, fy - 4, .268, .68, steel);
    }
    float press = (side > 0 ? beam : surge) ? 4 : 0;
    rib(x + side * 12, y + 8, x + side * 20, y - 10, .267, 8, glove);
    rib(x + side * 20, y - 9, x + side * 10, y - 22 + press, .263, 7, glove);
    rib(x + side * 11, y - 21 + press, x + side * 7, y - 23 + press, .259, 6, pad);
    rib(x + side * 16, y - 18 + press, x + side * 10, y - 22 + press, .252, 2.5, steel);
    smoothOrb(glassPoint(x + side * 20, y - 10, .263), .00486, 7, 14, glove);
    smoothOrb(glassPoint(x + side * 7, y - 23 + press, .259), .00401, 7, 14, pad);
    for (int j = 0; j < 4; j++) {
        float fy = y - 5 + 8 * j, fx = x - side * (19 - 1.2f * j);
        smoothOrb(glassPoint(fx, fy, .284), .0033, 6, 11, pad);
        rib(fx + side * 4, fy + 1, fx + side * 13, fy, .269, .58, j ? steel : seal);
        smoothOrb(glassPoint(fx + side * 13, fy - 2, .273), .00244, 6, 10, j ? steel : seal);
    }
}
static void consoleBezel(float x, float y) {
    Color rim = C(b67644), glass = lit(C(061521));
    panelProfile(x, y, 0, 0, .466, 50, .034, 2, true, C(101d2e));
    panelProfile(x, y, 0, 0, .457, 48, .009, 2, true, C(627693));
    panelProfile(x, y, 0, 0, .449, 46, .008, 1, true, rim);
    panelProfile(x, y, 0, 0, .438, 45, .011, 2, true, C(273645));
    panelProfile(x, y, 0, 0, .424, 43, .014, 1, true, C(4a5967));
    panelProfile(x, y, 0, 0, .419, 42, .005, 2, true, C(b98849));
    panelProfile(x, y, 0, 0, .415, 39.8, .004, .39, true, glass);
    for (int k = 0; k < 6; k++) {
        float a = (k + .5f) * PI / 3;
        float px = x + 45 * cosf(a), py = y + 45 * sinf(a);
        smoothOrb(glassPoint(px, py, .441), .00235, 5, 9, C(101924));
        smoothOrb(glassPoint(px, py, .439), .00158, 5, 9, C(c6b796));
        rib(px - .89, py + .7, px + .89, py - .7, .436, .33, C(1d2c3d));
    }
}
static void cockpit3D(Shader sh, float t) {
    Camera3D cam = {P(0, 0, 0), P(0, 0, -1), P(0, 1, 0), 58.7155f, CAMERA_PERSPECTIVE};
    BeginMode3D(cam);
    BeginShaderMode(sh);
    float interior = 1;
    SetShaderValue(sh, GetShaderLocation(sh, "cabin"), &interior, SHADER_UNIFORM_FLOAT);
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &cam.position, SHADER_UNIFORM_VEC3);
    Color trim = C(425977), base = C(151d30), edge = C(1d3343), screen = lit(C(061722));
    casing(400, 456, 824, 125, .76f, base);
    casing(400, 441, 246, 87, .56f, trim);
    casing(400, 442, 241, 78, .51f, screen);
    for (int s = -1; s <= 1; s += 2) {
        float x = 400 + s * 226, offset = bank * 7 + .11f * kick * sinf(t * 1.9f);
        float out = 400 + s * 387;
        float top = 400 + s * 272 + offset;
        rib(top, -13, 400 + s * 231, 6, .76, 12, base);
        rib(400 + s * 231, 6, 400 + s * 141, -12, .76, 12, base);
        rib(400 + s * 237, 16, 400 + s * 141, -2, .73, 1.8, C(b87b46));
        rib(400 + s * 241, 10, 400 + s * 210, 5, .701, 1.3, lit(C(ffca80)));
        // Canopy arch, bracing and parallel hydraulic hoses.
        canopySpline(top, out, s, 0, .84f, 16, base);
        canopySpline(top, out, s, -11, .79f, 4, trim);
        canopySpline(top, out, s, 17, .82f, 3.2f, edge);
        canopySpline(top, out, s, 23, .83f, 1.64f, C(935443));
        rib(out, 250, out - s * 82, 401, .77f, 19, trim);
        rib(out, 250, out - s * 82, 401, .73f, 11, base);
        rib(out - 13 * s, 250, out - s * 95, 401, .69f, 2.6f, C(70665c));
        for (int j = 0; j < 5; j++) {
            float v = ((float[]){.147, .248, .437, .578, .714})[j];
            float xx = Lerp(top, out, v) + s * 112 * v * (1 - v), yy = Lerp(-48, 365, v);
            float nextX = Lerp(top, out, v + .073f) + s * 112 * (v + .073f) * (.927f - v);
            rib(xx - 11 * s, yy, nextX - 11 * s, yy + 30, .764, 1.4,
                lit(j % 2 ? C(fa9856) : C(54b6c9)));
            rib(xx + 11 * s, yy, nextX + 11 * s, yy + 30, .74, 3.1, C(9c603e));
            rib(xx - 16, yy + s * 4, xx + 22, yy - s * 8, .73f, 4, edge);
            smoothTube(glassPoint(xx, yy, .72f), glassPoint(xx, yy, .69f), .006f, .006f, 22, trim);
        }
        // Flanking instrument pods with recessed anti-glare displays.
        casing(x, 421, 209, 147, .68f, base);
        casing(x, 408, 180, 113, .626f, trim);
        casing(x, 410, 175, 104, .57f, edge);
        casing(x, 408, 166, 95, .51f, screen);
        rib(x - 101, 352, x + 101, 352, .47f, 7, base);
        rib(x - 96, 348, x + 96, 348, .455f, 1.62f, trim);
        rib(400 + s * 116, 430, 400 + s * 144, 352, .46f, 9, base);
        rib(400 + s * 116, 430, 400 + s * 144, 352, .431f, 1.37f, C(98644d));
        float u = 400 + s * 358;
        casing(u, 397, 51, 153, .65f, base);
        casing(u, 408, 43, 132, .55f, edge);
        for (int j = 0; j < 4; j++) {
            float y = 350 + j * 27;
            smoothTube(glassPoint(u, y, .53f), glassPoint(u, y, .48f), .012f, .01f, 22, base);
            smoothTube(glassPoint(u, y, .47f), glassPoint(u, y, .456f), .0084f, .007f, 22, trim);
            rib(u - 4, y + 2, u + 4, y - 2, .44f, 1.05f, lit(j == 0 ? SUN : SEA));
        }
        for (int j = 0; j < 7; j++) {
            float u = x + s * 98, y = 382 + j * 9;
            casing(u, y, 14, 6, .5f, edge);
            // Shield integrity on the port bank, weapons recovery to starboard.
            float level = s < 0 ? shield / (float)hullMax : 1 - beam / 7.f;
            Color on = s < 0 ? (shield <= 2 ? ROSE : SEA) : (overdrive ? SUN : C(ffa655));
            casing(u, y, 11, 3.7f, .45f, lit(j >= 7 - level * 7 ? on : C(14313c)));
        }
        consoleBezel(s < 0 ? 147 : 651, 404);
        float stack = 400 + s * 134;
        casing(stack, 421, 38, 81, .436, base);
        for (int j = 0; j < 3; j++) {
            float hy = 395 + j * 19;
            smoothTube(glassPoint(stack, hy, .422), glassPoint(stack, hy, .391), .008, .007, 22,
                       trim);
            rib(stack - 4, hy + 2, stack + 4, hy - 3, .38, 1, lit(j ? C(b76c37) : SUN));
        }
        for (int j = 0; j < 5; j++) {
            float xx = 400 + s * (25 + j * 40);
            casing(xx, 453, 24, 16, .392, edge);
            rib(xx - 7, 447, xx + 7, 447, .38, 1, lit(j % 2 ? C(eaa462) : C(46bfcd)));
        }
        rib(400 + s * 131, 383, 400 + s * 96, 393, .46, 6, base);
        rib(400 + s * 96, 393, 400 + s * 25, 393, .46, 6, base);
        rib(400 + s * 123, 382, 400 + s * 94, 390, .435, 1.5, lit(C(f3bc62)));
        flightGrip(s, t);
        float q = 400 + s * 64;
        rib(q, 403, q + 34 * s, 372, .46f, 4, trim);
        rib(q + 34 * s, 372, q + 102 * s, 365, .49f, 3.7f, base);
    }
    EndShaderMode();
    EndMode3D();
}
static void canopy(float t) {
    Vector2 radar = V(147, 404), gyro = V(651, 404);
    Color green = C(60f3cb);
    // Pitch ladder clipped to the rotating artificial horizon.
    Vector2 along = V(cosf(bank), -sinf(bank)), up = V(-along.y, along.x);
    for (int j = -31; j <= 31; j++) {
        float x = sqrtf(31 * 31 - j * j);
        Vector2 p = Vector2Add(gyro, Vector2Scale(up, j));
        Color c = j > pitch * 18 ? C(713219) : C(13577c);
        line(Vector2Subtract(p, Vector2Scale(along, x)), Vector2Add(p, Vector2Scale(along, x)),
             1.08f, Fade(c, .45f));
    }
    for (int j = -3; j <= 3; j++)
        if (j) {
            float y = pitch * 18 + 8 * j;
            if (fabsf(y) < 28) {
                Vector2 p = Vector2Add(gyro, Vector2Scale(up, y));
                Vector2 tick = Vector2Scale(along, j % 2 ? 5 : 9);
                line(Vector2Subtract(p, tick), Vector2Add(p, tick), .66f, Fade(MILK, .7f));
            }
        }
    DrawCircleGradient(radar, 34, Fade(green, .16f), Fade(green, 0));
    for (int side = -1; side <= 1; side += 2) {
        Vector2 c = side < 0 ? radar : gyro;
        DrawRing(c, 36.4, 37.2, 0, 360, 64, C(318588));
        DrawRing(c, 38, 39, side < 0 ? 181 : 214, side < 0 ? 282 : 339, 32, C(f0af6f));
        DrawRing(c, 39, 39.6, 0, 137, 44, C(717f85));
        for (int i = 0; i < 3; i++)
            DrawCircleLinesV(c, 35 - 10 * i, Fade(green, .33f));
        for (int i = 0; i < 20; i++) {
            float a = i * PI / 10;
            Vector2 d = V(cosf(a), sinf(a));
            line(Vector2Add(c, Vector2Scale(d, 32)), Vector2Add(c, Vector2Scale(d, 36)), 1.1f,
                 green);
        }
    }
    for (int j = 0; j < 5; j++)
        DrawRing(radar, 2, 32, t * 2.693f - 90 - j * 6 - 6, t * 2.693f - 90 - j * 6, 8,
                 Fade(green, .13f - .023f * j));
    Vector2 sweep = V(sinf(t * .047f), -cosf(t * .047f));
    line(radar, Vector2Add(radar, Vector2Scale(sweep, 34)), 1, green);
    for (int i = 0; i < count(); i++) {
        if (!bots[i].hp)
            continue;
        Vector3 d = sub(bots[i].p, ship);
        Vector2 pos = Vector2Scale(V(dot3(d, starboard), d.z * cosf(yaw) - d.x * sinf(yaw)), .36f);
        pos = Vector2Add(radar, Vector2ClampValue(pos, 0, 30));
        if (i == lock)
            DrawRing(pos, 4.55f, 5.25f, 0, 360, 18, Fade(SUN, .75f));
        DrawCircleV(pos, i == lock ? 3.5f : 2.15f, i == lock ? MILK : ROSE);
    }
    DrawCircleV(radar, 1.75f, SEA);
    Vector2 r = V(cosf(bank), -sinf(bank));
    Vector2 center = Vector2Add(gyro, V(0, pitch * 18));
    line(Vector2Subtract(center, Vector2Scale(r, 24)), Vector2Add(center, Vector2Scale(r, 24)),
         1.7f, SUN);
    line(V(639, 404), V(663, 404), 1.5f, green);
    text("ALT", 587, 375, 12, green);
    text(TextFormat("%03d", (int)ship.y), 587, 392, 16, MILK);
    text("SPD", 213, 375, 12, green);
    text(TextFormat("%03d", (int)(Vector3Length(motion) * 216)), 213, 392, 16, MILK);
    for (int i = 0; i < 9; i++) {
        DrawRectangle(194 + i * 4, 419, 3, 9, i < Vector3Length(motion) * 12 ? SEA : C(1c3642));
        DrawRectangle(570 + i * 4, 419, 3, 9, i < ship.y / 10 ? SEA : C(1c3642));
    }
}
