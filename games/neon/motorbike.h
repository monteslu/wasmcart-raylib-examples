#pragma once
// Roll the frame about the tyre contact line. Slow steering turns the forks,
// fast steering shifts the rider's weight into the corner.
static float bikeTilt, forkAngle, bikeSpin;
static Color bikeEnamel, bikeSteel, bikeRubber, bikeSuit, bikePearl;
static float leanAngle(void) { return steer * Clamp(fabsf(motor) / 18, 0, 1) * .57f; }
static void bikeCamera(Camera3D *cam);
static Vector2 pulseGrip(void) { return V(553 - 18 * steer, 284 + 11 * steer); }
// Muzzle is resolved independently of draw order for the EMP arc.
static Vector3 bikeMuzzle(void) {
    // In helmet view unproject the barrel tip into the camera basis. This
    // keeps the moving EMP arc attached as lean and boost change the FOV.
    if (cockpitMode()) {
        Camera3D cam = {0};
        bikeCamera(&cam);
        Vector3 f = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
        Vector3 right = Vector3Normalize(Vector3CrossProduct(f, cam.up));
        Vector3 up = Vector3CrossProduct(right, f);
        float scale = tanf(.5f * DEG2RAD * cam.fovy) / 225;
        Vector2 uv = pulseGrip();
        Vector3 bump = Vector3Add(Vector3Scale(right, (uv.x - 400) * scale),
                                  Vector3Scale(up, (225 - uv.y) * scale));
        return Vector3Add(cam.position, Vector3Add(f, bump));
    }
    float lean = leanAngle();
    float x = .264f * cosf(lean) + 1.152f * sinf(lean);
    float y = 1.152f * cosf(lean) - .264f * sinf(lean);
    Vector2 f = facing(heading);
    return P(driver.x + f.x * 1.12f - x * f.y, y, driver.y + f.y * 1.12f + x * f.x);
}
static Vector3 cyclePoint(float x, float y, float z) {
    return local(x * cosf(bikeTilt) + y * sinf(bikeTilt), y * cosf(bikeTilt) - x * sinf(bikeTilt),
                 z);
}
static void bikeStrut(Vector3 a, Vector3 b, float r, Color c) { DrawCylinderEx(a, b, r, r, 8, c); }
static Vector3 hubPoint(int ax, float x, float r, float a) {
    float s = sinf(a) * r;
    float turn = ax < 0 ? forkAngle : 0;
    return cyclePoint(x * cosf(turn) - s * sinf(turn), .338f + r * cosf(a),
                      ax * .783f + x * sinf(turn) + s * cosf(turn));
}
static void cycleWheel(int ax, bool close) {
    int n = close ? 30 : 14;
    float w = ax > 0 ? .122f : .083f;
    // A rounded tread crown, cast alloy split spokes and two floating discs.
    for (int s = -1; s <= 1; s += 2) {
        Vector3 axle = hubPoint(ax, s * w, 0, 0);
        for (int i = 0; i < 4; i++) {
            float a = i * PI / 8, b = (i + 1) * PI / 8;
            DrawCylinderEx(hubPoint(ax, s * w * sinf(a), 0, 0), hubPoint(ax, s * w * sinf(b), 0, 0),
                           .234f + .104f * cosf(a), .234f + .104f * cosf(b), n, bikeRubber);
        }
        DrawCylinderEx(axle, hubPoint(ax, s * (w + .006f), 0, 0), .239f, .229f, n, bikeEnamel);
        DrawCylinderEx(hubPoint(ax, s * (w + .006f), 0, 0), hubPoint(ax, s * (w + .009f), 0, 0),
                       .219f, .219f, n, bikeRubber);
        if (!close)
            continue;
        for (int i = 0; i < 6; i++) {
            float a = bikeSpin + i * PI / 3;
            for (int j = -1; j <= 1; j += 2)
                DrawCylinderEx(hubPoint(ax, s * (w + .015f), .055f, a),
                               hubPoint(ax, s * (w + .013f), .226f, a + .16f + j * .18f), .018f,
                               .009f, 5, bikeSteel);
        }
        float d = s * (w + .024f);
        bikeStrut(hubPoint(ax, d, 0, 0), hubPoint(ax, d + s * .007f, 0, 0), .134f, bikeSteel);
        for (int i = 0; i < 12; i++)
            DrawSphereEx(hubPoint(ax, d + s * .008f, .106f, bikeSpin + i * PI / 6), .012f, 3, 4,
                         bikeRubber);
        bikeStrut(axle, hubPoint(ax, s * .202f, 0, 0), .046f, bikeRubber);
        bikeStrut(hubPoint(ax, s * .202f, 0, 0), hubPoint(ax, s * .211f, 0, 0), .027f, bikeSteel);
        for (int k = 0; k < 17; k++) {
            float a = bikeSpin + k * (2 * PI / 17);
            bikeStrut(hubPoint(ax, 0, .338f, a), hubPoint(ax, s * w * .68f, .311f, a + .081f),
                      .006f, finishCoat(C(4b4356), 251));
        }
    }
}
// A longitudinal loft. The tails, tank and fairing share a crease line.
static void fairing(void) {
    static const float stations[][4] = {
        {-1.11f, .78f, .84f, .083f},   {-.94f, .734f, .97f, .229f},   {-.676f, .71f, 1.09f, .26f},
        {-.43f, .206f, 1.021f, .306f}, {-.19f, .148f, 1.034f, .291f}, {.032f, .148f, .904f, .229f},
        {.25f, .235f, .829f, .164f},   {.47f, .665f, .876f, .174f},   {.67f, .801f, .934f, .194f},
        {.92f, .88f, .97f, .148f},     {1.05f, .93f, .952f, .06f}};
    for (int s = -1; s <= 1; s += 2) {
        Vector3 prev[7] = {0};
        for (int k = 0; k < 11; k++) {
            const float *p = stations[k];
            float z = p[0], y = p[1], h = p[2] - y, w = s * p[3];
            Vector3 row[] = {cyclePoint(0, y, z),
                             cyclePoint(w * .78f, y + .082f * h, z),
                             cyclePoint(w * .91f, y + .35f * h, z),
                             cyclePoint(w, y + .74f * h, z),
                             cyclePoint(w * .984f, y + .82f * h, z),
                             cyclePoint(w * .61f, y + .99f * h, z),
                             cyclePoint(0, y + h, z)};
            for (int j = 0; j < 7; j++) {
                if (k && j) {
                    Color shade = j < 3 ? bikeRubber : j == 4 ? bikePearl : bikeEnamel;
                    if (j >= 5 && k >= 6 && k <= 8)
                        shade = bikeSuit;
                    if (j >= 5 && k <= 2)
                        shade = finishCoat(C(09253d), 253);
                    quad(prev[j - 1], prev[j], row[j], row[j - 1], shade);
                }
            }
            for (int j = 0; j < 7; j++)
                prev[j] = row[j];
        }
        lamp(cyclePoint(s * .038f, .805f, -1.111f), cyclePoint(s * .224f, .87f, -.965f), .03f,
             C(ceffff));
        lamp(cyclePoint(0, .925f, 1.055f), cyclePoint(s * .163f, .956f, .925f), .032f, C(ff1546));
        lamp(cyclePoint(0, .883f, 1.008f), cyclePoint(s * .148f, .916f, .891f), .012f, C(ff7335));
    }
}
static void biker(bool close) {
    float speed = Clamp(fabsf(motor) / 38, 0, 1);
    float tuck = .13f * speed;
    float shift = .21f * bikeTilt;
    Vector3 hip = cyclePoint(0, .922f, .29f);
    Vector3 neck = cyclePoint(shift, 1.396f - tuck, -.067f - tuck);
    Vector3 shoulder = Vector3Lerp(hip, neck, .79f);
    DrawCylinderEx(hip, shoulder, .144f, .204f, 15, bikeSuit);
    DrawSphereEx(hip, .17f, 8, 11, bikeRubber);
    DrawSphereEx(shoulder, .189f, 7, 13, bikeSuit);
    bikeStrut(Vector3Lerp(hip, neck, .79f), neck, .11f, bikeRubber);
    for (int s = -1; s <= 1; s += 2) {
        Vector3 thigh = cyclePoint(s * .141f, .891f, .252f);
        Vector3 knee = cyclePoint(s * .319f + shift * .32f, .65f, -.117f);
        Vector3 ankle = cyclePoint(s * .258f, .362f, .244f);
        float rest = Clamp(1 - fabsf(motor) * .56f, 0, 1);
        if (s < 0)
            ankle = Vector3Lerp(ankle, cyclePoint(-.396f, .122f, .054f), rest);
        DrawCylinderEx(thigh, knee, .119f, .09f, 9, bikeSuit);
        DrawSphereEx(knee, .104f, 6, 8, bikeRubber);
        DrawCylinderEx(knee, ankle, .092f, .072f, 8, bikeRubber);
        bikeStrut(
            ankle,
            Vector3Add(ankle, Vector3Subtract(cyclePoint(0, -.047f, -.146f), cyclePoint(0, 0, 0))),
            .074f, bikeRubber);
        bikeStrut(Vector3Lerp(knee, ankle, .31f), Vector3Lerp(knee, ankle, .43f), .098f, bikePearl);
        Vector3 joint =
            Vector3Add(shoulder, Vector3Subtract(cyclePoint(.181f * s, 0, 0), cyclePoint(0, 0, 0)));
        Vector3 elbow = cyclePoint(.351f * s + shift, 1.073f - tuck, -.04f);
        Vector3 fist = cyclePoint(.337f * s, 1.043f, -.426f);
        bikeStrut(shoulder, joint, .119f, bikeSuit);
        DrawSphereEx(joint, .114f, 6, 8, bikePearl);
        DrawCylinderEx(joint, elbow, .098f, .07f, 9, bikeSuit);
        bikeStrut(Vector3Lerp(joint, elbow, .33f), Vector3Lerp(joint, elbow, .52f), .099f,
                  bikeEnamel);
        DrawSphereEx(elbow, .081f, 5, 8, bikeRubber);
        DrawCylinderEx(elbow, fist, .089f, .055f, 10, bikeSuit);
        bikeStrut(Vector3Lerp(elbow, fist, .67f), Vector3Lerp(elbow, fist, .78f), .072f, bikePearl);
        DrawSphereEx(fist, .073f, 6, 9, bikeRubber);
        // Reflective shoulder chevrons curve over a separate back protector.
        Vector3 crest = cyclePoint(shift * .48f, 1.285f - tuck * .58f, .269f - tuck * .59f);
        Vector3 spine = cyclePoint(shift * .39f, 1.181f - tuck * .44f, .374f - tuck * .44f);
        Vector3 wing =
            cyclePoint(s * .192f + shift * .72f, 1.36f - tuck * .8f, .095f - tuck * .76f);
        bikeStrut(crest, wing, .017f, bikePearl);
        bikeStrut(spine, Vector3Add(wing, P(0, -.058f, 0)), .014f, bikeEnamel);
    }
    // Wraparound mirror shield with recessed gasket and painted crown.
    float h = 1.57f - tuck, z = -.16f - tuck;
    Vector3 centre = cyclePoint(shift, h, z);
    DrawSphereEx(centre, .199f, close ? 16 : 7, close ? 22 : 10, finishCoat(C(454965), 254));
    DrawSphereEx(cyclePoint(shift, h - .024f, z - .039f), .192f, 11, 17,
                 finishCoat(C(033755), 253));
    for (int i = 0; i < 20; i++) {
        float a = -1.41f + i * .15f, b = a + .15f;
        bikeStrut(cyclePoint(shift, h + .204f * cosf(a), z + .204f * sinf(a)),
                  cyclePoint(shift, h + .204f * cosf(b), z + .204f * sinf(b)), .024f, bikeEnamel);
    }
    for (int side = -1; side <= 1; side += 2) {
        // Fine reflective piping frames the amber stripe. Smoke the rear
        // diffuser and keep the marker lamp clear of the painted shell.
        for (int i = 0; i < 10; i++) {
            float a = .283f + .15f * i, b = a + .15f;
            bikeStrut(cyclePoint(shift + .036f * side, h + .199f * cosf(a), z + .199f * sinf(a)),
                      cyclePoint(shift + .036f * side, h + .199f * cosf(b), z + .199f * sinf(b)),
                      .0055f, bikePearl);
        }
        bikeStrut(cyclePoint(shift + .06f * side, h - .045f, z + .189f),
                  cyclePoint(shift + .145f * side, h + .031f, z + .136f), .021f, bikeRubber);
    }
    lamp(cyclePoint(shift - .091f, h - .037f, z + .205f),
         cyclePoint(shift + .091f, h - .037f, z + .205f), .008f, C(ff1546));
}
static void motorbike(float x, float z, float yaw, bool mounted) {
    bool close = mounted || Vector2Distance(driver, V(x, z)) < 16;
    carX = x;
    carZ = z;
    carSin = sinf(yaw);
    carCos = cosf(yaw);
    roll = 0;
    bikeTilt = mounted ? leanAngle() : -.185f;
    forkAngle = mounted ? steer * (.31f - .27f * Clamp(fabsf(motor) / 11, 0, 1)) : -.15f;
    bikeEnamel = finishCoat(C(c85a17), 254);
    bikePearl = finishCoat(C(8f96a8), 254);
    bikeRubber = finishCoat(C(1a1a2b), 251);
    bikeSuit = finishCoat(C(344058), 251);
    bikeSteel = finishCoat(C(95a5ac), 252);
    static int lastWheel;
    if (mounted && lastWheel != tick) {
        bikeSpin = fmodf(bikeSpin - motor / (60 * .338f), 2 * PI);
        lastWheel = tick;
    }
    for (int band = 0; band < 4; band++) {
        float width = .55f - .095f * band, length = 1.49f - .119f * band, y = .012f + .003f * band;
        for (int i = 0; i < 20; i++) {
            float a = i * PI / 10, b = a + PI / 10;
            DrawTriangle3D(local(0, y, 0), local(cosf(b) * width, y, sinf(b) * length),
                           local(cosf(a) * width, y, sinf(a) * length),
                           Fade(C(030516), .073f + .11f * band));
        }
    }
    fairing();
    for (int s = -1; s <= 1; s += 2) {
        cycleWheel(s, close);
        Vector3 front = hubPoint(-1, .157f * s, 0, 0);
        Vector3 top = cyclePoint(.154f * s, 1.017f, -.47f);
        bikeStrut(front, top, .032f, bikeSteel);
        bikeStrut(Vector3Lerp(front, top, .3f), top, .043f, finishCoat(C(f58b16), 254));
        bikeStrut(cyclePoint(.174f * s, .34f, .795f), cyclePoint(.18f * s, .413f, .109f), .051f,
                  bikeSuit);
        bikeStrut(cyclePoint(.14f * s, .41f, .131f), cyclePoint(.177f * s, .84f, .68f), .028f,
                  bikeSteel);
        bikeStrut(cyclePoint(.18f * s, .41f, .131f), cyclePoint(.299f * s, .41f, .131f), .022f,
                  bikeSteel);
        bikeStrut(top, cyclePoint(s * .439f, 1.043f, -.4f), .025f, bikeRubber);
        bikeStrut(top, cyclePoint(s * .416f, 1.186f, -.62f), .014f, bikeSteel);
        bikeStrut(cyclePoint(.382f * s, 1.18f, -.62f), cyclePoint(.474f * s, 1.211f, -.62f), .047f,
                  bikeRubber);
        bikeStrut(cyclePoint(.381f * s, 1.18f, -.593f), cyclePoint(.469f * s, 1.211f, -.593f), .03f,
                  bikeSteel);
        bikeStrut(cyclePoint(.236f * s, .31f, .144f), cyclePoint(.239f * s, .52f, .536f), .04f,
                  bikeSteel);
        Vector3 pipe = cyclePoint(.237f * s, .669f, .931f);
        DrawCylinderEx(cyclePoint(.234f * s, .462f, .465f), pipe, .059f, .087f, 10, bikeSuit);
        bikeStrut(pipe, cyclePoint(.237f * s, .674f, .943f), .084f, bikeSteel);
        bikeStrut(pipe, cyclePoint(.237f * s, .681f, .96f), .064f, bikeRubber);
        if (mounted && boostPower > .04f) {
            float f = boostPower * (.77f + .21f * sinf(tick * 1.61f + s));
            DrawCylinderEx(cyclePoint(.237f * s, .681f, .96f),
                           cyclePoint(.237f * s, .73f, .99f + f), .057f, .003f, 9, lit(SEA));
        }
    }
    if (!mounted)
        bikeStrut(cyclePoint(-.14f, .4f, 0), cyclePoint(-.38f, -.065f, .33f), .018f, bikeSteel);
    // Shoulder-trigger pulse launcher and its three insulated barrel bands.
    bikeStrut(cyclePoint(.264f, 1.052f, -.562f), cyclePoint(.264f, 1.152f, -1.12f), .076f,
              bikeRubber);
    for (int i = 0; i < 3; i++) {
        float f = i * .132f, h = 1.087f + .024f * i;
        bikeStrut(cyclePoint(.264f, h, -.736f - f), cyclePoint(.264f, h + .008f, -.78f - f), .08f,
                  i == 2 ? lit(SEA) : bikeSteel);
    }
    if (mounted) {
        biker(true);
        if (bikeFire > 8)
            DrawCylinderEx(bikeMuzzle(), cyclePoint(.264f, 1.37f, -2.03f), .152f, .011f, 10,
                           lit(SEA));
        for (int i = 0; i < 92 && fabsf(motor) > 7; i++) {
            float a = elapsed * 4 + seed(i);
            float t = a - floorf(a), s = i % 2 ? -1 : 1;
            float u = s * (.07f + .41f * t * seed(i + 75)),
                  v = .04f + 1.85f * t * (1 - t) * seed(7 * i);
            DrawTriangle3D(local(u, v, .89f + 2 * t), local(u + .007f, v + .023f, .89f + 2 * t),
                           local(u + .021f, v, .97f + 2 * t), Fade(MILK, .57f * (1 - t)));
        }
    }
}
static void bikeCamera(Camera3D *cam) {
    float lean = leanAngle();
    Vector2 forward = facing(heading + arc(course - heading) * .083f),
            side = V(-forward.y, forward.x);
    float v = Clamp(fabsf(motor) / 42, 0, 1);
    cam->position = P(driver.x + side.x * lean, 1.51f - .134f * v + .009f * sinf(elapsed * 37) * v,
                      driver.y + side.y * lean);
    cam->target = Vector3Add(cam->position, P(16 * forward.x, -.89f, 16 * forward.y));
    cam->up = P(side.x * lean * .42f, 1, side.y * lean * .42f);
    cam->fovy = 68 + 9 * v + 5 * boostPower;
}
// The same camera basis used for the EMP muzzle drives the yoke, hoses
// and rider. Keep the two gauge faces in screen space for legibility.
static void shellMesh(Vector3 center, Vector3 right, Vector3 up, Vector3 ahead, float w, float h,
                      float d, float r, Color color);
