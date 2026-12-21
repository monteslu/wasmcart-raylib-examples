#pragma once
// Each resident follows a closed pavement circuit. The coastal market has
// its own promenade. Simulation runs exactly once; wet mirrors share the pose.
typedef struct {
    Vector2 center, pos, tangent, normal;
    float path, offset, pace, velocity, scale, phase, yaw;
    int id, sign, flee, flinch, role;
    float gesture;
    bool coast, passage, returning;
    int fall, air, rise, grace, wait;
    float twist, turnFrom, turnTo;
    Vector2 home, push;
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
    // Shoppers walking between the market and the waterfront. Stagger their
    // starts, turnaround times and directions instead of marching in pairs.
    const Vector2 trips[] = {{190.35f, 114}, {199.4f, 81}, {185.3f, 148}, {196, -103}, {182, -16}};
    for (int j = 0; j < 5; j++) {
        Citizen *p = &citizens[residentCount++];
        int id = 2401 + j * 131;
        *p = (Citizen){.id = id,
                       .pos = trips[j],
                       .center = trips[j],
                       .tangent = V(1, 0),
                       .normal = V(0, 1),
                       .sign = j % 2 ? -1 : 1,
                       .passage = true,
                       .pace = 1.48f + .13f * sinf(j * 7),
                       .scale = .95f + .1f * seed(id),
                       .phase = seed(id + 7) * 2 * PI};
        p->yaw = p->sign * PI * .5f;
        p->velocity = p->pace;
    }
}
static bool hitPedestrians(Vector2 from, Vector2 to, float speed, bool bike) {
    Vector2 travel = Vector2Subtract(to, from);
    float distance = Vector2Length(travel);
    speed = fabsf(speed);
    if (speed < 3 || distance < .0001f)
        return false;
    Vector2 axis = Vector2Scale(travel, 1 / distance);
    Vector2 side = V(-axis.y, axis.x);
    // Sweep the rounded bumper across the entire tick, including in reverse.
    float width = bike ? .68f : 1.27f, nose = bike ? .77f : 1.22f;
    bool landed = false;
    for (int i = 0; i < residentCount; i++) {
        Citizen *p = &citizens[i];
        if (p->fall || p->returning || p->grace || p->role)
            continue;
        Vector2 delta = Vector2Subtract(p->pos, from);
        if (Vector2LengthSqr(delta) > (distance + 3) * (distance + 3))
            continue;
        float along = Vector2DotProduct(delta, axis);
        float across = Vector2DotProduct(delta, side);
        float gap = along - Clamp(along, 0, distance + nose);
        if (along < -.1f || gap * gap + across * across > width * width)
            continue;
        float force = Clamp((speed - 3) / 34, 0, 1) * (bike ? .82f : 1);
        float scatter = across / width;
        p->twist = (scatter < 0 ? -1 : 1) * (.4f + .54f * seed(p->id + 199));
        p->push = Vector2Add(Vector2Scale(axis, 3 + force * 16),
                             Vector2Scale(side, (2.2f + 7 * force) * (.63f * p->twist + scatter)));
        p->fall = 1;
        p->air = 16 + (int)(force * 41);
        p->rise = p->air + 24 + (int)(force * 21) + p->id % 13;
        p->flee = 160;
        p->flinch = p->wait = 0;
        p->velocity = 0;
        p->turnFrom = p->yaw;
        p->turnTo = atan2f(-p->push.x, p->push.y);
        p->home = p->pos;
        landed = true;
    }
    return landed;
}
static float settle(float t) {
    t = Clamp(t, 0, 1);
    return t * t * (3 - 2 * t);
}
static void fallStep(Citizen *p) {
    int age = p->fall++;
    float t = Clamp((float)age / p->air, 0, 1);
    p->yaw = p->turnFrom + arc(p->turnTo - p->turnFrom) * settle(t * 2) + p->twist * settle(t);
    // A glancing blow along a building skids parallel to the wall. Keep the
    // route coordinates intact until the walker gets back onto their path.
    Vector2 next = Vector2Add(p->pos, Vector2Scale(p->push, 1.f / 60));
    if (!blocked(V(next.x, p->pos.y)) || (next.x >= 201 && next.x < 202.8f))
        p->pos.x = next.x;
    else
        p->push.x *= -.23f;
    if (!blocked(V(fminf(p->pos.x, 201.3f), next.y)))
        p->pos.y = next.y;
    else
        p->push.y *= -.23f;
    p->push = Vector2Scale(p->push, age < p->air ? .992f : age == p->air ? .58f : .874f);
    if (age >= p->rise + 46) {
        p->fall = 0;
        p->grace = 70;
        p->returning = true;
        if (p->passage)
            p->home.x = Clamp(p->pos.x, 182, 202);
        else if (p->coast)
            p->path = p->home.y = Clamp(p->pos.y, -186, 186);
        else {
            // Rejoin at the closest point on the block, even around a corner.
            Vector2 d = Vector2Subtract(p->pos, p->center);
            int edge = fabsf(d.x) > fabsf(d.y) ? (d.x > 0 ? 1 : 3) : (d.y > 0 ? 2 : 0);
            float s = ((float[]){d.x, d.y, -d.x, -d.y})[edge];
            p->path = edge * (40 + PI * 1.12f) + 20 + Clamp(s, -20, 20);
            Citizen goal = *p;
            pavementFrame(&goal);
            p->home = goal.pos;
        }
    }
}
static void returnStep(Citizen *p) {
    Vector2 diff = Vector2Subtract(p->home, p->pos);
    p->velocity = Lerp(p->velocity, 3.9f, .12f);
    float step = p->velocity / 60;
    p->phase += step * 3.3f;
    if (Vector2LengthSqr(diff) <= step * step) {
        p->pos = p->home;
        p->returning = false;
        return;
    }
    p->yaw += arc(atan2f(diff.x, -diff.y) - p->yaw) * .21f;
    p->pos = Vector2MoveTowards(p->pos, p->home, step);
}
static void tripStep(Citizen *p) {
    if (p->wait)
        p->wait--;
    float pace = p->pace;
    if (p->wait)
        pace = 0;
    else if (p->flee)
        pace = 3.7f;
    if (!p->flee) {
        // Wait on the curb if a traffic lane is occupied.
        for (int j = 0; j < 28; j++) {
            Vector2 gap = Vector2Subtract(traffic(j), p->pos);
            if (gap.x * p->sign > 1.7f && gap.x * p->sign < 3.2f && fabsf(gap.y) < 9)
                pace = 0;
        }
    }
    p->velocity = Lerp(p->velocity, pace, .18f);
    p->pos.x += p->sign * p->velocity / 60;
    if ((p->pos.x >= 202 && p->sign > 0) || (p->pos.x <= 182 && p->sign < 0)) {
        p->sign = -p->sign;
        p->wait = 82 + p->id % 96;
        p->velocity = 0;
    }
    p->yaw += arc(p->sign * PI * .5f - p->yaw) * .21f;
    p->phase += p->velocity * .075f;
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
        if (p->grace)
            p->grace--;
        if (p->fall) {
            fallStep(p);
            continue;
        }
        if (p->returning) {
            returnStep(p);
            continue;
        }
        float dist = Vector2DistanceSqr(driver, p->pos);
        if (dist > 8100)
            continue;
        if (p->flee)
            p->flee--;
        if (p->flinch)
            p->flinch--;
        Vector2 away = Vector2Subtract(p->pos, driver);
        bool alarm = ((walking && cooldown == 10) || bikeFire == 12) && dist < 32 * 32;
        if (p->passage) {
            if (alarm || (dist < 25 && !walking && fabsf(motor) > 5))
                p->flee = 42;
            tripStep(p);
            continue;
        }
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
    Vector3 up;
} StreetFrame;
static Vector3 joint(StreetFrame f, float side, float height, float reach) {
    return P(f.base.x + side * f.x.x + height * f.scale * f.up.x + reach * f.z.x,
             f.base.y + height * f.scale * f.up.y + reach * f.z.y,
             f.base.z + side * f.x.z + height * f.scale * f.up.z + reach * f.z.z);
}
static bool tailored;
static Color textile(Color c) {
    c.a = tailored ? 249 : 251;
    return c;
}
static void limb(Vector3 a, Vector3 b, float start, float end, Color c) {
    DrawCylinderEx(a, b, start, end, 6, textile(c));
}
#include "tailor.h"
#include "portrait.h"
static void crowdPerson(const Citizen *p, float d, bool mirror) {
    bool mica = p->role == 1;
    bool witness = p->role == 3 && p->velocity < .1f;
    bool closeup = d < (p->role ? 18 : 6) && !mirror;
    tailored = p->role != 0 || closeup;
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
    float breath = .004f * sinf(.72f * stride);
    if (p->role == 3) {
        breadth = .166;
    }
    if (mica) {
        breadth = .162;
        hip = .939 + breath;
        lean = .028;
    }
    float turn = p->yaw + (mica ? .31f + .044f * sinf(.53f * stride) : witness ? -.36f : 0);
    Vector2 forward = facing(turn);
    float floorY = p->coast ? .02f : .137f;
    if (p->fall || p->returning || p->passage) {
        int ix = floorf(p->pos.x / 64), iz = floorf(p->pos.y / 64);
        bool sidewalk = ix >= -3 && ix < 3 && iz >= -3 && iz < 3 && !plaza(ix, iz) &&
                        fabsf(p->pos.x - 64 * ix - 32) < 23 && fabsf(p->pos.y - 64 * iz - 32) < 23;
        floorY = sidewalk ? .137f : .02f;
    }
    StreetFrame f = {P(p->pos.x, floorY, p->pos.y), P(-forward.y * unit, 0, forward.x * unit),
                     P(forward.x * unit, 0, forward.y * unit), unit, P(0, 1, 0)};
    StreetFrame ground = f;
    float lift = 0, spread = 0, kick = 0, brace = 0, fold = 0;
    if (p->fall) {
        // Pivot about the pelvis. The road stays fixed below the shadow while
        // all garment panels, sleeves and facial features follow the rig.
        int age = p->fall - 1;
        float t = Clamp((float)age / p->air, 0, 1);
        float hard = (p->air - 16) / 41.f;
        float getUp = settle((age - p->rise) / 46.f);
        float sit = settle((age - p->rise) / 28.f);
        float recoil = Clamp((age - p->air) / 12.f, 0, 1);
        float slap = sinf(PI * recoil);
        float pitch = (p->air >= 38 ? 1.5f : -.5f) * PI * settle(t) + sit * PI * .5f;
        pitch += .22f * slap + .39f * sinf(PI * getUp);
        float s = sinf(pitch), c = cosf(pitch);
        lift = (.3f + hard * 2.18f) * 4 * t * (1 - t) + (.047f + .17f * hard) * slap;
        kick = sinf(PI * t);
        fold = sinf(PI * getUp);
        spread = settle(t * 4) * (1 - getUp);
        brace = settle(t * 3) * (1 - sit);
        f.up = P(s * forward.x, c, s * forward.y);
        f.z = P(c * forward.x * unit, -s * unit, c * forward.y * unit);
        float center = Lerp(hip, .222f, settle(t)) + (hip - .222f) * getUp;
        f.base = Vector3Subtract(P(p->pos.x, floorY + center * unit + lift, p->pos.y),
                                 Vector3Scale(f.up, hip * unit));
    }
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
        coat = (Color[]){INK,       C(88213c), C(d78837), C(26b8aa),
                         C(6756b5), C(1c2441), C(191d33), C(34415a)}[p->role];
        if (p->role == 1) {
            hair = C(23131b);
            denim = C(191c2c);
            skin = C(c88462);
        }
        if (p->role == 3) {
            coat = C(176069);
            hair = C(7b3829);
        }
    }
    if (closeup)
        dress(f, hip, lean, breadth, coat, denim, skin, p->role, breath);
    else {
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
                limb(joint(f, 0, hip + .01f, .153f), joint(f, 0, hip + .438f, lean + breadth),
                     .011f, .011f, trim);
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
        if (p->fall) {
            float pedal = sinf(p->fall * .31f + phase);
            ankle += spread * (.035f + (.18f + .13f * pedal) * kick) + fold * .38f;
            offset = Lerp(offset, .02f + kick * (.18f + .29f * pedal), spread) + .19f * fold;
            flight = Lerp(flight, .24f + kick * (.53f + .22f * pedal), spread) + fold * .65f;
        }
        float footSide = j * (.097f + .081f * spread + .13f * kick);
        Vector3 foot = joint(f, footSide, ankle, offset);
        Vector3 thigh = joint(f, j * .091f, hip, 0);
        if (closeup) {
            float shift = mica ? .032 : 0;
            thigh = joint(f, j * .086 + shift, hip, 0);
            Vector3 knee = joint(f, j * .089 + .5 * shift, .49 * (hip + ankle) + .074 * flight,
                                 offset * .48 + .046 + .157 * flight + .089 * action);
            Vector3 calf = Vector3Lerp(knee, foot, .31);
            weave(thigh, knee, .091 * unit, .056 * unit, denim);
            DrawSphereEx(knee, .056 * unit, 6, 10, textile(denim));
            weave(knee, calf, .055 * unit, .06 * unit, denim);
            weave(calf, foot, .06 * unit, .036 * unit, denim);
            Color shoe = mica ? C(141320) : hair;
            weave(foot, Vector3Lerp(foot, knee, .32), .049 * unit, .052 * unit, shoe);
            weave(foot, joint(f, footSide, ankle - .036, offset + .143), .054 * unit, .041 * unit,
                  shoe);
        } else if (detail) {
            float bend = .083f + .157f * flight + .089f * action;
            Vector3 knee =
                joint(f, j * .101f, .5f * (hip + ankle) + .074f * flight, offset * .48f + bend);
            limb(thigh, knee, .096f, .074f, denim);
            limb(knee, foot, .072f, .047f, denim);
            limb(foot, joint(f, footSide, ankle - .023f, .163f + offset), .069f, .056f,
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
        if (p->fall) {
            float flap = kick * sinf(phase + .22f * p->fall);
            Vector3 flare = joint(f, j * (breadth + .21f), hip + .284f + .18f * kick + .084f * flap,
                                  .042f + .14f * kick);
            Vector3 palm = joint(f, j * (breadth + .404f), hip + .14f + .49f * kick + .143f * flap,
                                 .063f + .29f * kick);
            elbow = Vector3Lerp(elbow, flare, brace);
            hand = Vector3Lerp(hand, palm, brace);
            hand = Vector3Lerp(hand, joint(ground, j * .312f, .114f, .122f), fold);
            elbow = Vector3Lerp(elbow, joint(ground, j * .343f, .36f, -.044f), fold);
        }
        if (witness) {
            // Jun keeps a hand on the document bag while talking.
            shoulder = joint(f, j * breadth, hip + .426 - j * .009 + breath, lean);
            elbow = joint(f, j * .202, hip + .159, .083);
            hand = j > 0 ? joint(f, .075, hip + .389 + .01 * sinf(stride), .209)
                         : joint(f, -.18, hip - .069, .19);
        } else if (mica) {
            shoulder = joint(f, j * breadth, hip + .428 + j * .013 + breath, lean);
            float g = p->gesture;
            elbow = joint(f, j > 0 ? .229 : -.28, hip + (j > 0 ? .176 : .203),
                          j > 0 ? .035 + .088 * g : -.084);
            hand = j > 0 ? joint(f, .121 + .041 * sinf(stride * .6), hip + .212 + g * .126,
                                 .25 + .082 * g)
                         : joint(f, -.14, hip + .076, .089);
        } else if (p->role && p->gesture > 0 && j == 1) {
            float g = p->gesture;
            Vector3 offer =
                joint(f, .18f + .08f * sinf(stride), hip + .43f + .135f * cosf(stride), .63f);
            hand = Vector3Lerp(hand, offer, g);
            elbow = Vector3Lerp(elbow, joint(f, .28f, hip + .27f, .316f), g);
            if (!closeup && p->role <= 5 && g > .58f) {
                DrawCube(Vector3Add(hand, P(0, .057, 0)), .16, .093, .087, textile(C(162431)));
                DrawCube(Vector3Add(hand, P(0, .107, 0)), .118, .014, .066, SEA);
            }
        } else if (p->flinch)
            hand = joint(f, j * .146f, hip + .673f, lean + .117f);
        else if (umbrella && j > 0)
            hand = joint(f, .24f, hip + .21f, .229f);
        if (closeup)
            jacketArm(f, shoulder, elbow, hand, coat, skin, j, j > 0 && mica);
        else if (detail) {
            limb(shoulder, elbow, .082f, .064f, coat);
            limb(elbow, hand, .064f, .043f, style == 0 ? skin : coat);
            DrawSphereEx(hand, .055f, p->role ? 6 : 3, p->role ? 9 : 5, textile(skin));
        } else
            limb(shoulder, hand, .073f, .048f, coat);
    }
    float y = hip + .687f, z = lean + .04f;
    if (closeup) {
        StreetFrame head = f;
        head.base = joint(f, 0, hip + .686 + breath, lean + .036);
        float swivel = mica      ? -.27 + .083 * sinf(.67 * stride)
                       : witness ? .321 + .09 * sinf(stride * .65)
                                 : .065 * sinf(stride * .5);
        head.x = Vector3Scale(Vector3RotateByAxisAngle(f.x, f.up, -swivel), .69f);
        head.z = Vector3Scale(Vector3RotateByAxisAngle(f.z, f.up, -swivel), .78f);
        head.scale *= .804f;
        contactHead(head, p, 0, 0, skin, hair, coat);
    } else {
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
                limb(joint(f, 0, y - .14f, z - .067f), joint(f, 0, y + .066f, z - .04f), .154f,
                     .128f, hair);
            if (style == 4)
                DrawSphereEx(joint(f, 0, y + .15f, z - .106f), .087f, 4, 6, textile(hair));
            if (style == 1) {
                limb(joint(f, 0, y + .043f, z), joint(f, 0, y + .184f, z), .152f, .108f, coat);
                limb(joint(f, 0, y + .067f, z + .052f), joint(f, 0, y + .081f, z + .052f), .153f,
                     .152f, coat);
            }
            if (nearby) {
                for (int j = -1; j <= 1; j += 2) {
                    DrawSphereEx(joint(f, j * .046f, y - .005f, z + .114f), .013f, 3, 4, INK);
                    DrawSphereEx(joint(f, j * .116f, y - .024f, z), .027f, 3, 4, textile(skin));
                    limb(joint(f, j * .028f, y + .017f, z + .116f),
                         joint(f, j * .067f, y + .026f, z + .102f), .007f, .006f, hair);
                }
                limb(joint(f, 0, y + .014f, z + .109f), joint(f, 0, y - .039f, z + .144f), .012f,
                     .022f, skin);
                limb(joint(f, -.031f, y - .073f, z + .114f),
                     joint(f, .031f, y - .073f + (p->role ? .009f * sinf(stride * 4) : 0),
                           z + .114f),
                     .007f, .007f, C(763f43));
            }
        }
    }
    if (detail || (p->fall && !mirror)) {
        int rings = spread > .05f ? 2 : 0;
        for (int k = -rings; k <= rings; k++) {
            Vector3 base = joint(ground, 0, .005f, .31f * k * spread);
            float radius = (.29f - .046f * abs(k)) / (1 + .22f * lift);
            limb(base, Vector3Add(base, P(0, .004f, 0)), radius, radius, C(151628));
        }
        if (p->fall) {
            // Fans of rainwater at first contact and again on landing.
            float t = p->fall - 1;
            if (t >= p->air)
                t -= p->air;
            for (int k = 0; k < 15 && t < 18; k++) {
                float a = k * 2.4f + p->twist;
                float u = t / (10 + 8 * seed(id + k));
                if (u >= 1)
                    continue;
                float r = .16f + u * (.43f + seed(k + id + 38) * .85f);
                Vector3 drop = joint(ground, cosf(a) * r, u * (1 - u) * (.32f + seed(id + k * 12)),
                                     sinf(a) * r);
                Vector3 streak = P(.085f * cosf(a), .072f * (1 - 2 * u), .085f * sinf(a));
                limb(drop, Vector3Add(drop, streak), .019f * (1 - u), .004f,
                     k % 3 ? C(7ebacc) : MILK);
            }
        }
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
        if (!p->coast && !p->passage && !p->fall && !p->returning &&
            Vector2DotProduct(Vector2Subtract(eye, p->center), p->normal) < 18.9f)
            continue;
        crowdPerson(p, sqrtf(d2), mirror);
    }
}
