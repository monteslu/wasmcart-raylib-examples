#pragma once
// The same blocks that block shots and ships supply the city's geometry.
static void highrise(Tower b, int i, float t, bool detailed) {
    float x = b.center.x, z = b.center.z, h = 2 * b.half.y, w = b.half.x, d = b.half.z;
    Color steel = {(unsigned char)(36 + 205 * yardHash(i + 19)), (unsigned char)(b.style * 30), 72,
                   103};
    Color tint[] = {C(ffc46f), C(2fdcff), C(ffa038), C(ff5096), C(879dff)};
    Color light = lit(tint[b.style]), metal = C(243047), edging = C(516281);
    DrawCubeV(b.center, mul(b.half, 2), steel);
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
            DrawCube(P(x + s * w * .83f, h * .5f + 2, z + d + .53f), .26f, h + 4, .16f, light);
            DrawCube(P(x + s * w * .83f, h * .5f + 2, z - d - .53f), .26f, h + 4, .16f, light);
        }
        DrawCube(P(x, h + .14f, z), 1.12f * w, .29f, d * 1.27f, light);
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
        DrawCube(p, w, h, w * .8f, (Color){(unsigned char)(26 + i), 23, 72, 103});
        if (i % 5 == 2)
            DrawCube(add(p, P(0, h * .49f, 0)), w + .1f, .58f, w * .8f + .3f, lit(C(ffa052)));
    }
    // Elevated freight lanes circle beyond the playable perimeter.
    for (int j = 0; j < 32; j++) {
        float a = j * PI / 16, b = (j + 1) * PI / 16;
        float y = 27 + 18 * sinf(3 * a), ny = 27 + 18 * sinf(3 * b);
        Vector3 from = P(171 * cosf(a), y, 171 * sinf(a)), to = P(171 * cosf(b), ny, 171 * sinf(b));
        if (dot3(sub(from, cam.position), look) < -25)
            continue;
        fuselage(from, to, 1.65f, 1.65f, C(2d384f));
        fuselage(add(from, P(0, 1.63f, 0)), add(to, P(0, 1.63f, 0)), .31f, .31f, lit(C(33ccf9)));
        if (j % 2 == 1)
            fuselage(P(from.x, 0, from.z), from, 4, 2, C(19384f));
    }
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
    fuselage(glassPoint(x, y, depth), glassPoint(a, b, depth), width * depth / 400,
             width * depth / 400, c);
}
static void casing(float x, float y, float width, float height, float depth, Color c) {
    float d = depth + .016f;
    DrawCube(glassPoint(x, y, d), width * d / 400, height * d / 400, .032f, c);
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
        // Canopy arch, bracing and parallel hydraulic hoses.
        rib(top, -48, out, 365, .84f, 16, base);
        rib(top - 10 * s, -48, out - 10 * s, 365, .79f, 4, trim);
        rib(top + 18 * s, -48, out + 18 * s, 365, .82f, 3.2f, edge);
        rib(top + 23 * s, -48, out + 23 * s, 365, .83f, 1.64f, C(935443));
        rib(out, 250, out - s * 82, 401, .77f, 19, trim);
        rib(out, 250, out - s * 82, 401, .73f, 11, base);
        rib(out - 13 * s, 250, out - s * 95, 401, .69f, 2.6f, C(70665c));
        for (int j = 0; j < 5; j++) {
            float v = .16f + j * .14f;
            float xx = Lerp(top, out, v), yy = Lerp(-48, 365, v);
            rib(xx - 16, yy + s * 4, xx + 22, yy - s * 8, .73f, 4, edge);
            fuselage(glassPoint(xx, yy, .72f), glassPoint(xx, yy, .69f), .006f, .006f, trim);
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
            fuselage(glassPoint(u, y, .53f), glassPoint(u, y, .48f), .012f, .01f, base);
            fuselage(glassPoint(u, y, .47f), glassPoint(u, y, .456f), .0084f, .007f, trim);
            rib(u - 4, y + 2, u + 4, y - 2, .44f, 1.05f, lit(j == 0 ? SUN : SEA));
        }
        for (int j = 0; j < 7; j++) {
            float u = x + s * 98, y = 382 + j * 9;
            casing(u, y, 14, 6, .5f, edge);
            casing(u, y, 11, 3.7f, .45f, lit(j % 3 == 1 ? C(ff8541) : C(1a837e)));
        }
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
    for (int side = -1; side <= 1; side += 2) {
        Vector2 c = side < 0 ? radar : gyro;
        for (int i = 0; i < 3; i++)
            DrawCircleLinesV(c, 35 - 10 * i, Fade(green, .33f));
        for (int i = 0; i < 20; i++) {
            float a = i * PI / 10;
            Vector2 d = V(cosf(a), sinf(a));
            line(Vector2Add(c, Vector2Scale(d, 32)), Vector2Add(c, Vector2Scale(d, 36)), 1.1f,
                 green);
        }
    }
    Vector2 sweep = V(sinf(t * .047f), -cosf(t * .047f));
    line(radar, Vector2Add(radar, Vector2Scale(sweep, 34)), 1, green);
    for (int i = 0; i < count(); i++) {
        if (!bots[i].hp)
            continue;
        Vector3 d = sub(bots[i].p, ship);
        Vector2 pos = Vector2Scale(V(dot3(d, starboard), d.z * cosf(yaw) - d.x * sinf(yaw)), .36f);
        pos = Vector2Add(radar, Vector2ClampValue(pos, 0, 30));
        DrawCircleV(pos, i == lock ? 3.5f : 2.15f, i == lock ? MILK : ROSE);
    }
    DrawCircleV(radar, 1.75f, SEA);
    Vector2 r = V(cosf(bank), -sinf(bank));
    Vector2 center = Vector2Add(gyro, V(0, pitch * 18));
    line(Vector2Subtract(center, Vector2Scale(r, 24)), Vector2Add(center, Vector2Scale(r, 24)),
         1.7f, SUN);
    line(V(639, 404), V(663, 404), 1.5f, green);
    text("ALT", 593, 375, 12, green);
    text(TextFormat("%03d", (int)ship.y), 593, 392, 16, MILK);
    text("SPD", 213, 375, 12, green);
    text(TextFormat("%03d", (int)(Vector3Length(motion) * 216)), 213, 392, 16, MILK);
    for (int i = 0; i < 9; i++) {
        DrawRectangle(194 + i * 4, 419, 3, 9, i < Vector3Length(motion) * 12 ? SEA : C(1c3642));
        DrawRectangle(575 + i * 4, 419, 3, 9, i < ship.y / 10 ? SEA : C(1c3642));
    }
}
