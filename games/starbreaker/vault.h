static void deckBox(float x, float y, float z, float w, float h, float d, Color c) {
    DrawCube(P(x, y, z), w, h, d, c);
}
static void gallery(float t) {
    Color steel = C(59647a), bone = C(c3d1d6), black = C(16263a), ember = C(ff7531);
    deckBox(0, -.2, -22, 14, .4, 54, C(384453));
    deckBox(0, 6.4, -22, 14, .4, 54, black);
    deckBox(0, 3, 4.5, 14, 6.4, .3, steel);
    deckBox(0, 3, -47, 14, 6.4, .3, steel);
    for (int side = -1; side <= 1; side += 2) {
        deckBox(side * 7.2, 3, -22, .4, 6.4, 54, steel);
        for (int k = 0; k < 3; k++) {
            float z = -5 - 16 * k;
            if (fabsf(z - raid.p.z) > 24)
                continue;
            Color light = lit((side > 0) ^ (k == 1) ? ember : SEA);
            deckBox(side * 6.96, 2.8, z, .14, 3, 12, black);
            for (int j = 0; j < 3; j++) {
                float x = side * (5.33f + j * .46f), y = 5.73f - j * .23f;
                fuselage(P(x, y, z + 8), P(x, y, z - 8), .18, .18, j == k ? ember : steel);
            }
            deckBox(side * 4.5, 5.93, z, .41, .4, 13, bone);
            deckBox(side * 4.49, 5.7, z, .23, .082, 12, light);
            deckBox(side * 6.84, .53, z, .16, .09, 14, light);
            for (int j = 0; j < 5; j++) {
                float f = yardHash(91 * k + 18 * j + side + 3), b = z - 5 + j * 2.57f;
                float x = 6.76f * side;
                if (k == 0 && side > 0) {
                    deckBox(x, 2.73, b, .41, 3.52, 2.53, (Color){40, 88, 132, 104});
                    deckBox(x - side * .26, 2.73, b + 1.27, .19, 3.49, .11, bone);
                    deckBox(x - side * .25, 1.01, b, .23, .15, 2.63, bone);
                    deckBox(x - side * .25, 4.44, b, .23, .13, 2.63, black);
                } else if (k == 0) {
                    deckBox(x, 2.73, b, .41, 2.22, 1.94, steel);
                    deckBox(x - side * .23, 2.73, b, .14, 1.98, 1.69, black);
                    deckBox(x - side * .34, 3.47, b, .04, .08, .2 + f * 1.3, light);
                    for (int h = 0; h < 4; h++) {
                        float f2 = yardHash(j * 71 + side * 17 + h + 16);
                        deckBox(x - side * .34, 1.98 + .22 * h, b + f2 - .5, .05, .049,
                                .16 + .7 * f2, h == 2 ? light : bone);
                    }
                    if (j == 1 || j == 3)
                        deckBox(x - side * .48, .75, b, .79, 1.46, 1.96, steel);
                } else if (k == 1) {
                    fuselage(P(x, 0, b), P(x, 5, b), .61, .38, j == 2 ? ember : steel);
                    for (int s = 0; s < 4; s++) {
                        float y = s == 0 ? .3 : s == 1 ? 1 : s == 2 ? 3.8 : 4.5;
                        float r = .7 - .16 * y / 5;
                        fuselage(P(x, y, b), P(x, y + .17, b), r, r, black);
                    }
                    fuselage(P(x, 1.2, b), P(x, 1.5 + f, b), .62, .58, light);
                } else {
                    fuselage(P(x, 0, b), P(x - side * 1.79, 6, b - 2), .4, .25, bone);
                    fuselage(P(x - side * .4, 0, b), P(x - side * 2.19, 6, b - 2), .087, .092,
                             light);
                }
            }
        }
    }
    for (int k = 0; k < 2; k++) {
        float z = doors[k];
        bool locked = raid.deck <= k;
        for (int side = -1; side <= 1; side += 2) {
            deckBox(side * 5, 3, z, 4.4, 6, .86, black);
            deckBox(side * 3.25, 2.4, z, .9, 5, 1.21, steel);
            deckBox(side * 2.79, 2.3, z, .12, 4.6, 1.29, lit(locked ? ROSE : SEA));
            if (locked) {
                deckBox(side * 1.4, 2.3, z, 2.78, 4.6, .71, steel);
                deckBox(side * 1.4, 2.1, z, 2.76, .34, .8, ember);
                fuselage(P(side * .24, k ? 4.25 : 2.86, z + .46),
                         P(side * 2.26, k ? 2.86 : 4.25, z + .46), .12, .12, lit(ROSE));
            }
        }
        if (!k) {
            for (int j = 0; j < 3; j++) {
                deckBox(-4.31, 1.46 + j * .51, z + .59, 1.44, .31, .37, j == 1 ? ember : black);
                deckBox(4.82, .41 + j * .79, z + .59, 2.41, .29, .38, steel);
            }
        } else {
            for (int s = -1; s < 2; s += 2) {
                fuselage(P(s * 5.96, 0, z + .61), P(s * 4.76, 6, z + .61), .43, .29, ember);
                fuselage(P(s * 5.3, 0, z + .61), P(s * 4.1, 6, z + .61), .21, .14, bone);
            }
        }
        deckBox(0, 5.36, z, 8, 1.51, 1.4, steel);
        deckBox(0, 5.43, z + .76, 4.82, .38, .2, black);
        for (int j = 0; j <= k; j++)
            deckBox(j * .37 - .19 * k, 5.43, z + .881, .17, .28, .04, lit(MILK));
        deckBox(0, 4.8, z, 5.12, .13, 1.5, lit(locked ? ROSE : SEA));
    }
    Vector3 heart = emplacements[6];
    for (int j = 0; j < 8; j++) {
        float a = j * PI * .25 + t * .19;
        Vector3 p = add(heart, P(2.41 * cosf(a), 2.41 * sinf(a), -.3));
        Vector3 q = add(heart, P(2.41 * cosf(a + .63), 2.41 * sinf(a + .63), -.3));
        fuselage(p, q, .26, .26, black);
        fuselage(add(p, P(0, 0, .23)), add(q, P(0, 0, .23)), .052, .052,
                 lit(raid.deck == 3 ? ember : SEA));
    }
    for (int j = 0; j < 12; j++) {
        float a = j * PI / 6 + t * .36f;
        Vector3 p = add(heart, P(2.58 * cosf(a), 0, 2.58 * sinf(a)));
        fuselage(add(p, P(0, -1.6, 0)), add(p, P(0, -.96, 0)), .34, .23, steel);
        fuselage(add(p, P(0, 1.36, 0)), add(p, P(0, 4.7, 0)), .18, .34, bone);
        fuselage(add(p, P(0, 1.05, 0)), add(p, P(0, 1.65, 0)), .11, .18, lit(SEA));
    }
    fuselage(add(heart, P(0, -1.6, 0)), add(heart, P(0, 4.7, 0)), .58, .71, lit(MILK));
    DrawSphereEx(heart, 1.51 + raid.boom * .064f, 24, 32, (Color){255, 255, 255, 190});
    for (int i = 0; i < 6; i++) {
        Warden w = raid.guardBot[i];
        if (Vector3Distance(raid.p, w.p) > 24)
            continue;
        Vector3 p = w.p;
        fuselage(P(p.x, 0, p.z), P(p.x, .24, p.z), .86, .68, black);
        if (!w.hp)
            continue;
        p.y += .11 * sinf(3 * t + i);
        Color armor = w.flash ? lit(C(ffc587)) : i < 2 ? C(c9583d) : i < 4 ? C(f7b132) : C(996c96);
        Vector3 dir = unit(sub(raid.p, w.p)), l = P(-dir.z, 0, dir.x);
        DrawSphereEx(p, .78, 18, 24, armor);
        fuselage(add(p, mul(dir, .39)), add(p, mul(dir, .59)), .72, .62, black);
        fuselage(add(p, mul(dir, .58)), add(p, mul(dir, .65)), .64, .54, bone);
        fuselage(add(p, mul(dir, .65)), add(p, mul(dir, .69)), .54, .51, lit(ROSE));
        Vector3 lens = add(p, mul(dir, .65));
        DrawSphereEx(lens, .43, 9, 12, black);
        DrawSphereEx(add(lens, mul(dir, .24)), .27, 8, 12, lit(w.delay < 28 ? MILK : ROSE));
        DrawSphereEx(add(lens, mul(dir, .44)), .128, 10, 16, black);
        DrawSphereEx(add(lens, mul(dir, .54)), .071, 8, 12, lit(MILK));
        for (int side = -1; side <= 1; side += 2) {
            Vector3 root = add(p, mul(l, side * .49));
            Vector3 tip =
                add(add(root, P(0, .88 + .13 * i, 0)), mul(l, side * (.14 + .28 * (i % 2))));
            fuselage(root, tip, .21, .069, black);
            fuselage(tip, add(tip, P(0, .135, 0)), .07, .049, lit(ROSE));
            Vector3 b = add(p, mul(l, .89 * side));
            fuselage(add(b, P(0, -.6, 0)), add(b, P(0, .56, 0)), .21, .41, armor);
            fuselage(b, add(b, mul(dir, 1.15)), .2, .136, black);
            fuselage(add(b, mul(dir, .52)), add(b, mul(dir, .84)), .21, .17, bone);
            fuselage(add(b, mul(dir, 1.145)), add(b, mul(dir, 1.17)), .082, .082,
                     lit(w.delay < 28 ? MILK : ROSE));
            if (i >= 2)
                fuselage(add(b, P(0, .41, 0)), add(add(b, P(0, .39, 0)), mul(l, side * .56)), .32,
                         .08, armor);
            fuselage(add(b, mul(dir, .91)), add(b, mul(dir, 1.06)), .17, .16, lit(ROSE));
            fuselage(add(b, P(0, -.6, 0)), add(b, P(0, -1.16, 0)), .135, .001, lit(SEA));
        }
    }
}
static void vault(void) {
    Boarding *r = &raid;
    float t = r->clock / 60.f;
    Vector3 eye = add(r->p, P(0, .036 * sinf(r->walk) + .011 * cosf(t * 3), 0));
    Camera3D cam = {eye, add(eye, r->forward), P(0, 1, 0), 69, CAMERA_PERSPECTIVE};
    static Shader sh;
    if (!sh.id)
        sh = LoadShader("alloy.vs", "deck.fs");
    Vector4 power = {t, r->fire * .13f, r->deck == 3, Clamp((r->boom - 42) * .03f, 0, 1)};
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &eye, SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "power"), &power, SHADER_UNIFORM_VEC4);
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(sh);
    gallery(t);
    for (int j = 0; j < 32; j++) {
        Mote b = r->plasma[j];
        if (!b.life)
            continue;
        fuselage(b.p, sub(b.p, mul(b.v, 4)), .12, .02, lit(ROSE));
        DrawSphereEx(b.p, .109, 8, 12, lit(MILK));
    }
    for (int i = 0; i < 7; i++) {
        Warden w = r->guardBot[i];
        if (!w.blast)
            continue;
        float f = Clamp((53 - w.blast + r->boom) * .019f, 0, 1);
        if (f < 1)
            DrawSphereEx(w.p, .96 * sinf(f * PI), 12, 16, (Color){255, 97, 22, 169});
        for (int j = 0; j < 47; j++) {
            Vector3 d =
                P(yardHash(8 * j) - .5, yardHash(41 * j) - .29 - f * .46, yardHash(7 * j) - .5);
            Vector3 p = add(w.p, mul(d, f * 6));
            fuselage(p, add(p, mul(d, .59)), .048, .008, lit(j % 3 ? SUN : ROSE));
        }
    }
    if (r->flash && r->target >= 0)
        DrawSphereEx(r->impact, .88f * r->flash / 18.f, 12, 16, (Color){255, 97, 22, 169});
    // Camera-relative gauntlets and breech, with a spring-loaded upper slide.
    float recoil = r->fire * .008f;
    Vector3 base = add(eye, add(mul(r->right, .176 + .012 * cosf(r->walk * .5)),
                                P(0, -.194 + .011 * sinf(r->walk) + recoil * .3, 0)));
