#pragma once
// The mill spans the river, the upper gantry, and a buried dynamo.
// Scenery uses a separate hash so rendering cannot advance demolition physics.
static float slag(int k) {
    unsigned h = (unsigned)k * 0x9e3779b9u;
    h = (h ^ (h >> 16)) * 0x7feb352du;
    return (h >> 8) / 16777216.f;
}
static Vector3 radial(Vector3 c, float r, float a, float depth) {
    return add(c, P(r * cosf(a), r * sinf(a), depth));
}
static void band(Vector3 c, float radius, float z, float width, Color color) {
    for (int j = 0; j < 48; j++)
        bar(radial(c, radius, j * PI / 24, z), radial(c, radius, (j + 1) * PI / 24, z), width,
            color);
}
static void quench(float t) {
    Color iron = C(314051), copper = C(ba673d), lamp = emissive(C(ffac43));
    Vector3 c = P(-10.5, 3.45, -6);
    // Two offset rims support the swept paddles on a single drive shaft.
    bar(add(c, P(0, 0, -9)), add(c, P(0, 0, 1.7)), .81, iron);
    bar(c, add(c, P(0, 0, 1.89)), .58, copper);
    band(c, 5.14, -1, .26, iron);
    band(c, 5.14, 1, .22, copper);
    band(c, 4.89, 1, .055, lamp);
    band(c, 1.46, 1, .21, iron);
    for (int j = 0; j < 14; j++) {
        float a = t * .35f + j * PI / 7;
        bar(radial(c, .43, a, 1), radial(c, 5.14, a + .23, 1), .14, iron);
        bar(radial(c, 5.14, a + .23, 1), radial(c, 5.14, a + .23, -1), .13, copper);
        for (int k = 0; k < 4; k++) {
            float u = a + .23f - k * .039f;
            bar(radial(c, 5.28 + k * .12, u, -1.22), radial(c, 5.28 + k * .12, u, 1.22), .14,
                k == 3 ? copper : iron);
        }
    }
    // A raised aqueduct empties onto the buckets. Water has its own
    // moving material and breaks into droplets below the spout.
    DrawCube(P(-15, 9.54, -6), 11, 1.1, 3.4, iron);
    bar(P(-19, 9, -4.26), P(-9.44, 9, -4.26), .095, lamp);
    DrawCylinderEx(P(-9.4, 9.7, -6), P(-8.42, 3.1, -6), .85, .45, 16, (Color){44, 166, 218, 106});
    for (int i = 0; i < 72; i++) {
        float u = fmodf(t * (.61f + .27f * slag(i + 77)) + slag(i), 1);
        Vector3 drop = P(-9.6 + 3.3 * slag(i + 8) + 2.2 * u,
                         7.9 + u * (2 + 3 * slag(i + 31) - 12 * u), -5 + 3 * u * slag(i + 32));
        bar(drop, add(drop, P(.028f, -.14f * u, 0)), .03, emissive(C(abe2fb)));
    }
    // A stepped diversion dam runs into a rocky gorge below the aqueduct.
    for (int i = 0; i < 19; i++) {
        float x = -31 + 3.5f * i + 1.6f * slag(i + 93),
              h = 2.2f + fabsf(x) * .42f + 5 * slag(13 * i);
        float r = 1.4f + 2.8f * slag(17 * i + 3);
        Vector3 p = P(x, h, -18 - 7 * slag(i + 4));
        DrawCylinderEx(add(p, P(.74f - r, -h - 4, 0)), p, 1.56 * r, .64 * r, 5 + i % 3, C(273c52));
    }
    DrawCube(P(-.5, 1.3, -16), 16, 7, 4, C(404862));
    for (int i = -1; i < 2; i++) {
        float x = 4.6f * i;
        DrawCube(P(x, 3, -13.91), 3.62, 4.6, .26, C(101d35));
        if (i != 1)
            DrawCube(P(x, 1.2, -13.57), 3.22, 5.6f - i, .45, (Color){77, 190, 205, 106});
    }
    bar(P(-9, 5, -13.87), P(9, 5, -13.87), .12, lamp);
    for (int j = 0; j < 3; j++) {
        float a = PI * j * 2 / 3 + t * .17f;
        Vector3 p = P(2 + 5 * cosf(a), 7 + .81f * sinf(t + j), -14);
        for (int k = -1; k <= 1; k += 2) {
            Vector3 elbow = add(p, P(.43f * k, .16f + .18f * sinf(6 * t + j), 0));
            bar(p, elbow, .042, iron);
            bar(elbow, add(elbow, P(.35f * k, -.11f + .23f * sinf(6 * t + j), .07f)), .028, iron);
        }
    }
    // River locks with two spillways and counterweights on the right bank.
    for (int i = 0; i < 3; i++) {
        float x = 6 + i * 5, height = 8.6 - 2.1 * i;
        DrawCube(P(x, 3, -9), 1.18, 15, 2.82, iron);
        if (i < 2) {
            DrawCube(P(x + 2.5, height, -9), 4.62, 1.28, 1.68, copper);
            DrawCube(P(x + 2.5, height * .5 - 1, -9.11), 4.1, height + 1, 1,
                     (Color){36, 151, 242, 106});
            bar(P(x + 2.5, height, -8.1), P(x + 2.5, 13, -8.1), .071, iron);
        }
        DrawCube(P(x, 9.34, -7.54), .67, .23, .17, lamp);
    }
    DrawCube(P(11, 11, -9), 13, .71, 2.21, iron);
    conduit(P(11, -2, -2), P(11, 7, -2), .61, copper);
    conduit(P(11, 7, -2), P(16, 7, -4), .57, copper);
}
static void skyport(float t) {
    Color steel = C(393955), signal = emissive(C(ff4b59));
    for (int i = 0; i < 24; i++) {
        float x = -34 + 2.9 * i + slag(i) * 1.2, h = 1 + 10 * slag(10 + i),
              z = -19 - 13 * slag(i + 1);
        float w = 1.16f + 2.9f * slag(39 * i + 18);
        Color hull = (Color[]){C(35334f), C(622844), C(4e365e), C(212440)}[i % 4];
        DrawCube(P(x, h * .5 - 3, z), w, h + 6, 3, hull);
        float roof = h;
        int steps = (int)(slag(737 + i) * 4);
        for (int j = 0; j < steps; j++) {
            float ledge = w * (.84f - .21f * j);
            float rise = .52f + slag(28 * i + j) * 1.12f;
            DrawCube(P(x, roof + rise * .5f, z), ledge, rise, 2.61f, hull);
            DrawCube(P(x, roof, z + 1.32f), ledge, .057f, .05f, signal);
            roof += rise;
        }
        if (i % 4 == 1)
            DrawCube(P(x + w * .39f, h * .56f, z + 1.52), .076f, h * .94f, .065f,
                     emissive(C(ee7396)));
        for (int j = 0; j < 17; j++) {
            float u = slag(69 * i + j), y = h - .5f - j * .61f;
            if (y < -1 || u < .18f)
                continue;
            DrawCube(P(x + (u - .55f) * w * .65f, y, z + 1.52),
                     w * (.08f + .22f * slag(j + 38 * i)), .11, .06,
                     emissive(u < .6 ? C(ffa575) : C(987de3)));
        }
        if (slag(i + 385) > .47f) {
            float height = .7f + 2.3f * slag(i + 98);
            bar(P(x, roof, z), P(x, roof + height, z), .048, steel);
            DrawSphereEx(P(x, roof + height, z), .104, 5, 6, signal);
        }
    }
    // Freight dirigible, ribbed envelope and underslung cabin.
    Vector3 c = P(-8 + 7 * sinf(.21 * t), 8.3 + .48 * cosf(.84 * t), -12);
    for (int j = 0; j < 26; j++) {
        float a = PI * j / 26, b = PI * (j + 1) / 26;
        Vector3 p = add(c, P(-6.6 * cosf(a), 0, 0)), q = add(c, P(-6.6 * cosf(b), 0, 0));
        DrawCylinderEx(p, q, 2.16 * sinf(a), 2.16 * sinf(b), 18,
                       j == 6 || j == 18 ? signal
                       : j < 4 || j > 21 ? steel
                                         : C(985b4d));
    }
    for (int i = 0; i < 8; i++) {
        float a = .25f * PI * i;
        for (int j = 3; j < 23; j++) {
            float u = PI * j / 26, v = PI * (j + 1) / 26;
            Vector3 p =
                add(c, P(-6.6 * cosf(u), 2.15 * sinf(u) * cosf(a), 2.15 * sinf(u) * sinf(a)));
            Vector3 q =
                add(c, P(-6.6 * cosf(v), 2.15 * sinf(v) * cosf(a), 2.15 * sinf(v) * sinf(a)));
            bar(p, q, .032f, i == 2 ? emissive(C(ffac4c)) : steel);
        }
    }
    for (int side = -1; side <= 1; side += 2) {
        Vector3 fin = add(c, P(-5.61, side * 1.3, 0));
        DrawCylinderEx(fin, add(fin, P(-1.35, side * 1.14, 0)), .7, .25, 4, steel);
        for (int k = 0; k < 2; k++)
            bar(add(c, P(side * 3.1, -1.17, k * .92)), add(c, P(side * 1.74, -2.73, k * .68)), .047,
                steel);
    }
    DrawCube(add(c, P(0, -2.79, 0)), 4.6, 1.14, 1.66, steel);
    DrawCube(add(c, P(.4, -2.69, .85)), 3.5, .26, .14, emissive(SUN));
    for (int j = 0; j < 3; j++) {
        float a = j * 2 * PI / 3 + 17 * t;
        Vector3 hub = add(c, P(-2.74, -2.66, 0));
        DrawCylinderEx(hub, add(hub, P(0, cosf(a), sinf(a))), .121, .062, 6, C(bfb2a4));
    }
    // Hoist tower carrying a load across the skyline.
    Vector3 hook = P(8 + 3 * cosf(.36 * t), 5.8 + 1.62 * sinf(t * .78), -7);
    DrawCube(P(9, 10, -7), 18, .81, 1, steel);
    for (int side = -1; side <= 1; side += 2) {
        float x = 12 + side * .89f;
        bar(P(x, -4, -7), P(x, 13, -7), .36, steel);
        bar(P(x, 13, -7), P(3, 10, -7), .083, steel);
        bar(add(hook, P(side * .84, 0, 0)), P(hook.x + side * .84, 10, -7), .051, steel);
    }
    DrawCube(hook, 2.8, 1.36, 1.81, C(aa4036));
    for (int j = -1; j <= 1; j += 2)
        DrawCube(add(hook, P(j * .89, 0, 0)), .27, 1.4, 1.85, C(fab056));
}
static void dynamo(float t) {
    Vector3 c = P(0, 3.8, -9);
    Color steel = C(24253b), wire = emissive(reactors > 1 ? C(c34bff) : C(ff4853));
    DrawCylinderEx(add(c, P(0, 0, -5)), c, 21, 18, 40, C(211e32));
    band(c, 10.86, 1, .46, steel);
    band(c, 10.25, 1, .126, wire);
    band(c, 8.97, 1, .45, C(493a66));
    for (int j = 0; j < 9; j++) {
        float a = j * 2 * PI / 9 - .14 * t;
        Vector3 p = radial(c, 8, a, 1);
        DrawCylinderEx(p, radial(c, 14, a + .15, 2), .97, 1.71, 6, steel);
        conduit(radial(c, 11, a, 1.9), radial(c, 16, a - .16, 3), .39, C(815780));
        bar(radial(c, 9.4, a + .08, 2), radial(c, 11.4, a + .11, 2.8), .099, wire);
        if (j % 3 != 1)
            continue;
        Vector3 from = p;
        for (int i = 1; i <= 18; i++) {
            float u = i / 18.f, spark = slag(i + 37 * j + 18 * (int)(t * 12));
            Vector3 to = radial(c, 7.96 + .74 * (spark - .5), a + u * .69, 2.24);
            bar(from, to, .017 + .037 * spark, wire);
            from = to;
        }
    }
}
