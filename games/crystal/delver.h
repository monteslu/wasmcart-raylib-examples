#pragma once
// The explorer's coordinates: x = right, y = height above the feet,
// z = facing. The gait phase advances by distance rather than clock time.
static float boots, bob, pitchDelver, heroYaw;
static Vector3 bone(float x, float y, float z) {
    z += pitchDelver * y;
    return P(hull.x + x * cosf(heroYaw) + z * sinf(heroYaw), boots + y + bob,
             hull.y + x * sinf(heroYaw) - z * cosf(heroYaw));
}
static Color cloth(Color c) { return Fade(c, .923f); }
static void mantle(float t, float gait, float speed) {
    Vector3 prev[10];
    for (int i = 0; i <= 8; i++) {
        float f = i * .125f;
        Vector3 row[10];
        for (int j = 0; j < 10; j++) {
            float u = (j - 4.5f) / 4.5f;
            float flutter = sinf(t * 4.2f + u * 3.7f - 5 * f);
            float z = -.411f - f * (.42f + .82f * speed) + .094f * flutter + .21f * u * u;
            float y = 2.033f - f * (1.26f - .31f * speed) + f * (.119f * flutter + .22f * fabsf(u));
            float x =
                u * (.43f + .37f * f) + .133f * f * sinf(t * 3.1f - 2.9f * f) + .061f * f * gait;
            row[j] = bone(x, y, z);
            if (i && j) {
                Color c = cloth(i == 7 ? C(dd8346) : j % 3 ? C(b62b3f) : C(92213d));
                tablet(prev[j - 1], prev[j], row[j], row[j - 1], c);
            }
            if (i >= 3 && i <= 6 && (j == i + 1 || j == 8 - i)) {
                int index = j < 5 ? j + 1 : j - 1;
                if (i > 4)
                    index = j < 5 ? j - 1 : j + 1;
                link3(row[j], prev[index], .026f, .026f, SUN);
            }
            if (i && (j == 0 || j == 9))
                link3(prev[j], row[j], .022f, .024f, SUN);
        }
        for (int j = 0; j < 10; j++)
            prev[j] = row[j];
    }
}
static void hood(float t) {
    Color indigo = cloth(C(20386a)), clasp = C(c28234);
    Vector3 base = bone(0, 2.48f, .023f);
    DrawSphereEx(base, .61f, 15, 24, indigo);
    DrawCylinderEx(bone(0, 2.62f, -.15f), bone(.08f, 2.82f, -.75f), .478f, .111f, 13, indigo);
    ball(bone(.08f, 2.82f, -.755f), .128f, SUN);
    // Recessed face, brow and twin tapering lantern eyes.
    DrawSphereEx(bone(0, 2.415f, .245f), .478f, 13, 20, cloth(C(08091e)));
    for (int side = -1; side <= 1; side += 2) {
        float s = side;
        float blink = fmodf(t + .4f, 4.34f) < .118f ? .018f : .102f;
        link3(bone(s * .159f, 2.43f - blink, .694f), bone(s * .159f, 2.43f + blink, .694f), .05f,
              .058f, SEA);
        ball(bone(s * .159f, 2.43f + blink, .697f), .051f, MILK);
        Vector3 prev = bone(0, 2.716f, .59f);
        for (int k = 1; k <= 15; k++) {
            float a = k * .174f;
            Vector3 q = bone(s * .519f * sinf(a), 2.427f + .413f * cosf(a) - .118f * expf(-a * 4),
                             .519f + .086f * cosf(a) - .256f * sinf(a) * sinf(a));
            link3(prev, q, .038f, .036f, clasp);
            prev = q;
        }
        ball(bone(s * .508f, 2.4f, .307f), .112f, clasp);
        link3(bone(s * .52f, 2.43f, .29f), bone(s * .711f, 2.78f, -.084f), .102f, .009f, clasp);
        link3(bone(s * .529f, 2.37f, .29f), bone(s * .731f, 2.57f, -.137f), .078f, .009f, SUN);
        Vector3 top = bone(0, 3.089f, -.01f);
        for (int i = 1; i <= 12; i++) {
            float a = i * .133f;
            Vector3 q = bone(s * .16f * sinf(a), 2.484f + .619f * cosf(a), .60f * sinf(a));
            link3(top, q, .018f, .018f, C(ce9831));
            top = q;
        }
    }
    for (int j = -1; j <= 1; j += 2)
        link3(bone(0, 2.82f, .553f), bone(0, 2.82f + j * .173f, .572f), .109f, 0, SEA);
}
static void armament(Vector3 hand, float strike, float t) {
    Color bronze = C(b87933);
    if (weapon == HARPOON) {
        Vector3 barrel = bone(.62f, 1.39f, 1.78f + strike * .49f);
        link3(hand, barrel, .122f, .078f, C(632d35));
        Vector3 tip =
            Vector3Add(barrel, Vector3Scale(Vector3Normalize(Vector3Subtract(barrel, hand)), .73f));
        link3(barrel, tip, .172f, .005f, SUN);
        for (int j = -1; j <= 1; j += 2)
            link3(tip, Vector3Add(barrel, Vector3Subtract(bone(.31f * j, 0, -.15f), bone(0, 0, 0))),
                  .048f, .107f, SEA);
        return;
    }
    Vector3 pommel = bone(mode == TITLE ? .412f : .72f, .51f, .26f);
    Vector3 upper =
        Vector3Add(hand, Vector3Scale(Vector3Normalize(Vector3Subtract(hand, pommel)), .95f));
    link3(pommel, upper, .071f, .073f, cloth(C(482137)));
    link3(Vector3Lerp(pommel, upper, .79f), upper, .112f, .121f, bronze);
    ball(pommel, .095f, bronze);
    Vector3 core = Vector3Add(upper, P(0, .318f, 0));
    Color rune = weapon == SAWS ? ROSE : SEA;
    for (int j = -1; j <= 1; j += 2)
        link3(core, Vector3Add(core, P(0, j * (.25f + strike * .17f), 0)), .18f + strike * .11f, 0,
              rune);
    for (int j = 0; j < 5; j++) {
        float a = j * 2 * PI / 5 + t;
        link3(upper, Vector3Add(core, P(cosf(a) * .245f, .14f, sinf(a) * .245f)), .043f, 0, SUN);
    }
}
static void delver(float t) {
    float speed = mode == TITLE ? 0 : Clamp(actualPace / .172f, 0, 1);
    float roll = turbo ? sinf(PI * turbo / 12.f) : 0;
    float gait = sinf(footPhase) * speed;
    float strike = cooldown ? powf(Clamp(cooldown / (float)weaponDelay(), 0, 1), 3) : 0;
    heroYaw = mode == TITLE ? -2.94f + .116f * sinf(t * .74f) : yaw;
    boots = groundLevel(hull);
    bob = .044f * sinf(t * 3) + fabsf(gait) * .097f + roll * .49f;
    pitchDelver = .076f * speed + .187f * roll;
    Color steel = C(637d9c), leather = cloth(C(5d3442)), metal = C(c2873b),
          tunic = cloth(C(175276));
    if (grace > 0 && tick % 12 < 4)
        tunic = ROSE;
    for (int s = -1; s <= 1; s += 2) {
        float lift = fmaxf(0, s * cosf(footPhase)) * speed;
        Vector3 hip = bone(s * .24f, 1.09f, 0);
        Vector3 ankle =
            bone(s * .285f, .203f + lift * .289f, s * (gait * .589f + .094f) - roll * .33f);
        ankle.y -= bob - roll * .49f;
        Vector3 knee =
            Vector3Add(Vector3Lerp(hip, ankle, .47f),
                       Vector3Subtract(bone(.041f * s, 0, .226f + lift * .16f), bone(0, 0, 0)));
        link3(hip, knee, .204f, .136f, cloth(C(21203e)));
        ball(knee, .172f, steel);
        link3(knee, ankle, .159f, .128f, leather);
        link3(Vector3Lerp(knee, ankle, .184f), Vector3Lerp(knee, ankle, .323f), .178f, .165f,
              metal);
        Vector3 toe = Vector3Add(ankle, Vector3Subtract(bone(0, -.046f, .244f), bone(0, 0, 0)));
        link3(ankle, toe, .173f, .14f, cloth(C(312039)));
        ball(toe, .14f, metal);
        Vector3 sole = Vector3Add(ankle, P(0, -.129f, 0));
        link3(sole, Vector3Add(toe, P(0, -.09f, 0)), .097f, .089f, cloth(C(1d1526)));
        Vector3 shoulder = bone(.432f * s, 1.832f, 0);
        Vector3 elbow = bone(s * (mode == TITLE ? .757f : .615f), 1.436f, -.089f - s * gait * .27f);
        Vector3 hand = bone(s * (mode == TITLE ? .871f : .697f), 1.29f + strike * .267f,
                            .43f - s * gait * .246f + strike * .419f);
        link3(shoulder, elbow, .183f, .153f, tunic);
        ball(elbow, .164f, leather);
        link3(elbow, hand, .175f, .107f, steel);
        link3(Vector3Lerp(elbow, hand, .68f), Vector3Lerp(elbow, hand, .82f), .151f, .146f, metal);
        ball(hand, .161f, leather);
        ball(shoulder, .257f, steel);
        link3(shoulder, Vector3Add(shoulder, P(0, .071f, 0)), .282f, .291f, metal);
        if (s > 0)
            armament(hand, strike, t);
        else {
            Vector3 face = Vector3Add(hand, Vector3Subtract(bone(-.174f, 0, .235f), bone(0, 0, 0)));
            link3(hand, face, .314f, .422f, metal);
            Vector3 hub = Vector3Lerp(hand, face, 1.12f);
            link3(face, hub, .371f, .341f, tunic);
            ball(hub, .142f, armored() ? SUN : resonant() ? SEA : steel);
        }
    }
    link3(bone(0, .88f, 0), bone(0, 1.956f, 0), .421f, .523f, tunic);
    link3(bone(0, 1.12f, 0), bone(0, 1.291f, 0), .48f, .481f, leather);
    ball(bone(0, 1.213f, .47f), .117f, SUN);
    // A chest sling follows the curved tunic. Hanging key plates and a
    // split tabard keep the silhouette readable even at dungeon distance.
    Vector3 buckle = bone(-.326f, 1.899f, .442f);
    for (int j = 1; j <= 12; j++) {
        float f = j / 12.f;
        float x = -.326f + .663f * f;
        Vector3 p = bone(x, 1.899f - .638f * f, sqrtf(.288f - x * x) - .032f * f);
        link3(buckle, p, .071f, .071f, leather);
        if (j == 3 || j == 4 || j == 9)
            ball(p, .078f, metal);
        buckle = p;
    }
    for (int s = -1; s <= 1; s += 2) {
        Vector3 pouch = bone(s * .448f, 1.11f, .202f);
        link3(pouch, Vector3Add(pouch, P(0, .233f, 0)), .143f, .136f, cloth(C(693a29)));
        ball(bone(s * .468f, 1.211f, .341f), .038f, SUN);
        for (int i = 0; i < 4; i++) {
            float a = i * .39f + .041f, b = a + .37f;
            Vector3 p = bone(s * .467f * sinf(a), 1.132f, .463f * cosf(a));
            Vector3 q = bone(s * .467f * sinf(b), 1.132f, .463f * cosf(b));
            Vector3 u = bone(s * .545f * sinf(a), .785f, .54f * cosf(a));
            Vector3 v = bone(s * .545f * sinf(b), .788f, .54f * cosf(b));
            tablet(p, q, v, u, cloth(C(214a75)));
            link3(u, v, .018f, .018f, metal);
        }
    }
    if (turbo) {
        for (int i = 0; i < 28; i++) {
            float a = i * 2.4f, f = fmodf(fraction(i * 51) + t * 3.6f, 1);
            float r = .47f + .53f * fraction(i * 13 + 73);
            Vector3 point = bone(cosf(a) * r, 1.22f + sinf(a) * r, -.4f - f * 3.28f);
            link3(point, bone(cosf(a) * r, 1.22f + sinf(a) * r, -1.1f - f * 3.46f), .063f * (1 - f),
                  .001f,
                  armored() ? SUN
                  : i % 3   ? ROSE
                            : MILK);
        }
    }
    mantle(t, gait, speed);
    hood(t);
    link3(bone(0, 1.91f, 0), bone(0, 2.12f, 0), .57f, .49f, cloth(C(c72c3d)));
    ball(bone(-.26f, 2.016f, .495f), .123f, SUN);
}
// Steps stay fixed to the floor after the delver runs past them. Foam breaks
// away in the direction of each boot, while damp stone briefly catches a print.
static void trails(void) {
    for (int i = 0; i < 9; i++) {
        Footfall f = steps[i];
        float a = (tick - f.time) / 29.f;
        if (a < 0 || a >= 1)
            continue;
        float height = groundLevel(f.print);
        Vector3 p = heightAt(f.print, fmaxf(.018f, height + .014f));
        if (height > .016f) {
            Vector3 heel = Vector3Add(p, P(-sinf(f.heading) * .184f, 0, .184f * cosf(f.heading)));
            link3(heel, p, .071f * (1 - a), .115f * (1 - a), cloth(C(193c53)));
            continue;
        }
        for (int j = 0; j < 19; j++) {
            float angle = j * (PI * 2 / 19);
            float r = .12f + .823f * a;
            Vector3 point = Vector3Add(p, P(cosf(angle) * r, 0, sinf(angle) * r));
            Vector3 tail = Vector3Add(p, P(cosf(angle + .28f) * r, 0, sinf(angle + .28f) * r));
            if (fraction(j * 61 + i) > .3f)
                link3(point, tail, .031f * (1 - a), .027f * (1 - a), C(7ec0d5));
            if (a > .64f || j % 2)
                continue;
            float b = a / .64f;
            float splash = fraction(377 * i + j);
            float h = 2.39f * b * (1 - b) * (.6f + splash);
            Vector3 drop =
                Vector3Add(p, P(f.side * b * (.6f + splash) * cosf(angle), h, b * sinf(angle)));
            link3(drop, Vector3Add(drop, P(.076f * b * cosf(angle), .125f * (1 - b), 0)),
                  .046f * (1 - b), .018f, j % 3 ? SEA : MILK);
        }
    }
}
