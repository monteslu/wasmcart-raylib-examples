#pragma once
// Elliptical slices of a garment in the actor's own coordinate system.
// The seam at angle zero runs down the front of the jacket.
typedef struct {
    float y, width, depth, reach, shift;
} Cut;
static void fabricPanel(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color dye) {
    dye = textile(dye);
    DrawTriangle3D(a, b, c, dye);
    DrawTriangle3D(c, d, a, dye);
    DrawTriangle3D(c, b, a, dye);
    DrawTriangle3D(a, d, c, dye);
}
static void sew(StreetFrame f, const Cut *cut, int count, Color dye, int sides) {
    Vector3 row[32], normals[32];
    dye = textile(dye);
    rlBegin(RL_TRIANGLES);
    rlColor4ub(dye.r, dye.g, dye.b, dye.a);
    for (int i = 0; i < count; i++) {
        Cut s = cut[i], a = cut[i ? i - 1 : 0], b = cut[i + 1 < count ? i + 1 : i];
        Vector3 last = {0}, prev = {0}, ln = {0}, pn = {0};
        for (int k = 0; k <= sides; k++) {
            float theta = k * 2 * PI / sides, x = sinf(theta), z = cosf(theta);
            Vector3 p = joint(f, s.shift + s.width * x, s.y, s.reach + s.depth * z);
            Vector3 up =
                Vector3Subtract(joint(f, b.shift + b.width * x, b.y, b.reach + b.depth * z),
                                joint(f, a.shift + a.width * x, a.y, a.reach + a.depth * z));
            Vector3 tangent =
                Vector3Subtract(Vector3Scale(f.x, z * s.width), Vector3Scale(f.z, x * s.depth));
            Vector3 n = Vector3Normalize(Vector3CrossProduct(up, tangent));
            if (i && k) {
                smoothVertex(prev, pn);
                smoothVertex(last, ln);
                smoothVertex(p, n);
                smoothVertex(prev, pn);
                smoothVertex(p, n);
                smoothVertex(row[k], normals[k]);
            }
            if (i) {
                prev = row[k];
                pn = normals[k];
            }
            last = row[k] = p;
            ln = normals[k] = n;
        }
    }
    rlTexCoord2f(0, 0);
    rlEnd();
}
// Rounded, tapered sleeves and trouser legs. Each piece shares the axis
// of its two animated joints, including during a run or handoff.
static void weave(Vector3 from, Vector3 to, float start, float end, Color c) {
    smoothTube(from, to, start, end, 12, textile(c));
}
static void dress(StreetFrame f, float hip, float lean, float breadth, Color coat, Color denim,
                  Color skin, int role, float breath) {
    bool mica = role == 1;
    f.base = joint(f, 0, hip, 0);
    float hipShift = mica ? .032f : 0;
    float waist = mica ? .117f : .149f, collar = lean + .014f;
    Cut pants[] = {{-.061, .118, .078, 0, hipShift},
                   {-.028, .163, .109, -.009, hipShift},
                   {.036, .16, .111, 0, hipShift},
                   {.14, waist, .085, .017, hipShift * .6}};
    sew(f, pants, 4, denim, 16);
    Cut jacket[] = {{.034, .171, .123, 0, hipShift},
                    {.065, .166, .121, 0, hipShift},
                    {.149, waist + .014, .104, .018, .6 * hipShift},
                    {.216, waist + .012, .108, .027, .28 * hipShift},
                    {.305, breadth * .88, .126, lean + .015 + breath, 0},
                    {.36, breadth * .95, .13, lean + .013 + breath, 0},
                    {.429, breadth + .02, .107, lean, 0},
                    {.464, breadth + .008, .09, lean, 0},
                    {.49, .133, .077, lean, 0},
                    {.507, .068, .053, collar, 0}};
    sew(f, jacket, 10, coat, 18);
    Cut neck[] = {{.478, .085, .072, collar, 0},
                  {.53, .054, .054, collar, 0},
                  {.603, .051, .059, collar + .011, 0},
                  {.652, .066, .071, collar + .017, 0}};
    sew(f, neck, 4, skin, 14);
    Color leather = C(171523), brass = C(e7af65);
    Cut belt[] = {{.001, .167, .119, 0, hipShift}, {.036, .165, .119, 0, hipShift}};
    sew(f, belt, 2, leather, 16);
    for (int side = -1; side <= 1; side += 2) {
        // Crossed facing, folded collar and the edge of the undershirt.
        Vector3 a = joint(f, side * .066, .514, collar + .052);
        Vector3 b = joint(f, side * .102, .446, lean + .119);
        Vector3 c = joint(f, side * .064, .362, lean + .154 + breath);
        Vector3 d = joint(f, .012 + side * .012, .18, .141);
        Vector3 neck = joint(f, 0, .534, collar + .067);
        Vector3 mid = joint(f, 0, .392, lean + .155 + breath);
        Vector3 low = joint(f, 0, .338, lean + .168 + breath);
        fabricPanel(neck, a, b, mid, mica ? skin : leather);
        fabricPanel(mid, b, c, low, leather);
        fabricPanel(low, c, d, joint(f, .012, .18, .141), leather);
        fabricPanel(a, joint(f, side * .135, .459, lean + .084),
                    joint(f, side * .106, .418, lean + .125), c, mica ? C(591c36) : coat);
        fabricPanel(joint(f, side * .123, .42, lean + .118),
                    joint(f, side * .073, .331, lean + .166), d, c, mica ? C(74213a) : coat);
        weave(c, d, .003, .002, brass);
        weave(joint(f, side * .139 + hipShift, .16, .065),
              joint(f, side * .072 + hipShift, .088, .11), .008, .005, leather);
        if (mica) {
            Vector3 chain = joint(f, side * .038, .464, collar + .118);
            weave(a, chain, .003, .003, brass);
            weave(chain, mid, .003, .003, brass);
        }
    }
    if (role == 3) {
        Color strap = C(43292a), suede = C(8b4934);
        Cut bag[] = {{-.202, .091, .049, .05, -.167},
                     {-.172, .108, .068, .05, -.167},
                     {.033, .11, .069, .05, -.167},
                     {.064, .095, .048, .05, -.167}};
        sew(f, bag, 4, suede, 12);
        weave(joint(f, -.163, .04, .105), joint(f, -.144, -.08, .126), .022, .021, strap);
        weave(joint(f, -.143, -.071, .127), joint(f, -.141, -.103, .125), .013, .013, brass);
        Vector3 loop = joint(f, .122, .485, .097);
        Vector3 fold = joint(f, .039, .338, .226);
        weave(loop, fold, .018, .019, strap);
        weave(fold, joint(f, -.162, .014, .113), .019, .018, strap);
        Cut scarf[] = {{.402, .069, .114, .086, -.026},
                       {.479, .127, .119, .069, 0},
                       {.532, .091, .081, .059, 0},
                       {.551, .066, .066, .047, 0}};
        sew(f, scarf, 4, C(963726), 17);
        Cut foldEdge[] = {
            {.466, .123, .12, .071, 0}, {.481, .129, .121, .071, 0}, {.51, .108, .105, .064, 0}};
        sew(f, foldEdge, 3, C(843120), 17);
    }
    if (mica) {
        weave(joint(f, 0, .397, lean + .169), joint(f, 0, .368, lean + .178), .012, .007, brass);
        weave(joint(f, hipShift - .023, .019, .122), joint(f, hipShift + .023, .019, .122), .016,
              .016, brass);
    }
}
static void jacketArm(StreetFrame f, Vector3 shoulder, Vector3 elbow, Vector3 wrist, Color coat,
                      Color skin, int side, bool phone) {
    float u = f.scale;
    smoothOrb(shoulder, .061 * u, 9, 14, textile(coat));
    Vector3 fold = Vector3Lerp(shoulder, elbow, .37);
    weave(shoulder, fold, .061 * u, .062 * u, coat);
    weave(fold, elbow, .064 * u, .05 * u, coat);
    smoothOrb(elbow, .051 * u, 6, 10, textile(coat));
    Vector3 cuff = Vector3Lerp(elbow, wrist, .78);
    weave(elbow, cuff, .056 * u, .036 * u, coat);
    weave(cuff, wrist, .033 * u, .026 * u, skin);
    weave(cuff, Vector3Lerp(cuff, elbow, .13), .04 * u, .041 * u, C(231928));
    if (side < 0)
        weave(Vector3Lerp(cuff, wrist, .48), Vector3Lerp(cuff, wrist, .75), .033 * u, .032 * u,
              C(c59b62));
    f.base = wrist;
    Vector3 palm = joint(f, -.008 * side, phone ? .035 : -.059, .018);
    weave(wrist, palm, .026 * u, .035 * u, skin);
    if (phone) {
        // Slim phone with a polished rim, camera island and two lenses.
        Cut shell[] = {{.011, .037, .013, .055, 0},
                       {.018, .042, .015, .055, 0},
                       {.153, .042, .015, .055, 0},
                       {.16, .037, .013, .055, 0}};
        sew(f, shell, 4, C(282231), 12);
        for (int i = 0; i < 2; i++)
            smoothOrb(joint(f, .018, .114 + .025 * i, .069), .011, 5, 8, textile(C(090c17)));
        weave(joint(f, -.036, .157, .059), joint(f, .036, .157, .059), .003, .003, C(94baca));
    }
    for (int k = 0; k < 4; k++) {
        float x = .017 * (k - 1.5), l = .063 - .009 * abs(k - 1);
        Vector3 knuckle =
            phone ? joint(f, .032, .034 + .017 * k, .044) : joint(f, -.009 * side, -.052, x + .021);
        Vector3 bend = phone ? joint(f, .04, .033 + .017 * k, .069)
                             : joint(f, -.017 * side, -.052 - l * .6, x + .023);
        Vector3 tip = phone ? joint(f, .019, .03 + .017 * k, .073)
                            : joint(f, -.033 * side, -.052 - l, x + .017);
        weave(knuckle, bend, .01 * u, .008 * u, skin);
        weave(bend, tip, .008 * u, .006 * u, skin);
    }
    weave(palm, joint(f, -.039 * side, phone ? .081 : -.067, .049), .016 * u, .01 * u, skin);
}
