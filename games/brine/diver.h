#pragma once

// All metalwork is drawn at the same scale as the swimmers, even when the
// camera moves by less than one logical pixel.
static void salvagePlate(Vector2 p, float width, float height, float round, Color c) {
    DrawRectangleRounded((Rectangle){p.x - width * .5f, p.y - height * .5f, width, height}, round,
                         5, c);
}
static Vector2 salvageRadial(Vector2 p, float a, float r) {
    return Vector2Add(p, V(cosf(a) * r, sinf(a) * r));
}
static void salvageBolt(Vector2 p, float radius) {
    DrawCircleV(p, radius + .45f, C(161d2b));
    DrawCircleV(p, radius, C(a65c32));
    DrawCircleV(Vector2Add(p, V(-.24f * radius, -.33f * radius)), .64f * radius, C(ffe1a0));
}
static void salvageDiver(Vector2 p, Vector2 velocity, int facing, float t, bool usingTool) {
    float s = facing < 0 ? -1 : 1, swim = Clamp(Vector2Length(velocity) * .36f, 0, 1);
    float tilt = Clamp(velocity.y * .51f, -1.6f, 1.6f);
    float kick = 7 * t + .32f * sinf(2.1f * t);
    Color dark = C(081824), suit = C(1e5664), gold = C(e78e31), glint = C(ffe5a1), rust = C(92422a);
    p.y += .47f * sinf(2.75f * t);
#define FIN(dx, dy) V(p.x + s * (dx), p.y + (dy))
    Vector2 lamp = FIN(15, -11 + tilt);
    float aim = tilt * 7 + 4.7f * sinf(t * 1.59f);
    // The outer bloom and the narrow, bright beam both follow the helmet.
    for (int i = 0; i < 2; i++) {
        float r = i ? 16 : 31;
        Vector2 edge = Vector2Add(lamp, V(s * (i ? 79 : 103), aim));
        Color end = Fade(C(95f9ff), 0);
        DrawTriangleGradient(lamp, Vector2Add(edge, V(0, s * r)), Vector2Add(edge, V(0, -s * r)),
                             Fade(C(c2ffef), i ? .42f : .19f), end, end);
    }
    for (int i = 0; i < 8; i++) {
        float q = fmodf(t * (.38f + .08f * sinf(i * 2.7f)) + i * .618f, 1);
        Vector2 air = FIN(-11 - (7 + 12 * swim) * q + 2 * sinf(t * 4 + i), -9 - 35 * q * q);
        float size = (.54f + 1.09f * q) * (1 + .34f * sinf(i * 4.17f));
        DrawCircleLinesV(air, size, Fade(SEA, .61f * (1 - q)));
        DrawCircleV(Vector2Add(air, V(-.43f * size, -.46f * size)), size * .41f,
                    Fade(MILK, .87f * (1 - q)));
    }
    for (int k = -1; k <= 1; k += 2) {
        float f = k * sinf(kick) * (.41f + .59f * swim);
        Vector2 hip = FIN(-4, 4), knee = FIN(-9 - k, 6 + 3 * f);
        Vector2 heel = FIN(-14 + f, 6 + 6 * f - tilt);
        Vector2 toe = FIN(-22 + fabsf(f) * 2, 9 + 8 * f - tilt);
        line(hip, knee, 7.5f, dark);
        line(knee, heel, 5.7f, dark);
        line(hip, knee, 4.6f, suit);
        line(knee, heel, 3.2f, k < 0 ? C(174350) : C(278696));
        DrawCircleV(knee, 2.6f, dark);
        salvageBolt(knee, 1.41f);
        line(heel, toe, 6.4f, dark);
        line(heel, toe, 4.1f, k < 0 ? rust : gold);
        line(heel, Vector2Add(toe, V(0, -1.04f)), .77f, glint);
        DrawCircleV(heel, 2.13f, dark);
    }
    // A separate breathing cylinder, two cinches and looped pressure hose.
    line(FIN(-10, -5), FIN(0, -6), 9.3f, dark);
    line(FIN(-10, -5), FIN(0, -6), 6.8f, rust);
    line(FIN(-11, -6), FIN(0, -7), 3.6f, gold);
    line(FIN(-10, -7), FIN(-1, -8), .89f, glint);
    for (int i = -9; i < 0; i += 6)
        line(FIN(i, -9), FIN(i + 1, -2), 1.77f, dark);
    DrawRing(FIN(-3, -7), 4.93f, 7.2f, 178, 359, 14, dark);
    DrawRing(FIN(-3, -7), 5.7f, 6.4f, 188, 350, 14, glint);
    line(FIN(-6, 4), FIN(5, 2), 13, dark);
    line(FIN(-6, 4), FIN(5, 2), 10, suit);
    line(FIN(-4, -2), FIN(-3, 9), 2.7f, gold);
    Vector2 helmet = FIN(7, -4 + tilt), port = FIN(10, -4 + tilt);
    DrawCircleV(helmet, 11.2f, dark);
    DrawCircleV(helmet, 9.97f, rust);
    DrawCircleV(Vector2Add(helmet, V(0, -.96f)), 8.93f, gold);
    DrawRing(helmet, 8.1f, 9.46f, 204, 309, 16, glint);
    DrawEllipseV(port, 7.3f, 8.16f, dark);
    DrawEllipseV(port, 6.38f, 7.19f, C(ffb545));
    DrawEllipseV(port, 5.41f, 6.28f, C(063045));
    DrawCircleGradient(Vector2Add(port, V(.17f * s, 1.29f)), 4.68f, C(17b4c2), C(084864));
    DrawEllipseV(Vector2Add(port, V(-1.41f, -2.6f)), 2.35f, 1.29f, C(c2fcff));
    DrawCircleV(Vector2Add(port, V(2.47f, 2.89f)), .94f, SEA);
    for (int i = -1; i <= 1; i++)
        salvageBolt(FIN(.51f + fabsf(i) * 1.3f, -4 + 4.4f * i + tilt), .88f);
    line(FIN(9, -12 + tilt), lamp, 5.48f, dark);
    line(FIN(9, -12 + tilt), lamp, 3.18f, gold);
    DrawCircleV(lamp, 2.18f, MILK);
    glow(lamp.x, lamp.y, 8.9f, SEA);
    Vector2 elbow = FIN(4, 10 + .94f * sinf(t * 4));
    Vector2 glove = FIN(12 + (usingTool ? 3 : 0), usingTool ? 6 + .35f * sinf(t * 22) : 8);
    Vector2 tip = FIN(usingTool ? 23 : 17, usingTool ? 5 : 12);
    line(FIN(-2, 4), elbow, 6.3f, dark);
    line(elbow, glove, 6, dark);
    line(FIN(-2, 4), elbow, 4, suit);
    line(elbow, glove, 3.6f, gold);
    salvageBolt(elbow, 1.78f);
    line(glove, tip, 4.4f, dark);
    line(glove, tip, 2.26f, C(93b9c0));
    DrawCircleV(glove, 3.12f, dark);
    DrawCircleV(glove, 2.16f, rust);
    if (usingTool) {
        glow(tip.x, tip.y, 9 + 2.6f * sinf(33 * t), SEA);
        DrawCircleV(tip, 1.92f, MILK);
        for (int i = 0; i < 5; i++) {
            float q = fmodf(t * 3.75f + i * .397f, 1);
            Vector2 spark = Vector2Add(tip, V(s * (2 + 5 * q), q * (11 * sinf(i * 4.3f) - 3)));
            line(Vector2Lerp(tip, spark, .74f), spark, 1.2f, Fade(i % 2 ? SEA : SUN, 1 - q));
        }
    }
#undef FIN
}

