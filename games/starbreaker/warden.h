// The sentries are hard-wired to the decks. The live, articulated mantis
// skeleton moves around a fixed hit target at eye height.
static void wardenModel(int i, float t) {
    Warden w = raid.guardBot[i];
    if (Vector3Distance(raid.p, w.p) > 24)
        return;
    int species = i / 2;
    Color carbon = C(141929), edge = C(748693), joint = C(8b3d23);
    Vector3 anchor = P(w.p.x, 0, w.p.z);
    fuselage(anchor, add(anchor, P(0, .15, 0)), .89, .77, carbon);
    fuselage(add(anchor, P(0, .16, 0)), add(anchor, P(0, .22, 0)), .68, .65,
             w.hp ? lit(C(c82919)) : edge);
    if (!w.hp) {
        for (int k = 0; k < 6; k++) {
            float a = 2.39f * k + i;
            Vector3 chunk = add(anchor, P(.81 * cosf(a), .11, .81 * sinf(a)));
            fuselage(chunk, add(chunk, P(.37 * sinf(a), .13, .26 * cosf(a))), .15, .024, carbon);
        }
        return;
    }
    float f = Clamp((32 - w.delay) / 32.f, 0, 1);
    float bob = .093f * sinf(t * 3 + i) - w.flash * .041f;
    Vector3 p = add(w.p, P(0, bob, 0));
    Vector3 dir = unit(sub(raid.p, w.p)), l = P(-dir.z, 0, dir.x);
#define W(x, y, z) add(p, add(mul(l, (x)), add(P(0, y, 0), mul(dir, (z)))))
    Color shell = (Color[]){C(b52c20), C(e19724), C(7041ba)}[species];
    Color glow = lit(ColorLerp(C(ff2411), MILK, f));
    if (w.flash)
        shell = ColorLerp(shell, C(fff0bc), w.flash * .165f);
    Vector3 spine = add(anchor, P(0, .62, 0));
    fuselage(anchor, spine, .31, .21, edge);
    fuselage(spine, p, .24, .43, carbon);
    DrawSphereEx(p, .69, 11, 17, carbon);
    for (int side = -1; side <= 1; side += 2) {
        float phase = side * .11f * cosf(t * 3 + i);
        for (int j = 0; j < 2 + species; j++) {
            float s = j * .21f;
            Vector3 root = W(.31 * side, .42 - s * .8, -.37 + s);
            Vector3 tip =
                W((1.2 + .33 * species - .17 * j) * side, .92 - s * 2 + phase, -.82 - .21 * j);
            Vector3 fin = W((.68 + .11 * species) * side, .31 - s * 1.5, -.33);
            tri(root, tip, fin, ColorLerp(shell, edge, .22f * j));
            fuselage(root, tip, .097, .014, j ? carbon : shell);
            fuselage(fin, tip, .042, .001, j ? edge : glow);
        }
        for (int j = 0; j < 3; j++) {
            float a = j * .91f - 1.02f;
            float spread = 1.05f + .32f * cosf(a) + .09f * sinf(t * 4 + i + j);
            Vector3 root = W(.39 * side, -.26 + j * .06, a * .39);
            Vector3 knee = W(spread * side, -.43 + .33 * cosf(a) + phase, a * .97);
            Vector3 point = W((spread + .28) * side, -p.y + .03, a * 1.32);
            fuselage(root, knee, .135, .079, carbon);
            fuselage(Vector3Lerp(root, knee, .24), Vector3Lerp(root, knee, .79), .153, .122, shell);
            DrawSphereEx(knee, .126, 4, 7, edge);
            fuselage(knee, point, .118, .017, carbon);
            fuselage(knee, Vector3Lerp(knee, point, .31), .139, .082, shell);
            fuselage(add(knee, mul(dir, .08)), Vector3Lerp(knee, point, .69), .027, .008, glow);
        }
        Vector3 hinge = W(.52 * side, .17, .27);
        Vector3 hook = W((.9 + phase) * side, -.36, .63);
        Vector3 fang = W((.32 + .31 * f) * side, -.51 + phase, .92);
        fuselage(hinge, hook, .187, .147, shell);
        DrawSphereEx(hook, .129, 5, 8, joint);
        fuselage(hook, fang, .137, .004, edge);
        for (int j = 1; j < 4; j++) {
            Vector3 tooth = Vector3Lerp(hook, fang, .21f * j);
            fuselage(tooth, add(tooth, P(0, .17, 0)), .047, .002, carbon);
        }
        Vector3 head = W(.26 * side, .43, .13);
        Vector3 bend = W((.38 + .23 * species) * side, 1.04 + phase, .16);
        Vector3 end = W((.82 + .19 * species) * side, 1.42 + phase, .63);
        fuselage(head, bend, .129, .045, carbon);
        fuselage(bend, end, .052, .018, edge);
        DrawSphereEx(end, .067, 4, 7, glow);
        fuselage(W(.14 * side, .12, .62), W(.73 * side, .46, .21), .15, .218, shell);
        for (int k = 0; k < 3; k++) {
            Vector3 facet = W((.37 + .08 * k) * side, .04 + .094 * k, .59 - .079 * k);
            DrawSphereEx(facet, .068, 4, 7, glow);
        }
    }
    // A moving brass iris sits under a polished glass dome. The material
    // marker carries the same charge fraction used by the firing animation.
    DrawCylinderEx(W(0, 0, .23), W(0, 0, .57), .52, .42, 28, edge);
    DrawCylinderEx(W(0, 0, .57), W(0, 0, .68), .439, .39, 28, carbon);
    for (int j = 0; j < 14; j++) {
        float a = j * PI / 7 + t * .37f + i;
        float b = a + .39f;
        Vector3 tip = W(.43 * cosf(a), .43 * sinf(a), .62);
        Vector3 end = W(.389 * cosf(b), .389 * sinf(b), .704);
        fuselage(tip, end, .034, .016, j % 5 ? joint : glow);
    }
    Vector3 lens = W(0, 0, .63);
    DrawSphereEx(lens, .343 + f * .065, 24, 32, (Color){255 * f, i % 2 ? 255 : 0, 0, 225});
#undef W
}
