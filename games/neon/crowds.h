#pragma once
// Each resident follows a closed pavement circuit. The coastal market has
// its own promenade. Simulation runs exactly once; wet mirrors share the pose.
typedef struct {
    Vector2 center, pos, tangent, normal;
    float path, offset, pace, velocity, scale, phase, yaw;
    int id, sign, flee, flinch, role;
    float gesture;
    bool coast;
} Citizen;
static Citizen citizens[640];
static int residentCount;
static void pavementFrame(Citizen *p) {
    if (p->coast) {
        p->normal = V(-1, 0);
        p->tangent = V(0, 1);
        p->pos = V(204.2f - p->offset, p->path);
        return;
    }
    // Straight runs alternate with rounded corners, keeping heels on the curb.
    const float bendLength = PI * 1.12f, run = 40 + bendLength;
    if (p->path >= 4 * run)
        p->path -= 4 * run;
    if (p->path < 0)
        p->path += 4 * run;
    int side = (int)(p->path / run) % 4;
    float s = p->path - side * run;
    const Vector2 axes[] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    Vector2 base = axes[side], along = V(-base.y, base.x);
    Vector2 corner = Vector2Add(Vector2Scale(base, 20), Vector2Scale(along, fminf(40, s) - 20));
    p->normal = s <= 40 ? base : Vector2Rotate(base, (s - 40) / 2.24f);
    p->tangent = V(-p->normal.y, p->normal.x);
    p->pos = Vector2Add(p->center, Vector2Add(corner, Vector2Scale(p->normal, p->offset)));
}
static void resetCrowds(void) {
    residentCount = 0;
    for (int i = 0; i <= 36; i++) {
        int x = i % 6 - 3, z = i / 6 - 3;
        bool dock = i == 36;
        if (!dock && plaza(x, z))
            continue;
        int count = dock ? 29 : 13 + (int)(seed(i * 383) * 6);
        for (int j = 0; j < count; j++) {
            int id = 43 * i + j + 571;
            Citizen *p = &citizens[residentCount++];
            *p = (Citizen){.center = V(x * 64 + 32, z * 64 + 32),
                           .id = id,
                           .coast = dock,
                           .sign = seed(id + 272) > .47f ? 1 : -1,
                           .offset = 1.88f + .67f * seed(id + 50),
                           .pace = 1.06f + .65f * seed(id + 707),
                           .scale = .91f + .19f * seed(id + 101),
                           .phase = seed(id + 137) * 2 * PI,
                           .path = (j + .11f + .74f * seed(id)) * (dock ? 366 : 174.07f) / count -
                                   (dock ? 183 : 0)};
            p->velocity = p->pace;
            pavementFrame(p);
            p->yaw = atan2f(p->sign * p->tangent.x, -p->sign * p->tangent.y);
        }
    }
}
static void stepCrowds(void) {
    Vector2 vehicles[33];
    int n = 0;
    vehicles[n++] =
        walking ? parked : Vector2Add(driver, Vector2Scale(facing(heading), motor * .19f));
    for (int i = 0; i < squad(); i++)
        vehicles[n++] = patrol[i];
    for (int i = 0; i < 28; i++) {
        Vector2 v = traffic(i);
        if (Vector2DistanceSqr(v, driver) < 4356)
            vehicles[n++] = v;
    }
    for (int i = 0; i < residentCount; i++) {
        Citizen *p = citizens + i;
        float dist = Vector2DistanceSqr(driver, p->pos);
        if (dist > 8100)
            continue;
        if (p->flee)
            p->flee--;
        if (p->flinch)
            p->flinch--;
        Vector2 away = Vector2Subtract(p->pos, driver);
        bool alarm = ((walking && cooldown == 10) || bikeFire == 12) && dist < 32 * 32;
        if (wanted && dist < 26 * 26)
            alarm = true;
        float nearest = 110;
        for (int j = 0; j < n; j++) {
            float d = Vector2DistanceSqr(vehicles[j], p->pos);
            if (d < nearest &&
                (d < 16 || (j > 0 && j <= squad()) || (!j && !walking && fabsf(motor) > 11))) {
                nearest = d;
                if (j || (!walking && fabsf(motor) > 3)) {
                    away = Vector2Subtract(p->pos, vehicles[j]);
                    alarm = true;
                }
            }
        }
        if (alarm && !p->flee) {
            p->flinch = 6 + p->id % 7;
            p->flee = 118 + p->id % 81;
            p->sign = Vector2DotProduct(away, p->tangent) < 0 ? -1 : 1;
        }
        float lane = p->sign > 0 ? 1.87f : 2.52f;
        if (nearest < 25)
            lane = 1.51f;
        else if (walking && dist < 3)
            lane = Vector2DotProduct(away, p->normal) > 0 ? 2.78f : 1.47f;
        float pace = p->flee ? 3.7f + .7f * seed(p->id) : p->pace;
        // Neighbors on the same circuit make room to pass.
        for (int j = i - 4; j <= i + 4; j++) {
            if (j < 0 || j >= residentCount || j == i)
                continue;
            Vector2 d = Vector2Subtract(citizens[j].pos, p->pos);
            if (Vector2LengthSqr(d) > 1.2f)
                continue;
            float gap = Vector2DotProduct(d, p->tangent) * p->sign;
            if (gap > 0 && citizens[j].sign == p->sign)
                pace *= .53f;
        }
        if (p->flinch)
            pace = 0;
        p->offset = Lerp(p->offset, lane + .076f * sinf(p->phase * .47f), .13f);
        p->velocity = Lerp(p->velocity, pace, .18f);
        float advance = p->velocity / 60.f;
        p->path += advance * p->sign;
        if (p->coast && fabsf(p->path) > 186)
            p->sign = p->path > 0 ? -1 : 1;
        pavementFrame(p);
        float yaw = atan2f(p->sign * p->tangent.x, -p->sign * p->tangent.y);
        p->yaw += arc(yaw - p->yaw) * .29f;
        p->phase +=
            advance * (2 * PI) / (p->scale * (1.29f + Clamp(p->velocity - 1.9f, 0, 2) * .55f));
    }
}
typedef struct {
    Vector3 base, x, z;
    float scale;
} StreetFrame;
static Vector3 joint(StreetFrame f, float side, float height, float reach) {
    return P(f.base.x + side * f.x.x + reach * f.z.x, f.base.y + height * f.scale,
             f.base.z + side * f.x.z + reach * f.z.z);
}
static bool tailored;
static Color textile(Color c) {
    c.a = tailored ? 249 : 251;
    return c;
}
static void limb(Vector3 a, Vector3 b, float start, float end, Color c) {
    DrawCylinderEx(a, b, start, end, 6, textile(c));
}
static void crowdPerson(const Citizen *p, float d, bool mirror) {
    tailored = p->role != 0;
    int id = p->id;
    bool detail = !mirror && d < 26, nearby = !mirror && d < 13;
    float unit = p->scale;
    float stride = p->phase;
    float action = Clamp((p->velocity - 1.71f) * .47f, 0, 1);
    float bounce = .037f + .043f * action;
    if (p->role && p->velocity < .1f)
        bounce = .006f;
    float hip = .902f - bounce * cosf(stride * 2) + .013f * sinf(stride) - .13f * (p->flinch > 0);
    float lean = .042f + .18f * action;
    float breadth = .174f + .052f * seed(id + 205);
    float turn = p->yaw;
    Vector2 forward = facing(turn);
    StreetFrame f = {P(p->pos.x, p->coast ? .02f : .137f, p->pos.y),
                     P(-forward.y * unit, 0, forward.x * unit),
                     P(forward.x * unit, 0, forward.y * unit), unit};
    Color jackets[] = {C(36b196), C(782c65), C(ffad3a), C(4975ae), C(d14757),
                       C(ebe4ca), C(252739), C(779761), C(8574d9), C(ed6b38)};
    Color complexions[] = {C(ffbc89), C(aa6652), C(d39365), C(894934), C(f2ab92)};
    Color coat = jackets[(int)(seed(id + 31) * 10)], skin = complexions[(int)(seed(id + 15) * 5)];
    Color denim = id % 3 ? C(263454) : C(513645), hair = id % 5 == 0   ? C(a46443)
                                                         : id % 7 == 0 ? C(f5c686)
                                                                       : C(26182a);
    Color trim = id % 2 ? MILK : SEA;
    int style = (int)(seed(id + 47) * 6);
    bool umbrella = id % 5 == 0 && !p->flee && !p->role;
    if (p->role) {
        static const int tailoring[] = {0, 3, 1, 4, 2, 5, 2, 0};
        style = tailoring[p->role];
        coat = (Color[]){INK,       C(c52361), C(d78837), C(26b8aa),
                         C(6756b5), C(1c2441), C(191d33), C(34415a)}[p->role];
        if (p->role == 1)
            hair = C(311338);
        if (p->role == 3)
            hair = C(c77745);
    }
    Vector3 hips = joint(f, 0, hip, 0), chest = joint(f, 0, hip + .456f, lean);
    limb(hips, chest, .148f * unit, breadth * unit, coat);
    if (detail) {
        limb(joint(f, 0, hip - .065f, 0), joint(f, 0, hip + .08f, .009f), .169f, .157f, denim);
        limb(chest, joint(f, 0, hip + .605f, lean + .03f), .094f, .067f, skin);
        limb(joint(f, -breadth, hip + .45f, lean), joint(f, breadth, hip + .45f, lean), .081f,
             .081f, coat);
        // Stitching, contrasting collars, rain slickers and messenger straps.
        limb(joint(f, 0, hip + .478f, lean), joint(f, 0, hip + .527f, lean), .147f, .129f,
             style == 1 ? ROSE : trim);
        if (style == 0 || style == 3) {
            limb(joint(f, 0, hip - .22f, -.046f), joint(f, 0, hip + .12f, .013f), .245f, .164f,
                 style ? coat : denim);
        } else if (style == 2) {
            limb(joint(f, -.19f, hip + .47f, lean + .094f), joint(f, .15f, hip + .012f, .15f),
                 .032f, .032f, hair);
            limb(joint(f, .147f, hip - .067f, .063f), joint(f, .148f, hip + .082f, .084f), .11f,
                 .11f, C(8d492e));
        } else if (style == 4) {
            limb(joint(f, 0, hip + .083f, -.16f), joint(f, 0, hip + .4f, lean - .208f), .151f,
                 .133f, C(905134));
            limb(joint(f, 0, hip + .294f, lean - .213f), joint(f, 0, hip + .349f, lean - .212f),
                 .141f, .143f, SUN);
        } else {
            limb(joint(f, 0, hip + .01f, .153f), joint(f, 0, hip + .438f, lean + breadth), .011f,
                 .011f, trim);
        }
    }
    if (p->role && nearby) {
        float front = lean + .205f;
        Color leather = C(1c1c37), metal = C(fbb05d);
        // Lapels and ID straps follow the rib cage, rather than the camera.
        for (int sign = -1; sign <= 1; sign += 2) {
            if (p->role == 1 || p->role == 5 || p->role > 5) {
                limb(joint(f, .124 * sign, hip + .475, front - .041),
                     joint(f, .016 * sign, hip + .232, front), .042, .014, leather);
                limb(joint(f, .105 * sign, hip + .448, front),
                     joint(f, .016 * sign, hip + .232, front + .019), .006, .005, metal);
            } else {
                limb(joint(f, .121 * sign, hip + .45, front - .024),
                     joint(f, .082 * sign, hip + .135, front - .023), .029, .02, leather);
                limb(joint(f, .091 * sign, hip + .25, front - .01),
                     joint(f, .087 * sign, hip + .207, front - .01), .026, .026, metal);
            }
        }
        if (p->role == 1) {
            limb(joint(f, 0, hip - .007, 0), joint(f, 0, hip + .066, 0), .191, .184, leather);
            for (int j = 0; j < 4; j++)
                DrawSphereEx(joint(f, .014, hip + .084 + j * .045, lean + .189), .013, 5, 8,
                             textile(metal));
        }
        if (p->role == 2) {
            for (int j = -1; j <= 1; j += 2) {
                limb(joint(f, j * .117, hip + .123, .17), joint(f, j * .117, hip + .192, .17), .068,
                     .065, leather);
                limb(joint(f, j * .117, hip + .181, .17), joint(f, j * .117, hip + .197, .17), .069,
                     .069, trim);
            }
        }
    }
    for (int j = -1; j <= 1; j += 2) {
        float phase = stride + (j > 0 ? PI : 0);
        float cycle = fmodf(phase, 2 * PI) / (2 * PI);
        float flight = fmaxf(0, -sinf(phase));
        // Stance moves backward at walking speed. Recover the toe in a lifted arc.
        float swing = cycle < .5f ? 1 - 4 * cycle : -cosf((cycle - .5f) * 2 * PI);
        float offset = .317f * swing * (1 + .37f * action);
        if (p->role && p->velocity < .1f) {
            offset = .11f * j;
            flight = 0;
        }
        float ankle = .086f + flight * (.135f + .23f * action);
        Vector3 foot = joint(f, j * .097f, ankle, offset);
        Vector3 thigh = joint(f, j * .091f, hip, 0);
        if (detail) {
            float bend = .083f + .157f * flight + .089f * action;
            Vector3 knee =
                joint(f, j * .101f, .5f * (hip + ankle) + .074f * flight, offset * .48f + bend);
            limb(thigh, knee, .096f, .074f, denim);
            limb(knee, foot, .072f, .047f, denim);
            limb(foot, joint(f, j * .097f, ankle - .023f, .163f + offset), .069f, .056f,
                 style == 1 ? hair : trim);
        } else
            limb(thigh, foot, .094f, .054f, denim);
        Vector3 shoulder = joint(f, j * breadth, hip + .447f, lean + .04f * j * cosf(stride));
        float arm = -.19f * cosf(phase) * (1 + .62f * action);
        Vector3 elbow = joint(f, j * (breadth + .053f), hip + .185f, lean + arm * .68f - .069f);
        Vector3 hand =
            joint(f, j * (breadth + .064f), hip - .056f + action * .281f, lean + arm + .113f);
        if (p->role && p->velocity < .1f) {
            elbow = joint(f, j * .242, hip + .171, lean - .025);
            hand = joint(f, j * .218, hip + .012, lean + .102 + .035 * sinf(stride));
        }
        if (p->role && p->gesture > 0 && j == 1) {
            float g = p->gesture;
            Vector3 offer =
                joint(f, .18f + .08f * sinf(stride), hip + .43f + .135f * cosf(stride), .63f);
            hand = Vector3Lerp(hand, offer, g);
            elbow = Vector3Lerp(elbow, joint(f, .28f, hip + .27f, .316f), g);
            if (p->role <= 5 && g > .58f) {
                DrawCube(Vector3Add(hand, P(0, .057, 0)), .16, .093, .087, textile(C(162431)));
                DrawCube(Vector3Add(hand, P(0, .107, 0)), .118, .014, .066, SEA);
            }
        } else if (p->flinch)
            hand = joint(f, j * .146f, hip + .673f, lean + .117f);
        else if (umbrella && j > 0)
            hand = joint(f, .24f, hip + .21f, .229f);
        if (detail) {
            limb(shoulder, elbow, .082f, .064f, coat);
            limb(elbow, hand, .064f, .043f, style == 0 ? skin : coat);
            DrawSphereEx(hand, .055f, p->role ? 6 : 3, p->role ? 9 : 5, textile(skin));
            if (p->role && nearby) {
                limb(Vector3Lerp(hand, elbow, .21), Vector3Lerp(hand, elbow, .32), .052, .053,
                     p->role == 1 ? SUN : denim);
                for (int q = -1; q <= 1; q++)
                    limb(Vector3Add(hand, P(.022f * q, -.017f, .013f)),
                         Vector3Add(hand, P(.022f * q, -.064f, .022f)), .014, .011, skin);
            }
        } else
            limb(shoulder, hand, .073f, .048f, coat);
    }
    float y = hip + .687f, z = lean + .04f;
    Vector3 skull = joint(f, 0, y, z);
    DrawSphereEx(skull, .125f * unit,
                 p->role  ? 12
                 : detail ? 6
                          : 3,
                 p->role  ? 18
                 : detail ? 8
                          : 5,
                 textile(skin));
    if (detail) {
        limb(joint(f, 0, y - .131f, z + .027f), skull, .076f, .118f, skin);
        DrawSphereEx(joint(f, 0, y + .058f, z - .027f), .132f * unit, 5, 7, textile(hair));
        if (style == 3)
            limb(joint(f, 0, y - .14f, z - .067f), joint(f, 0, y + .066f, z - .04f), .154f, .128f,
                 hair);
        if (style == 4)
            DrawSphereEx(joint(f, 0, y + .15f, z - .106f), .087f, 4, 6, textile(hair));
        if (style == 1) {
            limb(joint(f, 0, y + .043f, z), joint(f, 0, y + .184f, z), .152f, .108f, coat);
            limb(joint(f, 0, y + .067f, z + .052f), joint(f, 0, y + .081f, z + .052f), .153f, .152f,
                 coat);
        }
        if (p->role && nearby) {
            if (p->role == 1 || p->role == 3 || p->role == 5) {
                for (int j = -3; j <= 3; j++) {
                    float sway = .009 * sinf(stride + j);
                    limb(joint(f, j * .026, y + .165 + sway, z - .052),
                         joint(f, j * .034, y + .078 + sway, z + .074), .052, .034, hair);
                }
            }
            if (p->role == 3 || p->role == 2 || p->role == 4) {
                for (int j = -1; j <= 1; j += 2) {
                    limb(joint(f, j * .033, y - .003, z + .105),
                         joint(f, j * .071, y - .003, z + .099), .016, .014, MILK);
                    DrawSphereEx(joint(f, j * .05, y + .001, z + .127), .005, 4, 5, MILK);
                }
            }
            Color pin = p->role > 5 ? ROSE : SEA;
            limb(joint(f, -.118, hip + .411, lean + .177), joint(f, -.054, hip + .411, lean + .199),
                 .017, .017, pin);
            if (p->role == 1 || p->role >= 5) {
                for (int j = -1; j <= 1; j += 2)
                    limb(joint(f, .012 * j, y + .007, z + .12),
                         joint(f, .096 * j, y + .011, z + .095), .035, .029, C(151b35));
                for (int h = -1; h <= 1; h += 2)
                    limb(joint(f, .029 * h, y + .017, z + .157),
                         joint(f, .064 * h, y + .014, z + .141), .003, .003, SEA);
                limb(joint(f, -.1, y + .036, z + .1), joint(f, .1, y + .036, z + .1), .007, .007,
                     C(e8b568));
            }
            if (p->role == 1) {
                for (int j = -1; j <= 1; j += 2)
                    limb(joint(f, .13 * j, y - .033, z), joint(f, .13 * j, y - .122, z), .014, .009,
                         SUN);
            }
        }
        if (nearby) {
            for (int j = -1; j <= 1; j += 2) {
                DrawSphereEx(joint(f, j * .046f, y - .005f, z + .114f), .013f, 3, 4, INK);
                DrawSphereEx(joint(f, j * .116f, y - .024f, z), .027f, 3, 4, textile(skin));
                limb(joint(f, j * .028f, y + .017f, z + .116f),
                     joint(f, j * .067f, y + .026f, z + .102f), .007f, .006f, hair);
            }
            limb(joint(f, 0, y + .014f, z + .109f), joint(f, 0, y - .039f, z + .144f), .012f, .022f,
                 skin);
            limb(joint(f, -.031f, y - .073f, z + .114f),
                 joint(f, .031f, y - .073f + (p->role ? .009f * sinf(stride * 4) : 0), z + .114f),
                 .007f, .007f, C(763f43));
        }
        Vector3 floor = joint(f, 0, .005f, 0);
        limb(floor, Vector3Add(floor, P(0, .004f, 0)), .29f, .29f, C(151628));
    }
    if (umbrella) {
        Vector3 peak = joint(f, .12f, hip + 1.27f, .091f);
        limb(joint(f, .24f, hip + .12f, .229f), peak, .016f, .017f, denim);
        for (int j = 0; j < 10; j++) {
            float a = j * PI * .2f, b = a + PI * .2f;
            Vector3 l = joint(f, .12f + .654f * cosf(a), hip + 1.018f, .091f + .654f * sinf(a));
            Vector3 r = joint(f, .12f + .654f * cosf(b), hip + 1.018f, .091f + .654f * sinf(b));
            Color c = textile(j % 3 ? coat : trim);
            DrawTriangle3D(peak, l, r, c);
            DrawTriangle3D(peak, r, l, c);
            if (nearby)
                limb(l, r, .011f, .011f, trim);
        }
    }
    tailored = false;
}
static void drawCrowds(Camera3D cam, bool mirror) {
    Vector2 eye = V(cam.position.x, cam.position.z);
    Vector2 aim = Vector2Normalize(Vector2Subtract(V(cam.target.x, cam.target.z), eye));
    float limit = mirror ? 38 : 69;
    for (int i = 0; i < residentCount; i++) {
        const Citizen *p = citizens + i;
        Vector2 rel = Vector2Subtract(p->pos, eye);
        float d2 = Vector2LengthSqr(rel);
        if (d2 > limit * limit || d2 < .24f)
            continue;
        float depth = Vector2DotProduct(aim, rel);
        if (depth < -.5f || fabsf(rel.x * aim.y - rel.y * aim.x) > 1.36f * depth + 1.2f)
            continue;
        if (!p->coast && Vector2DotProduct(Vector2Subtract(eye, p->center), p->normal) < 18.9f)
            continue;
        crowdPerson(p, sqrtf(d2), mirror);
    }
}