// Sable's recorder. The write head sweeps across the echo as the locks release.
static void sableRecorder(Vector2 p, float t, float q, Color signal) {
#define BOX(x, y) Vector2Add(p, V((x), (y)))
    Color hull = C(0a1725), steel = C(476579), brass = C(c37035);
    line(BOX(-16, -12), BOX(-20, -23), 2.2f, steel);
    DrawCircleV(BOX(-20, -23), 1.96f, signal);
    glow(p.x - 20, p.y - 23, 5 + 3 * cosf(6 * t), signal);
    salvagePlate(BOX(3, -13), 21, 13, .48f, hull);
    salvagePlate(BOX(3, -13), 15, 8, .25f, steel);
    salvagePlate(p, 49, 34, .29f, hull);
    salvagePlate(BOX(0, -1), 46, 29, .19f, brass);
    salvagePlate(p, 44, 25, .19f, C(233446));
    for (int j = -1; j <= 1; j += 2) {
        float x = j * (17.1f + 3 * q);
        salvagePlate(BOX(x, 0), 6, 35, .34f, hull);
        salvagePlate(BOX(x, -1), 4, 31, .34f, steel);
        salvagePlate(BOX(x, 2), 3.8f, 7, .21f, SUN);
        for (int k = -1; k <= 1; k += 2)
            salvageBolt(BOX(x, 11 * k), 1.18f);
    }
    salvagePlate(BOX(0, -3), 26, 14, .21f, hull);
    Vector2 prev = BOX(-11, -3);
    for (int i = 1; i <= 22; i++) {
        float f = i / 22.f;
        float y = sinf(f * 35 + t * 4) * cosf(f * 12 + t) * 4.88f;
        Vector2 next = BOX(i - 11, -3 + y);
        line(prev, next, 1.12f, f <= q ? SEA : signal);
        prev = next;
    }
    for (int i = 0; i < 6; i++)
        salvagePlate(BOX(i * 4 - 10, 8), 2.91f, 3.2f, .33f, q * 6 > i ? SEA : hull);
    if (q < 1)
        line(BOX(22 * q - 11, -9), BOX(22 * q - 11, 3), 1.3f, MILK);
#undef BOX
}
static void stasisChamber(Vector2 p, float t, float q, Color signal, int berth) {
#define POD(x, y) Vector2Add(p, V((x), (y)))
    Color shell = C(0c2531);
    salvagePlate(p, 42, 51, .85f, shell);
    salvagePlate(p, 38, 48, .91f, (Color[]){C(8f5234), C(73758c), C(a7733d)}[berth]);
    salvagePlate(p, 35, 43, .83f, C(091626));
    salvagePlate(p, 32, 39, .79f, C(0e4c63));
    DrawCircleGradient(p, 17, Fade(SEA, .34f), Fade(SEA, 0));
    for (int j = -1; j <= 1; j += 2) {
        float x = 7 * j, y = .8f * sinf(t * 3.72f + 2 * j) + 2 * j;
        int who = berth * 2 + (j > 0);
        Color skin =
            (Color[]){C(ffb87e), C(a76446), C(ce845a), C(efb288), C(874b3a), C(f6d4a9)}[who];
        Color coat =
            (Color[]){C(58d8c1), C(f67e45), C(ffc94d), C(9da9f8), C(d94d5b), C(4ab6de)}[who];
        Color hair =
            (Color[]){C(874a32), C(391e27), C(261827), C(ded6bc), C(321b22), C(ec9f49)}[who];
        if (berth == 1)
            y -= 4 * j;
        salvagePlate(POD(x, y + 6), 9.6f, 11, .57f, shell);
        salvagePlate(POD(x, y + 6), 7.6f, 9, .53f, coat);
        line(POD(x - 3, y + 4), POD(x + 3, y + 4), 1.71f, MILK);
        line(POD(x + j * 3, y + 6), POD(x + j * 6, y + 2 - q * 3 * cosf(9 * t)), 2.4f, coat);
        DrawCircleV(POD(x, y - 1), 6.26f, shell);
        DrawCircleV(POD(x, y - 1), 5.26f, hair);
        DrawCircleV(POD(x, y), 4.19f, skin);
        DrawEllipseV(POD(x + 1, y - 3.5f), 3.7f, 1.57f, hair);
        if (who == 2)
            DrawCircleV(POD(x + 3, y - 6), 2.83f, hair);
        if (who == 4)
            for (int m = -1; m <= 1; m++)
                DrawCircleV(POD(x + m * 3, y - 4), 2.58f, hair);
        if (who == 3)
            DrawEllipseV(POD(x, y + 2.89f), 3.41f, 1.44f, hair);
        for (int k = -1; k <= 1; k += 2)
            DrawEllipseV(POD(x + k * 1.73f, y), .86f, q > .53f ? 1.06f : .41f, shell);
    }
    salvagePlate(p, 32, 39, .74f, Fade(C(6bdaf6), .22f - .18f * q));
    line(POD(-12, -8), POD(-6, -15), 2.38f, Fade(MILK, .71f));
    line(POD(-8, -7), POD(-4, -12), .87f, Fade(MILK, .74f));
    for (int i = -1; i <= 1; i += 2) {
        float x = i * (18.4f + 4.14f * q);
        salvagePlate(POD(x, 0), 7.21f, 27, .43f, shell);
        salvagePlate(POD(x, -.61f), 4.96f, 22, .53f, C(da883f));
        salvagePlate(POD(x, 0), 2.26f, 15, .56f, signal);
        for (int j = -1; j <= 1; j += 2)
            salvageBolt(POD(i * 12, j * 17), 1.56f);
    }
    salvagePlate(POD(0, -21), 13, 5, .61f, shell);
    salvagePlate(POD(0, -21), 9, 2.96f, .92f, signal);
    glow(p.x, p.y - 21, 7 + 2.8f * cosf(5 * t), signal);
#undef POD
}
static void turbineValve(Vector2 p, float t, float q, Color signal, int berth) {
    Color dark = C(111526),
          grip = q < 1 ? (Color[]){C(f04b28), C(ef9e33), C(d6485f)}[berth] : C(2ebf9c);
    DrawCircleV(p, 25.84f, dark);
    DrawCircleV(p, 24.5f, C(69717b));
    DrawRing(p, 21.21f, 23.86f, 207, 337, 22, C(bbd4d0));
    DrawCircleV(p, 19, dark);
    for (int i = 0; i < 8; i++) {
        float a = PI * i * .25f;
        salvageBolt(salvageRadial(p, a, 21.68f), 1.42f);
        float angle = a + t * 1.61f + q * 3 * PI;
        line(salvageRadial(p, angle - .26f, 4), salvageRadial(p, angle + .34f, 16.2f), 3.64f,
             C(385369));
    }
    DrawRing(p, 12, 17.52f, 0, 360, 34, dark);
    DrawRing(p, 13, 16.64f, 0, 360, 34, grip);
    DrawRing(p, 15, 16.38f, 204, 320, 16, C(ffcd91));
    int spokes = 4 + berth;
    for (int i = 0; i < spokes; i++) {
        float a = i * 2 * PI / spokes + q * PI * 2.72f + berth * 2.13f;
        Vector2 tip = salvageRadial(p, a, 14.61f);
        line(p, tip, 4.52f, dark);
        line(p, tip, 2.72f, grip);
        if (!i) {
            DrawCircleV(tip, 3.41f, dark);
            DrawCircleV(tip, 2.58f, SUN);
        }
    }
    salvageBolt(p, 5.21f);
    DrawCircleV(p, 2.61f, signal);
    glow(p.x, p.y, 6 + 2 * cosf(6 * t), signal);
    if (q > 0)
        DrawRing(p, 24.18f, 25.89f, -90, -90 + 360 * q, 37, SEA);
}
static void salvageDevice(int stage, Vector2 p, float t, float progress, int berth) {
    float q = Clamp(progress, 0, 1);
    t += 1.13f * berth;
    Color signal = q >= 1 ? SEA : ColorLerp(ROSE, SUN, .5f + .5f * sinf(t * 4.6f));
    glow(p.x, p.y, 35 + 3 * sinf(t * 3), signal);
    if (stage == 0)
        sableRecorder(p, t, q, signal);
    else if (stage == 1)
        stasisChamber(p, t, q, signal, berth);
    else
        turbineValve(p, t, q, signal, berth);
}
