// Cockpit fascia, illuminated gauges and split steering yoke in layout coordinates.
static Vector2 dialPoint(Vector2 c, float r, float angle) {
    return Vector2Add(c, V(r * sinf(angle), -r * cosf(angle)));
}
static void dial(Vector2 c, float value, Color accent, const char *legend) {
    DrawCircleV(c, 45, C(566b84));
    DrawCircleV(Vector2Add(c,V(0,1)), 44, C(222a39));
    DrawCircleV(c, 41, C(060e20));
    DrawRing(c, 34, 37, 144, 144 + 252 * value, 64, accent);
    for (int i = 0; i <= 30; i++) {
        float a = (i - 15) * .147f;
        line(dialPoint(c, i % 5 ? 32 : 27, a), dialPoint(c, 37, a),
             i % 5 ? 1 : 2, i >= 26 ? ROSE : MILK);
    }
    line(c, dialPoint(c, 31, (value - .5f) * 4.4f), 3, accent);
    DrawCircleV(c, 5, C(495d77));
    DrawCircleV(c, 3, MILK);
    text(legend, c.x, c.y + 14, 10, MILK);
}
static void helm(void) {
    // Spray catches on the visor after touchdown, then streams to the sides.
    if (splash) {
        float t = 1 - splash / (float)SPLASH;
        for (int i = 0; i < 74; i++) {
            int seed = 713 * jumps + i * 41;
            float x = rnd(seed) * 2 - 1;
            float y = rnd(seed + 27);
            float r = (.6f + 4 * powf(rnd(seed + 2), 3)) * (1 - t * t);
            Vector2 p = V(400 + x * (385 + 132 * t), 313 - y * (223 + 98 * t));
            line(p, Vector2Add(p, V(x * t * 13, -9 * t)), r * 1.2f, Fade(MILK, .37f));
            DrawCircleV(p, r, Fade(C(104058), .24f));
            DrawCircleV(Vector2Add(p, V(-.25f * r, -.45f * r)), r * .39f, Fade(WHITE, .86f));
        }
    }
    float bump = 5 * (float)splash / SPLASH * sinf(13.f * splash / SPLASH);
    Vector2 hub = V(400 - yaw * 7, 441 + bump);
    // Rounded coaming with two painted shoulders framing the view.
    for (int side = -1; side <= 1; side += 2) {
        Vector2 corner = V(400 + 198 * side, 361 + bump);
        Vector2 edge = V(400 + 428 * side, 318 + bump + 24 * side * yaw);
        Vector2 base = V(edge.x, 394 + bump);
        DrawTriangle(corner, side > 0 ? base : edge, side > 0 ? edge : base, C(17243b));
        DrawTriangle(corner, side > 0 ? V(corner.x,base.y) : base,
                     side > 0 ? base : V(corner.x,base.y), C(17243b));
        line(V(400, 380 + bump), corner, 67, C(182538));
        line(corner, edge, 41, C(17243b));
        line(Vector2Add(corner,V(0,-15)), Vector2Add(edge,V(0,-15)), 6, C(f94418));
        line(Vector2Add(corner,V(0,-19)), Vector2Add(edge,V(0,-19)), 2, C(ffe2a7));
        DrawCircleV(corner, 35, C(182538));
        for (int j = 0; j < 7; j++) {
            float x = 400 + side * (250 + j * 15);
            float y = Lerp(corner.y, edge.y, (.23f + .065f * j)) + 14;
            line(V(x, y + 8), V(x + 8 * side, y - 6), 6, INK);
        }
    }
    DrawRectangle(0, 366 + bump, 800, 95, C(0a1322));
    pill(hub.x - 192, hub.y - 117, 384, 160, C(25374e));
    pill(hub.x - 188, hub.y - 113, 376, 155, C(050a13));
    dial(V(hub.x - 117, hub.y - 60), Clamp(speed / 37, 0, 1), SUN, "KM/H");
    dial(V(hub.x + 117, hub.y - 60), charge * .01f, SEA, "JET");
    pill(hub.x - 63, hub.y - 92, 126, 63, C(122942));
    text(TextFormat("%03d", (int)(speed * 3.6f)), hub.x, hub.y - 90, 34, MILK);
    text(TextFormat("%06d", score), hub.x, hub.y - 55, 16, SUN);
    for (int i = 0; i < 13; i++)
        DrawCircleV(V(hub.x + 9 * (i - 6), hub.y - 100), 2.6f,
                    speed > (i+1) * 2.7f ? i > 10 ? ROSE : SEA : C(263142));
    for (int side = -1; side <= 1; side += 2) {
        Vector2 grip = Vector2Add(hub, Vector2Rotate(V(193 * side, -13), .18f * yaw));
        Vector2 cap = Vector2Add(grip, V(-9 * side, -43));
        line(hub, grip, 28, C(323f53));
        line(hub, grip, 17, INK);
        line(grip, cap, 32, BLACK);
        DrawCircleV(cap, 16, BLACK);
        DrawCircleV(cap, 10, side < 0 ? SEA : ROSE);
        Vector2 fist = Vector2Add(grip, V(1, -11));
        line(fist, Vector2Add(fist, V(83 * side, 86)), 57, C(c42a16));
        DrawCircleV(fist, 27, C(a92015));
        for (int j = 0; j < 4; j++) {
            Vector2 knuckle = Vector2Add(fist, V((j - 1.5f) * 11, -16 + j * (j - 3)));
            DrawCircleV(knuckle, 8, C(ef4a23));
            line(knuckle, Vector2Add(knuckle,V(0,16)), 8, C(262738));
        }
        line(Vector2Add(fist,V(-18*side,4)), Vector2Add(fist,V(-24*side,-14)), 14, C(e4371b));
        DrawCircleV(Vector2Add(fist,V(-24*side,-14)), 7, INK);
        line(Vector2Add(fist, V(-17*side,12)), Vector2Add(fist, V(24*side,1)), 7, MILK);
    }
}
