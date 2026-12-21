// The entry gallery carries communications, the hot deck feeds the reactor
// and the engine room exposes the orbiting containment coils.
static void gantries(float t) {
    Color duct = C(202736), trim = C(596579), strap = C(9e4b28);
    for (int k = 0; k < 3; k++) {
        float z = -5 - 16 * k;
        if (fabsf(raid.p.z - z) > 20)
            continue;
        float bias = k == 0 ? -1.1 : k == 1 ? 1.2 : -.36;
        Color lamp = lit(k == 0 ? C(7fd7ff) : k == 1 ? C(ff6627) : C(c282ff));
        deckBox(bias, 6.02, z, 3.38, .61, 15, duct);
        for (int i = 0; i < 5; i++) {
            float x = bias + (i - 2) * .58;
            fuselage(P(x, 5.76, z + 7.5), P(x, 5.76, z - 7.5), .234, .234, i == k ? strap : trim);
        }
        for (int i = 0; i < 3; i++) {
            float b = z - 5.2 + i * 4.88 + yardHash(i + 91 * k);
            deckBox(.39 * k, 5.48, b, 9.59, .18, .73, duct);
            deckBox(bias, 5.32, b, 3.61, .22, .46, trim);
            deckBox(bias, 5.19, b, 2.99, .048, .24, lamp);
            float x = i == 1 ? 4.15 : -4.15;
            fuselage(P(x, 5.41, b), P(x + (x > 0 ? 2.71 : -2.71), 3.97, b), .14, .17, trim);
        }
        // Sagging bundles run to different racks on each deck.
        for (int j = 0; j < 5; j++) {
            float sign = (j ^ k) & 1 ? 1 : -1;
            float sag = .43 + yardHash(j * 7 + k * 197) * 1.38;
            float start = z + yardHash(j * 79 + k) * 3;
            Vector3 prev = P(sign * (1.86 + j * .21), 5.64, start + 4);
            for (int i = 1; i <= 10; i++) {
                float u = i * .1;
                Vector3 next = P(sign * (1.86 + j * .21 + u * 3.65), 5.64 - sinf(PI * u) * sag,
                                 start + 4 - u * (7.5 + j));
                fuselage(prev, next, .039, .039, j == k ? strap : duct);
                prev = next;
            }
        }
        for (int j = 0; j < 12; j++) {
            float f = yardHash(k * 313 + j * 41 + 7), x = (f > .43 ? 1 : -1) * 6.35;
            float b = z - 6 + 12 * yardHash(j * 31 + k);
            float y = 4.63 + .13 * (j % 3);
            deckBox(x, y, b, .53, .132, .35 + f * 1.4, duct);
            if (f > .45)
                deckBox(x * .955, y, b, .09, .071, .2 + .81 * f, lamp);
        }
        for (int i = 0; i < 42; i++) {
            float x = yardHash(k + i * 19) * 12 - 6;
            float y = fmodf(yardHash(k * 311 + i) * 6 + t * (.061 + yardHash(347 + i) * .21), 6);
            float b = z + 13 * yardHash(k * 47 + i * 17) - 6;
            deckBox(x + .26 * sinf(t + i), y, b, .011, .026, .014, i % 4 ? trim : lamp);
        }
    }
}
static void bulkheadRim(int k, float z, bool locked) {
    Color shadow = C(111824), trim = C(40495a), lamp = lit(locked ? ROSE : SEA);
    for (int side = -1; side <= 1; side += 2) {
        float x = side * 3.45;
        deckBox(x, 2.41, z + .67, .39, 4.3, .21, shadow);
        for (int j = 0; j < 6; j++) {
            float y = .44 + j * .71;
            deckBox(x, y, z + .87, .26, .21, .35, trim);
            if (j == k || j == 4)
                deckBox(x, y, z + 1.06, .17, .07, .045, lamp);
        }
        fuselage(P(side * 2.68, 3.89, z + .67), P(side * 2.02, 4.58, z + .67), .126, .126, trim);
        fuselage(P(side * 2.68, 3.89, z + .78), P(side * 2.02, 4.58, z + .78), .043, .043, lamp);
        if (locked) {
            deckBox(side * 1.41, 1.11, z + .39, 2.19, 1.31, .16, shadow);
            deckBox(side * 1.41, 1.12, z + .48, 1.91, .96, .06, trim);
            for (int h = 0; h < 5; h++)
                fuselage(P(side * (.32 + .46 * h), 2.02, z + .419),
                         P(side * (.54 + .46 * h), 2.22, z + .419), .062, .062, shadow);
        }
    }
}

// Concentric iris behind the core and branching discharges from its poles.
static void reactorField(Vector3 p, float t) {
    Color hot = lit(raid.deck == 3 ? C(ff5a23) : C(599bfa));
    for (int j = 0; j < 18; j++) {
        float a = j * PI / 9 + t * .047, b = a + .32;
        Vector3 v = add(p, P(4.11 * cosf(a), 4.11 * sinf(a), -2.28));
        Vector3 u = add(p, P(4.11 * cosf(b), 4.11 * sinf(b), -2.28));
        fuselage(v, u, .29, .29, C(283444));
        fuselage(add(v, P(0, 0, .29)), add(u, P(0, 0, .29)), .049, .049, hot);
        fuselage(v, add(p, P(3.21 * cosf(b), 3.21 * sinf(b), -1.62)), .23, .072, C(86504a));
    }
    for (int side = -1; side <= 1; side += 2) {
        for (int j = 0; j < 3; j++) {
            float z = -45.99f + j * .32f;
            Vector3 upper = P(side * (6.6 - j * .37), 5.86, z);
            Vector3 lower = P(side * (4.79 - j * .28), 0, z);
            fuselage(upper, lower, .22, .17, j == 1 ? C(96372a) : C(485260));
            for (int k = 0; k < 5; k++) {
                float q = .09 + .18 * k;
                Vector3 a = Vector3Lerp(lower, upper, q);
                fuselage(a, Vector3Lerp(lower, upper, q + .031), .259, .26,
                         j == 1 && k % 2 ? hot : C(161827));
            }
        }
        for (int j = 0; j < 2; j++) {
            float a = sinf(t * 1.31 + side * 1.32 + j) * .71;
            Vector3 source = add(p, P(1.36 * side, .27 + .2 * j, .36));
            Vector3 target = add(p, P(2.58 * side * cosf(a), 1.13 + .51 * j, 2.58 * sinf(a)));
            Vector3 prev = source;
            for (int k = 1; k <= 9; k++) {
                float q = k / 9.f;
                Vector3 next = Vector3Lerp(source, target, q);
                int key = k * 34 + j * 571 + side * 12 + (int)(t * 16);
                next.y += sinf(PI * q) * (.44 * yardHash(key) - .22);
                next.z += sinf(PI * q) * (.33 * yardHash(key + 43) - .165);
                fuselage(prev, next, j ? .016 : .008, .009, j ? hot : lit(MILK));
                prev = next;
            }
        }
    }
}
