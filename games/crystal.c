#define STYLE 2
#define SHOWCASE 4
#define NAME "CRYSTAL DEPTHS"
#define RULE "Pulse near each gold spire. Evade the red sentries."
#define TIP "Pulse within 5 m. Steer through three pink gems to turbocharge."
#define MOVE "Turn"
#define PRIMARY "Thrust"
#define SECONDARY "Pulse"
#define PROMPT "Dive"
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})
enum { COUNT = 9 };
static const Vector2 deposits[COUNT] = {{0, 3},  {-14, -5}, {-16, -16}, {6, -21}, {14, -9},
                                        {20, 8}, {9, 17},   {-12, 15},  {-2, -12}};
static Vector2 hull, velocity, source;
static float yaw, steer;
static int treasures, streak, turbo, boosts, buffer;
static Vector2 stream[3];
static int perfect, fuel, shield, grace, pulse, stun[8], harvest, flash;
static int foeCount(void) { return difficulty == EASY ? 3 : difficulty == ARCADE ? 5 : 8; }
static Vector2 foe(int i) {
    int index = 1 + i % (COUNT - 1);
    float a = i * 4.1f + tick * (.019f + .004f * (i % 3));
    if (difficulty == REMIX && (i % 2))
        a = -a;
    float r = 1;
    // Later sentries close ranks and sweep across the final approach.
    if (index == harvest && harvest >= 3 && difficulty != EASY)
        r = .76f + .34f * sinf(a * 1.87f);
    return Vector2Add(deposits[index], V(5.7f * r * cosf(a), 4.2f * r * sinf(a)));
}
static Vector2 goal(void) { return deposits[harvest < COUNT ? harvest : COUNT - 1]; }
static void reset(void) {
    hull = V(0, 17);
    velocity = source = V(0, 0);
    yaw = steer = 0;
    shield = difficulty == EASY ? 6 : difficulty == ARCADE ? 4 : 3;
    fuel = (int[]){7200, 5400, 4200, 3300}[difficulty];
    treasures = streak = turbo = boosts = buffer = 0;
    perfect = pulse = flash = harvest = grace = score = 0;
    for (int i = 0; i < 8; i++)
        stun[i] = 0;
}
// Thread a curved path from the actual pulse position toward the next spire.
static void scatter(void) {
    treasures = 0;
    Vector2 dir = Vector2Subtract(goal(), hull);
    Vector2 normal = Vector2Normalize(V(-dir.y, dir.x));
    float shape = 1.33f * sinf(harvest * 4.7f + .48f);
    for (int i = 0; i < 3; i++) {
        float q = .20f + .19f * i;
        stream[i] = Vector2Add(
            hull, Vector2Add(Vector2Scale(dir, q), Vector2Scale(normal, sinf(q * PI) * shape)));
    }
}
static void step(void) {
    if (turbo)
        turbo--;
    if (buffer)
        buffer--;
    if (pressed(B, KEY_X))
        buffer = 9;
    if (pulse)
        pulse--;
    if (flash)
        flash--;
    if (grace)
        grace--;
    steer = Lerp(steer, axis(0), .23f);
    yaw += steer * .046f;
    float power = down(A, KEY_SPACE) ? 1 : -axis(1) * .6f;
    float speed = (turbo ? .294f : .205f) * power;
    velocity =
        Vector2Lerp(velocity, V(speed * sinf(yaw), -speed * cosf(yaw)), turbo ? .136f : .096f);
    hull = Vector2ClampValue(Vector2Add(hull, velocity), 0, 24);
    float range = Vector2Distance(hull, goal());
    if (harvest && treasures != 7) {
        for (int i = 0; i < 3; i++) {
            if ((treasures & (1 << i)) || Vector2Distance(hull, stream[i]) > 1.75f)
                continue;
            treasures |= 1 << i;
            score += 150;
            ping(7 + i);
            spray(V(400, 284), ROSE, 10);
            if (treasures == 7) {
                score += 550;
                turbo = 58;
                boosts++;
                ping(11);
            }
        }
    }
    if (!pulse && buffer) {
        buffer = 0;
        source = hull;
        pulse = 66;
        ping(3);
        if (range <= 5) {
            streak++;
            score += 1000 - 80 * (int)range + 125 * (streak - 1);
            flash = 54;
            perfect = range <= 2;
            if (perfect) {
                score += 500;
                fuel += 180;
                if (shield < 6)
                    shield++;
            }
            harvest++;
            ping(8);
            spray(V(400, 202), SUN, 45);
            if (harvest == COUNT) {
                score += fuel + shield * 500;
                finish("CAVERN RESONANCE", true);
                return;
            }
            scatter();
        }
    }
    for (int i = 0; i < foeCount(); i++) {
        if (stun[i])
            stun[i]--;
        float dist = Vector2Distance(hull, foe(i));
        if (pulse == 66 && dist <= 8)
            stun[i] = 165;
        if (!grace && !stun[i] && dist < 1.86f) {
            streak = turbo = 0;
            shield--;
            grace = 96;
            ping(0);
            velocity = Vector2Scale(velocity, -.46f);
            if (!shield) {
                finish("HULL BREACHED", false);
                return;
            }
        }
    }
    if (--fuel <= 0)
        finish("OUT OF OXYGEN", false);
}
static float fraction(unsigned k) {
    k ^= k >> 16;
    k *= 0x7feb352d;
    k ^= k >> 15;
    k *= 0x846ca68b;
    k ^= k >> 16;
    return (k >> 8) * (1.f / 16777216.f);
}
static void column(Vector3 a, Vector3 b, float r, float top, int facets, Color color) {
    DrawCylinderEx(a, b, r, top, facets, color);
    a.y = -a.y;
    b.y = -b.y;
    DrawCylinderEx(a, b, r, top, facets, color);
}
static void gem(Vector3 a, Vector3 b, float r, Color c) {
    unsigned k = (unsigned)(3500 + 23 * a.x + 31 * a.z);
    float cut = .52f + .34f * fraction(k);
    Vector3 middle = Vector3Lerp(a, b, cut);
    int sides = 4 + (int)(fraction(k + 8) * 5);
    float shoulder = r * (.47f + fraction(k + 1) * .56f);
    column(a, middle, r, shoulder, sides, c);
    column(middle, b, shoulder, 0, sides, c);
}
static void cavern(float t) {
    DrawCube(P(0, 25, 0), 125, 4, 125, Fade(C(130e30), .46f));
    Color ore[] = {C(3961ff), C(13f4da), C(d953ff), C(8bd6ff), C(8f5aff)};
    for (int i = 0; i < 55; i++) {
        unsigned k = 731 * i + 400;
        float a = i * 2.399963f, r = 33 + fraction(k) * 5;
        float x = cosf(a) * r, z = sinf(a) * r;
        float radius = 4 + fraction(k + 7) * 4;
        Color rock = Fade(ColorLerp(C(100e29), C(192848), fraction(k + 1)), .46f);
        column(P(x, 0, z), P(x * 1.26f, 24, z * 1.26f), radius, radius * 2, 8, rock);
        for (int j = 0; j < 5; j++) {
            unsigned id = k + 3 + j * 19;
            float size = 1 + fraction(id) * 4;
            float dx = x * .92f + fraction(id + 1) * 5 - 2.5f,
                  dz = z * .92f + fraction(id + 2) * 5 - 2.5f;
            column(P(dx, 0, dz), P(dx, 1 + fraction(id + 3) * 9, dz), size, size * .7f, 6, rock);
            DrawCylinderEx(P(dx, 23, dz), P(dx * 1.05f, 7 + fraction(id + 13) * 12, dz * 1.05f),
                           size * 1.57f, .13f, 6, rock);
        }
        if (i == 4 || i == 18 || i == 39 || i == 52 || i == 15) {
            for (int u = -10; u < 10; u++) {
                float m = .67f + fraction(k + u + 13) * .048f;
                float ox = x * m - sinf(a) * u * .21f, oz = z * m + cosf(a) * u * .21f;
                column(P(ox, 0, oz), P(ox * 1.18f, 16 + fraction(k + u) * 4, oz * 1.18f), .23f,
                       .18f, 5, Fade(WHITE, .24f));
                DrawSphereEx(P(ox, .32f + .2f * sinf(t * 9 + u), oz), .83f, 4, 6,
                             Fade(WHITE, .24f));
            }
        } else if (fraction(k + 13) > .23f) {
            Color c = Fade(ore[(int)(fraction(k + 27) * 5)], .74f);
            for (int j = 0; j < 4 + (int)(fraction(k + 22) * 7); j++) {
                unsigned id = k + j * 804;
                float size = .24f + fraction(id) * (1.1f + .64f * fraction(k + 4));
                float dx = cosf(a) * (25 + fraction(id + 1) * 4) + sinf(a) * cosf(id) * 3;
                float dz = sinf(a) * (25 + fraction(id + 1) * 4) - cosf(a) * cosf(id) * 3;
                gem(P(dx, 0, dz),
                    P(dx + 6 * fraction(id + 2) - 3, size * 6 + fraction(id + 11) * 3,
                      dz + 6 * fraction(id + 6) - 3),
                    size, c);
            }
        }
        for (int j = 0; j < 2; j++) {
            float m = 1 + fraction(k + j + 4) * .4f;
            DrawCylinderEx(P(x * .45f, 25, z * .45f),
                           P(x * .38f * m, 10 + fraction(k + j + 6) * 12, z * .38f * m), 3 * m, 0,
                           7, rock);
        }
    }
    for (int i = 0; i < 240; i++) {
        float x = 52 * fraction(i + 531) - 26, z = 52 * fraction(i * 8 + 180) - 26;
        float y = fmodf(13 * fraction(i + 799) + .38f * t, 13);
        DrawSphereEx(P(x + .63f * sinf(t * .7f + i), y, z), .023f + .031f * fraction(i * 57), 3, 4,
                     i % 3 ? SEA : MILK);
    }
}
static Vector3 localPt(float x, float y, float z) {
    return P(hull.x + x * cosf(yaw) + z * sinf(yaw), y, hull.y + x * sinf(yaw) - z * cosf(yaw));
}
static void craft(float t) {
    float h = .47f + .052f * sinf(t * 4);
    Color brass = C(b67338), steel = C(304164);
    float thrust = Vector2Length(velocity) * 4.87f;
    Color engine = ColorLerp(C(24c9fa), MILK, thrust * .56f);
    if (turbo) {
        engine = Fade(C(ff619c), 1);
        for (int dir = -1; dir <= 1; dir += 2)
            for (int i = 0; i < 17; i++) {
                float q = fmodf(fraction(i * 163) + t * 2.2f, 1);
                float angle = i * 2.4f + t * 6;
                float dx = (.82f + q * .44f) * dir + .18f * cosf(angle);
                float dy = h + .16f * sinf(angle);
                DrawCylinderEx(localPt(dx, dy, -1.33f - q * 2.6f),
                               localPt(dx, dy, -2.11f - q * 2.6f), .075f * (1 - q), .005f, 5,
                               i % 3 ? engine : MILK);
            }
    }
    // Engine collar, ceramic heat shield and inset turbine blades.
    DrawCylinderEx(localPt(0, h, -1.24f), localPt(0, h, -1.38f), .54f, .55f, 20, steel);
    DrawCylinderEx(localPt(0, h, -1.39f), localPt(0, h, -1.46f), .46f, .45f, 20, C(91b6c6));
    DrawCylinderEx(localPt(0, h, -1.47f), localPt(0, h, -1.48f), .42f, .43f, 20, C(131833));
    for (int i = 0; i < 12; i++) {
        float a = i * PI / 6;
        DrawSphereEx(localPt(.49f * cosf(a), h + .49f * sinf(a), -1.4f), .037f, 3, 5, SUN);
        a += t * 6;
        DrawCylinderEx(localPt(.23f * cosf(a), h + .23f * sinf(a), -1.5f),
                       localPt(.41f * cosf(a + .35f), h + .41f * sinf(a + .35f), -1.49f), .064f,
                       .04f, 5, steel);
    }
    DrawCylinderEx(localPt(0, h, -1.51f), localPt(0, h, -1.61f), .279f, .24f, 16, engine);
    DrawCylinderEx(localPt(0, h, -1.62f),
                   localPt(0, h, -1.72f - thrust * (.72f + .1f * sinf(t * 46))), .177f, .016f, 12,
                   MILK);
    for (int i = 0; i < 40 && thrust > .18f; i++) {
        float q = fmodf(t * 3 + fraction(i), 1);
        float ang = i * 2.4f;
        float r = .14f + q * .19f;
        DrawSphereEx(localPt(cosf(ang) * r, h + sinf(ang) * r, -1.63f - q * thrust * 1.51f),
                     .043f * (1 - q), 3, 5, engine);
    }
    DrawCylinderEx(localPt(0, h, -1.28f), localPt(0, h + .06f, 1.5f), .56f, .16f, 9, brass);
    DrawCylinderEx(localPt(0, h + .13f, -.51f), localPt(0, h + .27f, 1.05f), .44f, .13f, 10, steel);
    DrawSphereEx(localPt(0, h + .43f, .12f), .46f, 12, 22, C(176fa3));
    for (int a = 0; a < 6; a++) {
        float g = -1.06f + a * .091f;
        DrawCylinderEx(localPt(-.225f, h + .49f, g), localPt(.225f, h + .49f, g), .046f, .046f, 6,
                       a % 2 ? steel : INK);
    }
    for (int j = -1; j <= 1; j += 2) {
        DrawCylinderEx(localPt(.39f * j, h + .38f, -1.13f), localPt(.39f * j, h + .34f, .28f),
                       .051f, .062f, 8, C(8fabbc));
        DrawCylinderEx(localPt(.86f * j, h + .16f, -.51f), localPt(1.16f * j, h + .89f, -1.12f),
                       .185f, .042f, 6, steel);
        DrawSphereEx(localPt(1.16f * j, h + .89f, -1.12f), .073f, 4, 7, j == 1 ? ROSE : SEA);
        Vector3 left = localPt(.82f * j, h, -1.1f);
        DrawCylinderEx(left, localPt(.33f * j, h, .57f), .19f, .26f, 7, steel);
        DrawCylinderEx(left, localPt(.78f * j, h + .45f, -1.38f), .14f, .061f, 6, brass);
        DrawCylinderEx(left, localPt(.82f * j, h, 1.14f), .29f, .018f, 8, brass);
        DrawCylinderEx(left, localPt(.82f * j, h, -1.22f), .254f, .233f, 8, steel);
        DrawCylinderEx(localPt(.82f * j, h, -1.23f), localPt(.82f * j, h, -1.31f), .19f, .18f, 8,
                       SEA);
        for (int m = 0; m < 16; m++) {
            float q = fmodf(t * 1.72f + m * .0625f, 1);
            float wake = thrust * 3.89f;
            if (wake < .1f)
                break;
            DrawSphereEx(localPt((.82f + q * (.9f + fraction(m) * .24f)) * j,
                                 .03f + q * (1 - q) * fraction(m), -1.32f - wake * q),
                         .105f * (1 - q), 3, 6, SEA);
        }
    }
}
static void pulseFx(float t) {
    if (pulse > 31) {
        float q = (66 - pulse) / 35.f;
        for (int i = 0; i < 70; i++) {
            float a = i * 2.399963f;
            float r = .17f + q * (10.84f + fraction(i) * 1.45f);
            float h = .12f + (1 - q) * (.18f + fraction(i + 100) * .72f);
            Vector3 root = P(source.x + cosf(a) * r, .06f, source.y + sinf(a) * r);
            Vector3 tip = Vector3Add(root, P(-.46f * cosf(a), h, -.46f * sinf(a)));
            DrawCylinderEx(root, tip, .082f * (1 - q), .004f, 4, i % 4 ? SEA : MILK);
        }
    }
    if (flash && harvest) {
        Vector2 p = deposits[harvest - 1];
        float q = 1 - flash / 54.f;
        for (int i = 0; i < 65; i++) {
            float a = i * 2.39996f;
            float r = (3.4f + fraction(i + 77) * 3.25f) * q;
            float h = .083f + (1 - q) * (fraction(i + 51) * 3 + q * (7 + 13 * fraction(i)));
            Vector3 base = P(p.x + r * cosf(a), h, p.y + r * sinf(a));
            Vector3 axis =
                P(.37f * sinf(t * 11 + i), .57f * cosf(t * 8 + i), .47f * sinf(t * 9 + i));
            Color c = i % 3 ? SUN : perfect ? ROSE : SEA;
            DrawCylinderEx(base, Vector3Add(base, Vector3Scale(axis, 1 - q)), .144f * (1 - q), 0, 4,
                           c);
            DrawCylinderEx(base, Vector3Subtract(base, Vector3Scale(axis, .61f * (1 - q))),
                           .144f * (1 - q), 0, 4, c);
        }
    }
    if (!harvest || harvest >= COUNT)
        return;
    for (int i = 0; i < 3; i++) {
        if (treasures & (1 << i))
            continue;
        Vector2 m = stream[i];
        float a = t * 3 + i;
        Vector3 center = P(m.x, .91f + .22f * sinf(a), m.y);
        for (int k = -1; k <= 1; k += 2)
            column(center, Vector3Add(center, P(.11f * cosf(a) * k, .61f * k, .11f * sinf(a) * k)),
                   .34f, 0, 5, C(ff2276));
        for (int k = 0; k < 8; k++) {
            float angle = a + k * .785398f;
            DrawSphereEx(Vector3Add(center, P(.47f * cosf(angle), .12f * cosf(angle + a),
                                              .47f * sinf(angle))),
                         .043f, 3, 4, MILK);
        }
    }
}
static void sonar(Vector2 target) {
    Vector2 center = V(710, 366);
    DrawCircleV(center, 62, Fade(INK, .79f));
    DrawRing(center, 60, 61, 0, 360, 48, Fade(SEA, .73f));
    DrawRing(center, 23, 24, 0, 360, 32, Fade(SEA, .38f));
    DrawTriangle(V(710, 357), V(704, 372), V(716, 372), MILK);
    for (int i = -4; i < foeCount(); i++) {
        if (i < 0 && i != -4 && (!harvest || (treasures & (1 << (i + 3)))))
            continue;
        Vector2 delta = Vector2Subtract(i == -4 ? target : i < 0 ? stream[i + 3] : foe(i), hull);
        float d = Vector2Length(delta);
        if (i != -4 && d > 19)
            continue;
        Vector2 point = Vector2Rotate(Vector2ClampValue(Vector2Scale(delta, 3), 0, 54), -yaw);
        point = Vector2Add(point, center);
        if (i == -4)
            star(point.x, point.y, 7, SUN);
        else if (i < 0)
            star(point.x, point.y, 4, C(ff76cf));
        else {
            DrawCircleV(point, 4, stun[i] ? GRAY : ROSE);
            if (!stun[i] && d < 8)
                DrawRing(point, 6, 7, 0, 360, 14, ROSE);
        }
    }
}
static void render(void) {
    static Shader basin;
    static int loc[5];
    if (!basin.id) {
        basin = LoadShader("basin.vs", "basin.fs");
        const char *names[] = {"eye", "beacon", "ship", "sound", "t"};
        for (int i = 0; i < 5; i++)
            loc[i] = GetShaderLocation(basin, names[i]);
    }
    float t = mode == TITLE ? GetTime() : tick / 60.f;
    Vector3 eye = localPt(0, 4.3f, -6.4f);
    if (mode == TITLE)
        eye = localPt(-3.35f + .45f * sinf(t * .4f), 2.24f, -4.65f);
    Vector2 target = goal();
    Camera3D cam = {eye, localPt(0, 1.14f, 5.8f), P(0, 1, 0), 60, CAMERA_PERSPECTIVE};
    if (mode == TITLE)
        cam.target = localPt(-.12f, -.19f, 3.51f);
    if (turbo)
        cam.fovy += 6 * sinf(PI * turbo / 58.f);
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(basin);
    Vector3 coords[] = {eye, P(target.x, harvest, target.y), localPt(0, .5f, 0),
                        P(source.x, source.y, pulse > 31 ? (66 - pulse) * .34f : 0)};
    for (int i = 0; i < 4; i++)
        SetShaderValue(basin, loc[i], &coords[i], SHADER_UNIFORM_VEC3);
    SetShaderValue(basin, loc[4], &t, SHADER_UNIFORM_FLOAT);
    cavern(t);
    for (int i = 0; i < harvest; i++) {
        Vector2 origin = deposits[i];
        float grow = i == harvest - 1 ? 1 - flash / 54.f : 1;
        for (int j = 0; j < 17; j++) {
            float a = j * 2.39996f + t * .55f;
            float r = 1 + fraction(i * 53 + j);
            Vector3 anchor = P(origin.x + cosf(a) * r, .04f, origin.y + sinf(a) * r);
            DrawSphereEx(anchor, .081f, 4, 6, SEA);
            Vector3 rising =
                P(origin.x + cosf(a) * r * .7f, grow * fmodf(t * 2 + fraction(i * 17 + j) * 12, 12),
                  origin.y + sinf(a) * r * .7f);
            DrawSphereEx(rising, .105f, 4, 6, SEA);
        }
    }
    for (int i = harvest; i < COUNT; i++) {
        Vector2 p = deposits[i];
        float scale = i == harvest ? 1 : .48f;
        Color c = i == harvest ? SUN : Fade(C(81b3ec), .74f);
        for (int j = 0; j < 6; j++) {
            float a = j * 2.4f + t * .35f;
            gem(P(p.x, 0, p.y),
                P(p.x + scale * .93f * cosf(a), scale * (1.48f + .47f * sinf(j)),
                  p.y + scale * .93f * sinf(a)),
                .27f * scale, c);
        }
        gem(P(p.x, 0, p.y), P(p.x, scale * 3.92f, p.y), scale * .63f, c);
        if (i == harvest) {
            for (int j = 0; j < 12; j++) {
                float a = t + j * PI / 6;
                DrawSphereEx(
                    P(p.x + cosf(a) * 1.47f, 2.51f + sinf(a * 2) * .5f, p.y + sinf(a) * 1.47f),
                    .12f, 4, 7, MILK);
            }
        }
    }
    for (int i = 0; i < foeCount(); i++) {
        Vector2 p = foe(i);
        float h = .86f + sinf(i + t * 3) * .14f;
        Color c = stun[i] ? C(698395) : C(ff193c);
        for (int j = 0; j < 7; j++) {
            float a = t * 3 + j * PI * 2 / 7;
            DrawCylinderEx(P(p.x, h, p.y), P(p.x + cosf(a), h + sinf(a * 2) * .71f, p.y + sinf(a)),
                           .29f, .014f, 5, c);
        }
        DrawSphereEx(P(p.x, h, p.y), .54f, 6, 9, C(4c143e));
        DrawCylinderEx(P(p.x, h - .094f, p.y), P(p.x, h + .099f, p.y), .58f, .58f, 11, c);
    }
    pulseFx(t);
    DrawPlane(P(0, 0, 0), V(175, 175), Fade(BLUE, .08f));
    craft(t);
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (hideHud())
        return;
    sonar(target);
    float distance = Vector2Distance(target, hull);
    float a = atan2f(target.x - hull.x, hull.y - target.y) - yaw;
    if (grace > 80)
        DrawRectangle(0, 0, 800, 450, Fade(ROSE, .19f));
    pill(16, 15, 174, 45, Fade(INK, .87f));
    text(TextFormat("SPIRES   %d/%d", harvest, COUNT), 104, 28, 18, SUN);
    for (int i = 0; i < shield; i++)
        star(35 + 22 * i, 76, 9, SEA);
    pill(620, 15, 165, 45, Fade(INK, .87f));
    text(TextFormat("AIR   %02d:%02d", fuel / 3600, fuel / 60 % 60), 702, 28, 18,
         fuel > 900 ? MILK : ROSE);
    pill(326, 18, 148, 40, Fade(INK, .83f));
    text(TextFormat("%02d m", (int)ceilf(distance)), 418, 27, 18, MILK);
    Vector2 c = V(355, 38), f = V(sinf(a), -cosf(a));
    DrawRing(c, 12, 14, 0, 360, 28, SEA);
    line(c, Vector2Add(c, Vector2Scale(f, 14)), 4, SUN);
    DrawCircleV(Vector2Add(c, Vector2Scale(f, 13)), 3.5f, SUN);
    if (distance < 5 && !pulse) {
        pill(322, 365, 156, 34, INK);
        wcHint(345, 382, 24, WC_EAST, "", "Pulse");
    } else if (pulse) {
        pill(340, 386, 120, 9, INK);
        pill(343, 388, 2 + (66 - pulse) * 1.69f, 5, SEA);
    }
    if (turbo)
        text("GEM RUSH   +1000", 400, 78, 21, C(ff99df));
    else if (flash)
        text(perfect ? "PERFECT   +3s" : "SPIRE TUNED", 400, 78, 21, SUN);
    if (streak > 1) {
        pill(195, 19, 54, 36, Fade(INK, .8f));
        text(TextFormat("x%d", streak), 222, 28, 18, SUN);
    }
    if (harvest && harvest < COUNT) {
        pill(17, 377, 111, 59, Fade(INK, .75f));
        for (int i = 0; i < 3; i++)
            star(38 + i * 28, 395, 10, treasures & (1 << i) ? C(ff71be) : Fade(MILK, .37f));
    }
    if (harvest)
        text(TextFormat("%06d", score), 73, 413, 16, MILK);
}