#define G(x, y, z) add(base, add(mul(r->right, x), add(P(0, y, 0), mul(r->forward, (z) - recoil))))
    Color grip = C(233145), alloy = C(bbcbe1), amber = C(ff9231);
    fuselage(G(-.49, -.21, .2), G(-.14, -.07, .54), .092, .074, amber);
    fuselage(G(.13, -.13, .1), G(.022, -.09, .32), .095, .081, grip);
    for (int j = 0; j < 4; j++) {
        Vector3 p = G(-.131 + j * .006, -.071, .45 + j * .047);
        fuselage(p, add(p, P(0, .092, 0)), .023, .018, grip);
        fuselage(add(p, P(0, .047, 0)), add(p, P(0, .072, 0)), .023, .023, alloy);
    }
    fuselage(G(-.23, -.109, .45), G(-.163, -.083, .517), .101, .098, grip);
    fuselage(G(-.21, -.101, .475), G(-.203, -.099, .48), .103, .101, lit(SEA));
    fuselage(G(-.141, -.049, .51), G(-.081, .051, .59), .053, .032, grip);
    fuselage(G(0, 0, .22), G(0, 0, .78), .103, .062, grip);
    fuselage(G(0, .024, .28), G(0, .024, .65), .09, .063, amber);
    fuselage(G(0, .012, .66), G(-.024, .037, .95), .064, .038, alloy);
    for (int j = 0; j < 6; j++) {
        float z = .47 + .038 * j;
        fuselage(G(0, .025, z), G(0, .025, z + .019), .084, .082, grip);
    }
    fuselage(G(0, .104, .33), G(0, .094, .59), .026, .022, grip);
    for (int s = -1; s <= 1; s += 2) {
        fuselage(G(s * .073, .049, .294), G(s * .073, .049, .64), .022, .016, grip);
        fuselage(G(s * .073, .055, .313), G(s * .073, .055, .47), .014, .015,
                 lit(r->guard ? SUN : SEA));
        fuselage(G(s * .038, .091, .436), G(s * .038, .143, .436), .012, .009, grip);
        fuselage(G(s * .038, .142, .436), G(s * .038, .155, .436), .009, .008, lit(ROSE));
    }
    for (int j = 0; j < 6; j++) {
        float z = .332 + .024 * j;
        fuselage(G(-.038, .103, z), G(.038, .103, z), .008, .008, alloy);
    }
    fuselage(G(0, .09, .696), G(0, .124, .696), .012, .007, lit(SEA));
    fuselage(G(0, .021, .225), G(0, .021, .238), .048, .048, lit(SEA));
    if (r->fire) {
        fuselage(G(-.024, .037, .95), r->impact, .017, .006, lit(SEA));
        DrawSphereEx(G(-.024, .037, .95), .069, 8, 10, lit(MILK));
    }
