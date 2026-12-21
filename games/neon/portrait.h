#pragma once
// Sweep ribbons from the parting over the temples. The last third
// bends as the head moves. Ends separate out into individual strands.
static void locks(StreetFrame f, const Citizen *p, Color hair) {
    bool longHair = p->role == 1;
    bool tied = p->role == 3;
    Color shine = longHair ? C(713143) : tied ? C(b96747) : C(523139);
    for (int j = -1; j <= 1; j += 2) {
        int n = longHair ? 26 : 15;
        for (int k = 0; k < n; k++) {
            float u = k / (float)(n - 1), w = seed(k + 132 + p->id);
            float a = u * 2.21f;
            float drift = .016 * sinf(p->phase + u * 5);
            float length = longHair ? .23 + .095 * u + .075 * w - .085 * j
                           : tied   ? .065 + .044 * u
                                    : .036 + .04 * w;
            Vector3 root = P(-.054 + .039 * u, .137 + .03 * w, .089 - .18 * u);
            Vector3 high = P(.155 * j, .202 + .041 * sinf(PI * u), .164 - .274 * u);
            Vector3 bend = P(.154 * j, .045 + .049 * w, .071 - .216 * u);
            Vector3 tip = P(j * (.126 + .03 * w) + drift, -length, -.008 - .132 * u);
            if (longHair && j < 0 && u < .43) {
                bend.z += .054;
                tip.z = .118 + .022 * w;
                tip.x -= .038 + .02 * w;
            }
            if (tied)
                tip = P(j * .092, -.056, -.099);
            Vector3 last = {0}, lastEdge = {0};
            Color col = ColorLerp(hair, shine, .1 + .39 * w * w);
            for (int step = 0; step <= 11; step++) {
                float t = step / 11.f, s = 1 - t;
                Vector3 v = Vector3Add(
                    Vector3Add(Vector3Scale(root, s * s * s), Vector3Scale(high, 3 * s * s * t)),
                    Vector3Add(Vector3Scale(bend, 3 * s * t * t), Vector3Scale(tip, t * t * t)));
                float width = (.019 + .008 * w) * (1 - t * t * t);
                Vector3 pt = joint(f, v.x, v.y, v.z);
                Vector3 edge = joint(f, v.x - j * width * (.41 + .55 * cosf(a)), v.y - .57 * width,
                                     v.z + width);
                if (step)
                    fabricPanel(last, lastEdge, edge, pt, col);
                last = pt;
                lastEdge = edge;
            }
        }
    }
}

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
        DrawSphereEx(joint(f, j * .113f, y - .023, z), .017f, 7, 9, textile(skin));
        limb(joint(f, .024 * j, y + .038, z + .118), joint(f, .079 * j, y + .042, z + .096), .006,
             .002, hair);
        if (shades) {
            Vector3 center = joint(f, j * .059, y + .003, z + .145), last = {0};
            for (int k = 0; k <= 20; k++) {
                float a = k * PI / 10, dx = .052 * cosf(a), dy = .026 * sinf(a);
                Vector3 v = joint(f, (.06 + dx) * j, y + .004 + dy + dx * .156 + .006 * cosf(2 * a),
                                  z + .138 - .29 * dx);
                if (k) {
                    Color lens = textile(dy > .013 ? C(4b3957) : C(171325));
                    DrawTriangle3D(center, last, v, lens);
                    DrawTriangle3D(center, v, last, lens);
                    limb(last, v, .0021, .0021, brass);
                }
                last = v;
            }
            limb(joint(f, .075 * j, y + .021, z + .139), joint(f, .041 * j, y + .021, z + .15),
                 .0026, .002, SEA);
            limb(joint(f, .103 * j, y + .019, z + .124), joint(f, .124 * j, y + .007, z), .005,
                 .004, brass);
        } else {
            float h = .011 * (1 - blink) + .001;
            Vector3 inner = joint(f, j * .023, y - .004, z + .121);
            Vector3 outer = joint(f, j * .079, y + .003, z + .097);
            Vector3 top = joint(f, j * .048, y + h, z + .119);
            Vector3 low = joint(f, j * .048, y - h, z + .117);
            fabricPanel(inner, top, outer, low, C(d5bab2));
            if (blink < .72) {
                Vector3 iris = joint(f, j * .047, y, z + .121);
                DrawSphereEx(iris, .0072, 5, 8, textile(C(231822)));
                DrawSphereEx(joint(f, j * .045, y + .003, z + .13), .0024, 4, 5, WHITE);
            }
            limb(inner, top, .001, .0027, hair);
            limb(top, outer, .003, .002, hair);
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
    Color lip = p->role == 1 ? C(84243b) : C(883f45);
    float talk = p->gesture * .005f * (1 + sinf(p->phase * 4));
    for (int j = -1; j <= 1; j += 2) {
        Vector3 corner = joint(f, .038 * j, y - .071, z + .114);
        limb(corner, joint(f, 0, y - .072, z + .125), .002, .006, lip);
        limb(corner, joint(f, 0, y - .08 - talk, z + .122), .002, .005, lip);
    }
    DrawSphereEx(joint(f, 0, y + .074, z - .041), .134f * f.scale, 9, 15, textile(hair));
    if (p->role == 2) {
        limb(joint(f, 0, y + .054, z), joint(f, 0, y + .19, z), .106, .077, coat);
        limb(joint(f, 0, y + .069, z + .052), joint(f, 0, y + .08, z + .052), .108, .109, coat);
    } else {
        if (p->role == 3)
            DrawSphereEx(joint(f, 0, y + .158, z - .126), .067, 9, 14, textile(hair));
        locks(f, p, hair);
    }
}
