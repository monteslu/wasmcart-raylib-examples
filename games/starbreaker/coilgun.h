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
    fuselage(G(0, 0, .19), G(0, 0, .64), .109, .077, grip);
    fuselage(G(0, .021, .225), G(0, .021, .309), .109, .107, coat);
    fuselage(G(0, .019, .31), G(0, .019, .612), .097, .081, edge);
    fuselage(G(0, .034, .598), G(0, .034, .864), .065, .042, chrome);
    for (int i = 0; i < 5; i++) {
        float z = .63 + .038 * i;
        fuselage(G(0, .034, z), G(0, .034, z + .025), .081 - i * .004, .08 - i * .004, grip);
        fuselage(G(0, .034, z + .025), G(0, .034, z + .032), .069 - i * .004, .069 - i * .004,
                 wire);
    }
    fuselage(G(0, .034, .83), G(0, .034, .957), .06, .049, leather);
    fuselage(G(0, .034, .865), G(0, .034, .912), .061, .056, coat);
    fuselage(G(0, .034, .922), G(0, .034, .932), .056, .054, wire);
    float slide = .055 * kick + .081 * twist;
    fuselage(G(0, .057, .301 - slide), G(0, .057, .542 - slide), .077, .064, grip);
    for (int k = -1; k <= 1; k += 2) {
        // Stepped side armor and carbon runners, outlined by the energized cell.
        fuselage(G(k * .075, .048, .296), G(k * .066, .048, .607), .036, .021, coat);
        fuselage(G(k * .076, .077, .302), G(k * .065, .066, .61), .013, .009, trim);
        fuselage(G(k * .071, .087, .318), G(k * .068, .08, .499), .006, .005, wire);
        fuselage(G(k * .071, .087, .521), G(k * .068, .08, .549), .006, .005, wire);
        for (int j = 0; j < 3; j++) {
            float z = .333f + .061f * j;
            fuselage(G(k * .096, .051, z), G(k * .087, .074, z + .017), .009, .007, chrome);
        }
        fuselage(G(k * .031, .109, .408 - slide), G(k * .038, .156, .412 - slide), .014, .009,
                 grip);
        fuselage(G(k * .038, .156, .412 - slide), G(k * .037, .165, .412 - slide), .009, .007,
                 lit(ROSE));
    }
    for (int i = 0; i < 6; i++) {
        float z = .329 + .026 * i - slide;
        fuselage(G(-.042, .119, z), G(.042, .119, z), .011, .011, leather);
        fuselage(G(-.037, .127, z), G(.037, .127, z), .003, .003, chrome);
    }
    fuselage(G(0, .089, .738), G(0, .134, .738), .012, .006, grip);
    fuselage(G(0, .134, .738), G(0, .146, .738), .006, .005, wire);
    // Split heat shield, captive screws and charge ticks on the rear casing.
    for (int k = -1; k <= 1; k += 2) {
        fuselage(G(k * .017, .129, .227), G(k * .017, .129, .296), .009, .009, leather);
        fuselage(G(k * .017, .138, .23), G(k * .017, .138, .295), .003, .003, edge);
        fuselage(G(k * .064, .111, .274), G(k * .07, .103, .276), .009, .009, leather);
        fuselage(G(k * .06, .114, .274), G(k * .065, .111, .275), .005, .005, chrome);
        fuselage(G(k * .082, .085, .232), G(k * .082, .085, .298), .008, .008, grip);
    }
    for (int i = 0; i < 4; i++) {
        float z = .245f + .012 * i;
        fuselage(G(-.012, .134, z), G(.012, .134, z), .003, .003,
                 r->cool > 2 * i + 1 ? leather : wire);
    }
    fuselage(G(.138, -.181, .089), G(.068, -.094, .351), .086, .059, leather);
    fuselage(G(.112, -.142, .203), G(.073, -.103, .31), .087, .078, coat);
    // The near wrist twists up to project the barrier. The free fingers
    // straighten and fan away from the barrel before the palm turns out.
    Vector3 sleeve = G(-.49, -.157, .207);
    Vector3 wrist = G(-.226 - .117 * guard, -.083 + .117 * guard, .493 - .049 * guard);
    Vector3 palm = G(-.147 - .184 * guard, -.038 + .157 * guard, .559 - .052 * guard);
    fuselage(sleeve, wrist, .108, .074, leather);
    fuselage(Vector3Lerp(sleeve, wrist, .19), Vector3Lerp(sleeve, wrist, .68), .112, .095, coat);
    for (int k = 0; k < 4; k++) {
        float f = .65 + .078 * k;
        fuselage(Vector3Lerp(sleeve, wrist, f), Vector3Lerp(sleeve, wrist, f + .058),
                 .096 - .005 * k, .096 - .005 * k, k == 2 ? wire : edge);
    }
    fuselage(wrist, palm, .087, .069, leather);
    DrawSphereEx(palm, .067, 6, 10, leather);
    Vector3 panel = add(Vector3Lerp(wrist, palm, .45f), P(0, .055f, 0));
    Vector3 normal = unit(Vector3Lerp(P(0, 1, 0), mul(r->forward, -1), guard * .86f));
    Vector3 dial = add(panel, mul(normal, .055f));
    fuselage(panel, add(panel, mul(normal, .041f)), .055, .048, edge);
    fuselage(add(panel, mul(normal, .042)), dial, .047, .044, grip);
    fuselage(dial, add(dial, mul(normal, .004)), .031, .031, wire);
    fuselage(add(dial, mul(normal, .005)), add(dial, mul(normal, .007)), .021, .021, leather);
    fuselage(add(dial, mul(normal, .008)), add(dial, mul(normal, .009)), .01, .01, wire);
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
        fuselage(a, b, .021, .018, grip);
        DrawSphereEx(b, .02, 4, 7, leather);
        fuselage(Vector3Lerp(a, b, .14), Vector3Lerp(a, b, .72), .021, .022, edge);
        fuselage(b, c, .019, .015, leather);
        fuselage(Vector3Lerp(b, c, .32f), Vector3Lerp(b, c, .74f), .019, .018,
                 i == 3 ? coat : grip);
        DrawSphereEx(c, .015, 4, 7, grip);
    }
    Vector3 knuckle = G(-.124 - .12 * guard, .028 + .119 * guard, .507);
    Vector3 thumb = G(-.106 - .115 * guard, .054 + .129 * guard, .498);
    fuselage(palm, knuckle, .034, .024, leather);
    DrawSphereEx(knuckle, .026, 5, 7, edge);
    fuselage(knuckle, thumb, .024, .019, leather);
    DrawSphereEx(thumb, .018, 5, 7, grip);
    if (guard > .08) {
        Vector3 center = G(-.26, .125, .64);
        for (int i = 0; i < 16; i++) {
            float a = i * PI / 8 + t, b = a + .36f;
            float r = guard * .23f;
            Vector3 first = add(center, add(mul(raid.right, r * cosf(a)), P(0, r * sinf(a), 0)));
            Vector3 last = add(center, add(mul(raid.right, r * cosf(b)), P(0, r * sinf(b), 0)));
            fuselage(first, last, .004, .002, lit(SEA));
        }
    }
    if (r->fire) {
        Vector3 muzzle = G(0, .034, .959);
        Color spark = lit(r->flash ? SUN : SEA);
        fuselage(muzzle, r->impact, .008 * spring, .002, spark);
        DrawSphereEx(muzzle, .067 * spring, 7, 9, lit(MILK));
        for (int i = 0; i < 8; i++) {
            float a = i * 2.39 + t;
            float k = (.054 + .076 * yardHash(i + r->clock)) * spring;
            Vector3 v =
                add(mul(r->right, cosf(a) * k), add(P(0, sinf(a) * k, 0), mul(r->forward, .17)));
            fuselage(muzzle, add(muzzle, v), .017, .001, spark);
        }
    }
#undef G
}