static Vector3 visorEye, visorRight, visorUp, visorAhead;
static float visorScale;
static Vector3 yoke(float x, float y, float z) {
    Vector3 offset = Vector3Add(Vector3Scale(visorRight, (x - 400) * visorScale),
                                Vector3Scale(visorUp, (225 - y) * visorScale));
    return Vector3Add(visorEye, Vector3Scale(Vector3Add(visorAhead, offset), z));
}
static void yokeHousing(float x, float y, float z, float w, float h, float d, float r, Color c) {
    float k = z * visorScale;
    shellMesh(yoke(x, y, z), visorRight, visorUp, visorAhead, k * w, k * h, k * d, k * r, c);
}
// Crimped braided hoses under the brake levers.
static void brakeHose(Vector3 a, Vector3 b, Vector3 end, Color hose, Color crimp) {
    Vector3 p = a;
    for (int i = 1; i <= 14; i++) {
        float t = i / 14.f;
        Vector3 q = Vector3Lerp(Vector3Lerp(a, b, t), Vector3Lerp(b, end, t), t);
        float r = i == 1 || i == 14 ? .008f : .004f;
        smoothTube(p, q, r, r, 8, r > .005 ? crimp : hose);
        p = q;
    }
}
static void handlebar(float x, float y, int s) {
    Color leather = finishCoat(C(191f30), 249), carbon = finishCoat(C(11172a), 251);
    Color alloy = finishCoat(C(b0bdce), 252), brass = finishCoat(C(d6802d), 254);
    Color shell = finishCoat(C(64758b), 254), fabric = finishCoat(C(354465), 249);
    Vector3 clamp = yoke(x - 112 * s, y + 35, .68), perch = yoke(x - 66 * s, y - 6, .635);
    Vector3 end = yoke(x + 67 * s, y + 9, .57);
    smoothTube(clamp, perch, .02, .019, 16, alloy);
    smoothTube(perch, end, .026, .023, 20, carbon);
    smoothTube(end, yoke(x + 73 * s, y + 9, .561), .023, .019, 18, brass);
    for (int j = 0; j < 3; j++) {
        float t = .86f + j * .044f;
        smoothTube(Vector3Lerp(perch, end, t), Vector3Lerp(perch, end, t + .023), .025, .025, 16,
                   leather);
    }
    brakeHose(yoke(x - 81 * s, y - 8, .64), yoke(x - 134 * s, y - 50, .79),
              yoke(x - 184 * s, y + 19, .71), carbon, alloy);
    brakeHose(yoke(x - 60 * s, y + 14, .64), yoke(x - 98 * s, y + 68, .57),
              yoke(x - 175 * s, y + 54, .60), leather, brass);
    Vector3 elbow = yoke(x - 24 * s, y - 56, .701), tip = yoke(x + 67 * s, y - 36, .64);
    smoothTube(perch, elbow, .014, .008, 14, shell);
    smoothTube(elbow, tip, .008, .006, 14, alloy);
    smoothOrb(tip, .011, 7, 12, alloy);
    yokeHousing(x - 67 * s, y, .594, 17, 22, 8, 8, carbon);
    yokeHousing(x - 66 * s, y - 8, .567, 11, 6, 4, 3, lit(s > 0 ? ROSE : SEA));
    for (int i = 0; i < 2; i++)
        yokeHousing(x - 67 * s, y + 6 + 8 * i, .57, 8, 2, 3, 2, i ? brass : shell);
    // Leather sleeve, cinch, thumb saddle and armoured metacarpals.
    Vector3 palm = yoke(x + 2 * s, y + 1, .524), wrist = yoke(x + 55 * s, y + 56, .459),
            arm = yoke(x + 145 * s, y + 163, .348);
    smoothTube(wrist, arm, .052, .082, 22, leather);
    smoothTube(palm, wrist, .055, .051, 22, fabric);
    smoothOrb(palm, .054, 12, 18, leather);
    for (int i = 0; i < 4; i++) {
        float t = .63 + i * .105;
        smoothTube(Vector3Lerp(palm, wrist, t), Vector3Lerp(palm, wrist, t + .077), .055, .054, 16,
                   i == 2 ? brass : carbon);
    }
    smoothTube(yoke(x - 4 * s, y + 26, .49), yoke(x - 41 * s, y + 8, .545), .022, .015, 12,
               leather);
    smoothOrb(yoke(x - 41 * s, y + 8, .545), .015, 7, 11, carbon);
    for (int i = 0; i < 4; i++) {
        float u = x + s * (i * 19 - 30), bend = (i - 1.25f) * (i - 1.25f);
        Vector3 pad = yoke(u - 5 * s, y - 27 + 3 * bend, .615);
        Vector3 joint = yoke(u - 3 * s, y - 43 + 3 * bend, .553);
        Vector3 knuckle = yoke(u, y - 16 + 1.7 * bend, .502);
        Vector3 base = yoke(u + 15 * s, y + 11, .49);
        smoothTube(pad, joint, .013, .016, 12, leather);
        smoothOrb(joint, .016, 6, 10, fabric);
        smoothTube(joint, knuckle, .016, .015, 14, leather);
        smoothTube(knuckle, base, .016, .014, 14, fabric);
        smoothOrb(knuckle, .0165, 7, 12, shell);
        smoothTube(Vector3Lerp(joint, knuckle, .18), Vector3Lerp(joint, knuckle, .6), .017, .016,
                   14, shell);
        smoothTube(Vector3Lerp(joint, knuckle, .65), Vector3Lerp(joint, knuckle, .73), .016, .016,
                   12, brass);
    }
    for (int j = 0; j < 3; j++) {
        Vector3 a = yoke(x - (8 - 5 * j) * s, y + 7 + 9 * j, .467),
                b = yoke(x + (32 + 4 * j) * s, y - 1 + 10 * j, .467);
        smoothTube(a, b, .006, .004, 10, j == 1 ? brass : carbon);
    }
}
static Vector2 dashPivot(void) {
    float speed = Clamp(fabsf(motor) / 49, 0, 1);
    return V(400 - steer * 15, 376 + speed * (5 + 1.34f * sinf(elapsed * 47)));
}
static void bikeCockpit(Camera3D cam) {
    visorEye = cam.position;
    visorAhead = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    visorRight = Vector3Normalize(Vector3CrossProduct(visorAhead, cam.up));
    visorUp = Vector3CrossProduct(visorRight, visorAhead);
    visorScale = tanf(.5f * DEG2RAD * cam.fovy) / 225;
    Vector2 pivot = dashPivot();
    float x = pivot.x, y = pivot.y;
    Color carbon = finishCoat(C(151934), 251), chrome = finishCoat(C(a1bace), 252);
    Color iron = finishCoat(C(465573), 254), copper = finishCoat(C(e86718), 254);
    yokeHousing(x, y + 23, .777, 146, 64, 19, 41, carbon);
    yokeHousing(x, y + 14, .724, 106, 72, 14, 33, iron);
    yokeHousing(x, y + 14, .687, 99, 68, 11, 29, carbon);
    yokeHousing(x + 49, y - 4, .637, 43, 48, 6, 11, iron);
    smoothTube(yoke(x - 32, y - 11, .696), yoke(x - 32, y - 11, .608), .118, .108, 48, chrome);
    smoothTube(yoke(x - 32, y - 11, .608), yoke(x - 32, y - 11, .601), .106, .105, 48, carbon);
    yokeHousing(x, y + 131, .562, 165, 81, 12, 57, copper);
    yokeHousing(x, y + 134, .536, 121, 79, 10, 49, carbon);
    for (int s = -1; s <= 1; s += 2) {
        handlebar(x + s * 238, y - 17 + s * steer * 19, s);
        float u = x + s * 118, v = y + 21;
        smoothTube(yoke(u, v, .746), yoke(u, v, .598), .078, .059, 32, iron);
        smoothTube(yoke(u, v, .598), yoke(u, v, .586), .059, .056, 32, chrome);
        smoothTube(yoke(u, v, .586), yoke(u, v, .578), .046, .044, 24, carbon);
        smoothTube(yoke(u, v, .578), yoke(u, v, .561), .031, .029, 6, copper);
        smoothTube(yoke(u, v, .561), yoke(u, v, .559), .016, .016, 6, carbon);
        for (int i = 0; i < 6; i++) {
            Vector2 p = polarDash(u, v, i * PI / 3, 22);
            smoothOrb(yoke(p.x, p.y, .571), .0036, 5, 8, chrome);
        }
    }
    Vector2 m = pulseGrip();
    Vector3 muzzle = bikeMuzzle(), base = yoke(m.x + 50, m.y + 87, .582);
    smoothTube(base, muzzle, .044, .052, 24, iron);
    for (int j = 0; j < 7; j++) {
        float t = j * .14;
        smoothTube(Vector3Lerp(base, muzzle, t), Vector3Lerp(base, muzzle, t + .06), .057, .057, 22,
                   j == 1 || j == 6 ? lit(SEA) : carbon);
    }
    smoothTube(yoke(m.x + 36, m.y + 93, .574), yoke(m.x - 13, m.y + 4, .997), .007, .006, 12,
               chrome);
}
static void bikeHands(void) {
    Vector2 pivot = dashPivot();
    float x = pivot.x, y = pivot.y;
    Color amber = C(d47829);
    Vector2 muzzle = pulseGrip();
    float u = muzzle.x, v = muzzle.y;
    if (bikeFire > 8) {
        DrawCircleGradient(muzzle, 90, SEA, BLANK);
        for (int i = 0; i < 9; i++) {
            Vector2 ray = polarDash(u, v, PI * (1 + i * .12f), 44 + 81 * seed(tick * 11 + i));
            line(muzzle, ray, 1.85f, Fade(MILK, .92f));
        }
    }

    dial(x - 32, y - 11, Clamp(revTarget / 166, 0, 1), 2, SEA);
    pill(x + 15, y - 47, 73, 85, C(253e4d));
    pill(x + 18, y - 44, 67, 79, C(05121f));
    text(TextFormat("%03d", (int)(fabsf(motor) * 3.6f)), x + 52, y - 41, 25, WHITE);
    text("KM/H", x + 52, y - 16, 10, SEA);
    text(motor < -.2f  ? "R"
         : motor < .2f ? "N"
                       : TextFormat("%d", gear + 1),
         x + 52, y - 4, 21, amber);
    for (int i = 0; i < 12; i++)
        DrawRectangle(x + 22 + i * 5, y + 21, 3, 7,
                      i < (nitro ? nitro / 60.f : skid) * 12 ? SEA : C(1f3448));
}
