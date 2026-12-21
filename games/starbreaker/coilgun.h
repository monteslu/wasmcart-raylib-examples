// View-space assembly. Keeping the support hand separate lets the pilot
// throw up the deflector without moving the barrel off its sight line.
static void coilgun(Boarding *r, Vector3 eye, float t) {
    float spring = r->fire / 5.f;
    float kick = spring * spring;
    float kickBomb = Clamp(r->flash / 18.f, 0, 1);
    float guard = fminf(1, fminf(r->guard / 8.f, (51 - r->guard) / 8.f));
    float walk = sinf(r->walk);
    float twist = sinf(PI * kickBomb);
    Color leather = C(15192a), grip = C(182436), edge = C(59647a), chrome = C(b1b6bd);
    Color coat = C(91342b), trim = C(f0782d), wire = lit(r->guard ? SUN : SEA);
    // A separate shader material keeps brushed grain attached to the view model.
    leather.a = grip.a = edge.a = chrome.a = coat.a = trim.a = 252;
    Vector3 base =
        add(eye, add(mul(r->right, .176 + .016 * cosf(r->walk * .5) + .026 * guard + .029 * twist),
                     P(0, -.205 + .012 * walk - .006 * cosf(3 * t) - twist * .027, 0)));
    float retreat = .034 * kick + .051 * kickBomb;
#define G(x, y, z)                                                                                 \
    add(base, add(mul(r->right, (x) - .057f * ((z) - .32f)),                                       \
                  add(P(0, (y) + ((z) - .33f) * (.038f * kick + .12f * kickBomb), 0),              \
                      mul(r->forward, (z) - retreat))))
    // Rear receiver, fluted chamber, heat sink and independently driven bolt.
    smoothTube(G(0, 0, .19), G(0, 0, .64), .109, .077, 40, grip);
    // Rubber shock mount, rounded receiver housing and brass breech lock.
    smoothTube(G(0, .021, .201), G(0, .021, .22), .091, .108, 40, leather);
    smoothTube(G(0, .021, .22), G(0, .021, .225), .108, .111, 40, edge);
    smoothTube(G(0, .021, .225), G(0, .021, .233), .111, .113, 40, grip);
    smoothTube(G(0, .021, .233), G(0, .021, .238), .113, .111, 40, chrome);
    smoothTube(G(0, .021, .238), G(0, .021, .287), .111, .108, 40, coat);
    smoothTube(G(0, .021, .287), G(0, .021, .304), .108, .107, 40, grip);
    smoothTube(G(0, .021, .304), G(0, .021, .311), .107, .099, 40, trim);
    // Recessed, flush vent inserts on the curved breech cover.
    for (int side = -1; side <= 1; side += 2) {
        for (int j = 0; j < 4; j++) {
            float theta = .28f + .162f * j;
            Vector3 old = {0};
            for (int i = 0; i < 2; i++) {
                float a = theta - .035f + i * .07f;
                float u = side * cosf(a), v = sinf(a);
                Vector3 x = G(.1118 * u, .021 + .1118 * v, .244);
                Vector3 y = G(.1097 * u, .021 + .1097 * v, .282);
                if (i) {
                    tri(old, x, y, leather);
                    tri(old, y,
                        G(.1097 * side * cosf(theta - .035f), .021 + .1097 * sinf(theta - .035f),
                          .282),
                        leather);
                } else {
                    smoothTube(x, y, .0011, .0011, 7, edge);
                    old = x;
                }
            }
        }
    }
    smoothTube(G(0, .019, .31), G(0, .019, .612), .097, .081, 40, edge);
    smoothTube(G(0, .034, .598), G(0, .034, .864), .065, .042, 32, chrome);
    for (int i = 0; i < 5; i++) {
        float z = .63 + .038 * i;
        smoothTube(G(0, .034, z), G(0, .034, z + .025), .081 - i * .004, .08 - i * .004, 26, grip);
        smoothTube(G(0, .034, z + .025), G(0, .034, z + .032), .069 - i * .004, .069 - i * .004, 24,
                   wire);
    }
    smoothTube(G(0, .034, .83), G(0, .034, .957), .06, .049, 32, leather);
    smoothTube(G(0, .034, .865), G(0, .034, .912), .061, .056, 32, coat);
    smoothTube(G(0, .034, .922), G(0, .034, .932), .056, .054, 32, wire);
    float slide = .055 * kick + .081 * twist;
    smoothTube(G(0, .057, .301 - slide), G(0, .057, .542 - slide), .077, .064, 32, grip);
    for (int k = -1; k <= 1; k += 2) {
        // Stepped side armor and carbon runners, outlined by the energized cell.
        smoothTube(G(k * .075, .048, .296), G(k * .066, .048, .607), .036, .021, 18, coat);
        smoothTube(G(k * .076, .077, .302), G(k * .065, .066, .61), .013, .009, 12, trim);
        smoothTube(G(k * .071, .087, .318), G(k * .068, .08, .499), .006, .005, 8, wire);
        smoothTube(G(k * .071, .087, .521), G(k * .068, .08, .549), .006, .005, 8, wire);
        for (int j = 0; j < 3; j++) {
            float z = .333f + .061f * j;
            smoothTube(G(k * .096, .051, z), G(k * .087, .074, z + .017), .009, .007, 8, chrome);
        }
        smoothTube(G(k * .031, .109, .408 - slide), G(k * .038, .156, .412 - slide), .014, .009, 12,
                   grip);
        smoothTube(G(k * .038, .156, .412 - slide), G(k * .037, .165, .412 - slide), .009, .007, 8,
                   lit(ROSE));
    }
    for (int i = 0; i < 6; i++) {
        float z = .329 + .026 * i - slide;
        smoothTube(G(-.042, .119, z), G(.042, .119, z), .011, .011, 12, leather);
        smoothTube(G(-.037, .127, z), G(.037, .127, z), .003, .003, 8, chrome);
    }
    smoothTube(G(0, .089, .738), G(0, .134, .738), .012, .006, 12, grip);
    smoothTube(G(0, .134, .738), G(0, .146, .738), .006, .005, 8, wire);
    // Curved sight hood with a recessed amber stripe and inset rear lens.
    Vector3 arch[13] = {0}, normals[13] = {0};
    rlBegin(RL_TRIANGLES);
    for (int j = 0; j <= 32; j++) {
        float a = j * PI / 32;
        Vector3 center = G(.041 * cosf(a), .135 + .036 * sinf(a), .456 - slide);
        Vector3 outward = unit(add(mul(r->right, .036 * cosf(a)), P(0, .041 * sinf(a), 0)));
        Vector3 prev = {0}, cursor = {0}, pn = {0}, cn = {0};
        for (int k = 0; k <= 12; k++) {
            float q = k * PI / 6;
            Vector3 n = add(mul(outward, cosf(q)), mul(r->forward, sinf(q)));
            Vector3 next = add(center, mul(n, .0074f));
            if (k && j) {
                Color mat = k == 11 ? trim : k < 7 ? edge : grip;
                rlColor4ub(mat.r, mat.g, mat.b, mat.a);
                smoothVertex(prev, pn);
                smoothVertex(arch[k], normals[k]);
                smoothVertex(cursor, cn);
                smoothVertex(cursor, cn);
                smoothVertex(arch[k], normals[k]);
                smoothVertex(next, n);
            }
            prev = arch[k];
            pn = normals[k];
            cursor = next;
            cn = n;
            arch[k] = next;
            normals[k] = n;
        }
    }
    rlTexCoord2f(0, 0);
    rlEnd();
    smoothTube(G(0, .136, .718), G(0, .136, .732), .007, .006, 16, trim);
    smoothOrb(G(0, .136, .714), .0056, 6, 12, wire);
    // Split heat shield, captive screws and charge ticks on the rear casing.
    for (int k = -1; k <= 1; k += 2) {
        Vector3 post = G(k * .017, .13, .227);
        smoothTube(post, G(k * .017, .13, .296), .009, .009, 16, leather);
        smoothOrb(post, .00897, 7, 15, leather);
        smoothTube(G(k * .017, .13, .217), G(k * .017, .13, .22), .0045, .005, 10, edge);
        smoothTube(G(k * .017, .138, .23), G(k * .017, .138, .295), .003, .003, 8, edge);

        smoothTube(G(k * .082, .085, .232), G(k * .082, .085, .298), .008, .008, 8, grip);
    }
    for (int i = 0; i < 4; i++) {
        float z = .245f + .012 * i;
        smoothTube(G(-.012, .134, z), G(.012, .134, z), .003, .003, 8,
                   r->cool > 2 * i + 1 ? leather : wire);
    }
    smoothTube(G(.138, -.181, .089), G(.068, -.094, .351), .086, .059, 40, leather);
    smoothTube(G(.112, -.142, .203), G(.073, -.103, .31), .087, .078, 40, coat);
    // The near wrist twists up to project the barrier. The free fingers
    // straighten and fan away from the barrel before the palm turns out.
    Vector3 sleeve = G(-.49, -.157, .207);
    Vector3 wrist = G(-.226 - .117 * guard, -.083 + .117 * guard, .493 - .049 * guard);
    Vector3 palm = G(-.147 - .184 * guard, -.038 + .157 * guard, .559 - .052 * guard);
    smoothTube(sleeve, wrist, .108, .074, 40, leather);
    smoothTube(Vector3Lerp(sleeve, wrist, .19), Vector3Lerp(sleeve, wrist, .68), .112, .095, 40,
               coat);
    for (int k = 0; k < 4; k++) {
        float f = .65 + .078 * k;
        smoothTube(Vector3Lerp(sleeve, wrist, f), Vector3Lerp(sleeve, wrist, f + .058),
                   .096 - .005 * k, .096 - .005 * k, 34, k == 2 ? wire : edge);
    }
    smoothTube(wrist, palm, .087, .069, 40, leather);
    smoothOrb(palm, .067, 10, 20, leather);
    Vector3 panel = add(Vector3Lerp(wrist, palm, .45f), P(0, .055f, 0));
    Vector3 normal = unit(Vector3Lerp(P(0, 1, 0), mul(r->forward, -1), guard * .86f));
    Vector3 dial = add(panel, mul(normal, .055f));
    smoothTube(panel, add(panel, mul(normal, .007)), .054, .057, 36, leather);
    smoothTube(add(panel, mul(normal, .007)), add(panel, mul(normal, .012)), .057, .055, 36, trim);
    smoothTube(add(panel, mul(normal, .012)), add(panel, mul(normal, .037)), .055, .052, 36, grip);
    smoothTube(add(panel, mul(normal, .037)), add(panel, mul(normal, .042)), .052, .048, 36,
               chrome);
    smoothTube(add(panel, mul(normal, .042)), dial, .047, .044, 32, grip);
    smoothTube(dial, add(dial, mul(normal, .004)), .031, .031, 18, wire);
    smoothTube(add(dial, mul(normal, .005)), add(dial, mul(normal, .007)), .021, .021, 18, leather);
    smoothTube(add(dial, mul(normal, .008)), add(dial, mul(normal, .009)), .01, .01, 8, wire);
    // Index studs and a mechanical hand on the barrier charge display.
    Vector3 crossDial = unit(Vector3CrossProduct(normal, r->right));
    for (int j = 0; j < 12; j++) {
        float a = j * PI / 6;
        Vector3 radial = add(mul(r->right, cosf(a)), mul(crossDial, sinf(a)));
        Vector3 stud = add(dial, mul(radial, .038f));
        smoothTube(stud, add(stud, mul(normal, .002)), .0027, .0025, 8, j % 3 ? edge : trim);
    }
    Vector3 pin = add(dial, mul(normal, .01));
    float angle = PI * (1.5f - 2 * r->cell / 180.f);
    Vector3 needle = add(mul(r->right, cosf(angle)), mul(crossDial, sinf(angle)));
    smoothTube(pin, add(pin, mul(needle, .025)), .0024, .0015, 8, lit(MILK));
    smoothOrb(pin, .0058, 6, 12, trim);
    for (int i = 0; i < 4; i++) {
        float f = i - 1.5f;
        Vector3 a = add(palm, add(P(0, .024, 0), add(mul(r->right, .024 * guard * f),
                                                     mul(r->forward, .031 * f * (1 - guard)))));
        Vector3 b = add(a, add(P(0, .059 - .007 * f * f, 0),
                               mul(r->right, .039 * (1 - guard) + .018 * guard * f)));
        Vector3 c = add(b, add(mul(r->right, .061 * (1 - guard) + guard * f * .016),
                               P(0, .062 * guard - .013 * f * f, 0)));
        if (!i)
            c.y -= guard * .026;
        smoothTube(a, b, .021, .018, 18, grip);
        smoothOrb(b, .02, 7, 14, leather);
        // Offset titanium knuckle shield and two flex seams.
        Vector3 shell = add(b, mul(normal, .011));
        smoothOrb(shell, .0155, 7, 15, i == 3 ? coat : edge);
        smoothTube(add(shell, mul(normal, .013)), add(shell, mul(normal, .016)), .007, .006, 12,
                   leather);
        smoothTube(add(shell, mul(normal, .016)), add(shell, mul(normal, .017)), .0038, .0033, 8,
                   chrome);
        smoothTube(Vector3Lerp(b, c, .12f), Vector3Lerp(b, c, .2f), .0198, .0194, 14, grip);
        smoothTube(Vector3Lerp(b, c, .78f), Vector3Lerp(b, c, .86f), .0176, .0172, 14, edge);
        smoothTube(Vector3Lerp(a, b, .14), Vector3Lerp(a, b, .72), .021, .022, 18, edge);
        smoothTube(b, c, .019, .015, 12, leather);
        smoothTube(Vector3Lerp(b, c, .32f), Vector3Lerp(b, c, .74f), .019, .018, 12,
                   i == 3 ? coat : grip);
        smoothOrb(c, .015, 7, 14, grip);
    }
    Vector3 knuckle = G(-.124 - .12 * guard, .028 + .119 * guard, .507);
    Vector3 thumb = G(-.106 - .115 * guard, .054 + .129 * guard, .498);
    smoothTube(palm, knuckle, .034, .024, 18, leather);
    smoothOrb(knuckle, .026, 8, 16, edge);
    smoothTube(knuckle, thumb, .024, .019, 18, leather);
    smoothOrb(thumb, .018, 8, 16, grip);
    if (guard > .08) {
        Vector3 center = G(-.26, .125, .64);
        for (int i = 0; i < 16; i++) {
            float a = i * PI / 8 + t, b = a + .36f;
            float r = guard * .23f;
            Vector3 first = add(center, add(mul(raid.right, r * cosf(a)), P(0, r * sinf(a), 0)));
            Vector3 last = add(center, add(mul(raid.right, r * cosf(b)), P(0, r * sinf(b), 0)));
            smoothTube(first, last, .004, .002, 8, lit(SEA));
        }
    }
    if (r->fire) {
        Vector3 muzzle = G(0, .034, .959);
        Color spark = lit(r->flash ? SUN : SEA);
        smoothTube(muzzle, r->impact, .008 * spring, .002, 12, spark);
        smoothOrb(muzzle, .067 * spring, 7, 9, lit(MILK));
        for (int i = 0; i < 8; i++) {
            float a = i * 2.39 + t;
            float k = (.054 + .076 * yardHash(i + r->clock)) * spring;
            Vector3 v =
                add(mul(r->right, cosf(a) * k), add(P(0, sinf(a) * k, 0), mul(r->forward, .17)));
            smoothTube(muzzle, add(muzzle, v), .017, .001, 12, spark);
        }
    }
#undef G
}
