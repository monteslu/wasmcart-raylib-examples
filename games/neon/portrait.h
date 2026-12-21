#pragma once
// Cross sections follow the head in the actor's frame, from chin to crown.
static void contactHead(StreetFrame f, const Citizen *p, float y, float z, Color skin, Color hair,
                        Color coat) {
    const float face[][4] = {{-.135, .025, .038, .058}, {-.126, .057, .079, .03},
                             {-.092, .088, .101, .018}, {-.057, .106, .117, .008},
                             {-.026, .118, .124, 0},    {.009, .117, .12, 0},
                             {.057, .119, .128, -.003}, {.101, .103, .111, -.006},
                             {.132, .064, .074, -.006}, {.148, 0, 0, -.006}};
    Vector3 row[21];
    for (int i = 0; i < 10; i++) {
        Vector3 prev = {0}, old = {0};
        for (int k = 0; k <= 20; k++) {
            float a = k * PI / 10;
            Vector3 v = joint(f, face[i][1] * sinf(a), y + face[i][0],
                              z + face[i][3] + face[i][2] * cosf(a));
            Color shade = textile(i >= 8 || (i >= 5 && cosf(a) < -.1f) ? hair : skin);
            if (i && k) {
                DrawTriangle3D(old, prev, v, shade);
                DrawTriangle3D(old, v, row[k], shade);
                DrawTriangle3D(old, v, prev, shade);
                DrawTriangle3D(old, row[k], v, shade);
            }
            if (i)
                old = row[k];
            row[k] = prev = v;
        }
    }
    Color brass = C(ffca67);
    bool shades = p->role == 1 || p->role >= 5;
    float blink = Clamp((fabsf(sinf(.54f * p->phase + p->role)) - .992f) * 125, 0, 1);
    for (int j = -1; j <= 1; j += 2) {
        DrawSphereEx(joint(f, j * .113f, y - .023, z), .025f, 7, 9, textile(skin));
        limb(joint(f, .024 * j, y + .03, z + .118), joint(f, .079 * j, y + .042, z + .096), .009,
             .005, hair);
        if (shades) {
            Vector3 center = joint(f, j * .059, y + .003, z + .145), last = {0};
            for (int k = 0; k <= 20; k++) {
                float a = k * PI / 10, dx = .049 * cosf(a), dy = .037 * sinf(a);
                Vector3 v =
                    joint(f, (.06 + dx) * j, y + .004 + dy + dx * .144, z + .138 - .29 * dx);
                if (k) {
                    Color lens = textile(dy > .015 ? C(29234d) : C(14132f));
                    DrawTriangle3D(center, last, v, lens);
                    DrawTriangle3D(center, v, last, lens);
                    limb(last, v, .0033, .0033, brass);
                }
                last = v;
            }
            limb(joint(f, .075 * j, y + .021, z + .139), joint(f, .041 * j, y + .021, z + .15),
                 .0026, .002, SEA);
            limb(joint(f, .103 * j, y + .019, z + .124), joint(f, .124 * j, y + .007, z), .005,
                 .004, brass);
        } else {
            Vector3 a = joint(f, j * .024, y - .005, z + .118),
                    b = joint(f, j * .073, y + .001, z + .095);
            float h = .013 * (1 - blink) + .002;
            limb(a, b, h, h * .78, MILK);
            Vector3 iris = joint(f, .047 * j, y - .004, z + .119);
            limb(Vector3Add(iris, P(0, -h, 0)), Vector3Add(iris, P(0, h, 0)), .009, .009,
                 C(1d2037));
            if (blink < .45)
                DrawSphereEx(joint(f, .044 * j, y + .001, z + .129), .0037, 4, 5, WHITE);
            limb(joint(f, .026 * j, y + .005 - .008 * blink, z + .125),
                 joint(f, .079 * j, y + .012 - .009 * blink, z + .095), .004, .003, hair);
        }
        if (p->role == 1) {
            for (int k = 0; k < 14; k++) {
                float a = k * PI / 7, b = a + PI / 7;
                limb(joint(f, j * (.13 + .021 * cosf(a)), y - .084 + .04 * sinf(a), z + .008),
                     joint(f, j * (.13 + .021 * cosf(b)), y - .084 + .04 * sinf(b), z + .008), .004,
                     .004, brass);
            }
        }
    }
    if (shades)
        limb(joint(f, -.018, y + .014, z + .15), joint(f, .018, y + .014, z + .15), .004, .004,
             brass);
    limb(joint(f, 0, y + .016, z + .114), joint(f, 0, y - .042, z + .139), .009, .015, skin);
    Color lip = p->role == 1 ? C(aa234c) : C(883f45);
    float talk = p->gesture * .005f * (1 + sinf(p->phase * 4));
    for (int j = -1; j <= 1; j += 2) {
        Vector3 corner = joint(f, .035 * j, y - .067, z + .114);
        limb(corner, joint(f, 0, y - .072, z + .125), .003, .008, lip);
        limb(corner, joint(f, 0, y - .08 - talk, z + .122), .003, .006, lip);
    }
    DrawSphereEx(joint(f, 0, y + .074, z - .041), .134f * f.scale, 9, 15, textile(hair));
    if (p->role == 2) {
        limb(joint(f, 0, y + .054, z), joint(f, 0, y + .19, z), .146, .1, coat);
        limb(joint(f, 0, y + .069, z + .052), joint(f, 0, y + .08, z + .052), .148, .149, coat);
    } else {
        if (p->role == 3)
            DrawSphereEx(joint(f, 0, y + .158, z - .126), .087, 7, 12, textile(hair));
        for (int i = 0; i < 11; i++) {
            float a = i * .372 - 1.86, u = sinf(a);
            float length =
                p->role == 1 ? .24 + .091 * u + .018 * sinf(p->phase + i) : .1 + .04 * cosf(i * 3);
            Vector3 root = joint(f, .074 * u, y + .152, z - .068 * cosf(a));
            Vector3 bend = joint(f, .108 * u, y + .056, z - .098 * cosf(a));
            limb(root, bend, .055, .052, hair);
            limb(bend, joint(f, .136 * u, y + .094 - length, z - .107 * cosf(a) - .026), .053, .022,
                 hair);
        }
        for (int i = 0; i < 7; i++) {
            float u = i / 6.f;
            Vector3 root = joint(f, -.065 + .09 * u, y + .154 + .022 * u, z + .022);
            Vector3 crest = joint(f, -.08 + .167 * u, y + .118 + .033 * u, z + .081);
            Vector3 tip = joint(f, -.131 + .18 * u, y + .02 + .073 * u, z + .115 - .062 * (1 - u));
            Color dye = p->role == 1 && i == 2 ? C(8a2a64) : hair;
            limb(root, crest, .041, .039, dye);
            limb(crest, tip, .039, .009, dye);
        }
    }
}