#undef G
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (r->fire)
        glow(453, 277, 63, SEA);
    if (r->guard || r->wound > 30)
        DrawRectangleLinesEx((Rectangle){1, 1, 798, 448}, 6, r->guard ? SEA : ROSE);
    if (hideHud())
        return;
    // The next lock sits beyond the bulkhead. If facing away from it,
    // point back to the door first to avoid leading the player into a wall.
    if (!r->boom) {
        int lane = r->deck > 0 && r->p.z > doors[0] ? 0 : r->deck > 1 && r->p.z > doors[1] ? 1 : -1;
        int first = r->deck * 2;
        int last = first < 6 && lane < 0 ? first + 1 : first;
        for (int i = first; i <= last; i++) {
            if (!r->guardBot[i].hp && lane < 0)
                continue;
            Vector3 goal = lane >= 0 ? P(0, 1.6, doors[lane]) : r->guardBot[i].p;
            Vector3 d = unit(sub(goal, r->p));
            if (dot3(d, r->forward) > .66f)
                continue;
            float sign = dot3(d, r->right) < 0 ? -1 : 1;
            Vector2 p = V(400 + sign * 352, 213 + 24 * (i - first));
            Color marker = lane >= 0 ? SEA : ROSE;
            line(p, V(p.x - sign * 10, p.y - 7), 3, marker);
            line(p, V(p.x - sign * 10, p.y + 7), 3, marker);
        }
    }
    Color c = r->target >= 0 ? SUN : MILK;
    DrawRing(V(400, 225), 9, 11, 0, 360, 32, c);
    DrawCircle(400, 225, 2, c);
    pill(203, 12, 394, 37, Fade(INK, .86));
    text(r->boom        ? "CORE BREACHED"
         : r->deck == 3 ? "DESTROY THE CORE"
                        : TextFormat("DECK %d   /   BREAK SENTRIES", r->deck + 1),
         400, 22, 16, MILK);
    pill(12, 12, 166, 38, Fade(INK, .86));
    text("SUIT", 43, 22, 15, MILK);
    for (int i = 0; i < r->suit; i++)
        DrawRectangle(72 + i * 10, 24, 8, 13, SEA);
    pill(40, 393, 720, 41, Fade(INK, .88));
    wcHint(171, 414, 22, WC_SOUTH, "", "Rifle");
    wcHint(387, 414, 22, WC_EAST, "", r->cell ? "Charging" : "Barrier");
    wcHint(614, 414, 22, WC_WEST, "", r->bomb ? "Loading" : "Grenade");
    if (r->cell)
        DrawRectangle(331, 428, 111 * (180 - r->cell) / 180, 2, SEA);
    if (r->bomb)
        DrawRectangle(557, 428, 111 * (168 - r->bomb) / 168, 2, SUN);
    if (r->clock < 175)
        pill(97, 359, 606, 26, Fade(INK, .8));
    if (r->clock < 175)
        text("UP / DOWN   WALK        LEFT / RIGHT   TURN        SHOULDERS   STRAFE", 400, 365, 13,
             MILK);
    if (r->deck == 3)
        DrawRectangle(276, 51, r->guardBot[6].hp * 8, 5, ROSE);
}
