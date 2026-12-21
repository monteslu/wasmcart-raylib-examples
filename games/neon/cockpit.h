#pragma once
// Driver eye follows the sprung chassis through a drift. The map stays north-up.
static bool cockpitMode(void) {
    if (walking)
        return false;
    static bool inside;
    static int sampled = -1;
    if (mode == TITLE) {
        sampled = -1;
        inside = false;
    }
    if (mode == PLAY && sampled != tick) {
        sampled = tick;
        if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V))
            inside = !inside;
    }
    return inside && mode != TITLE;
}
static void cabinCamera(Camera3D *cam) {
    float yaw = heading + .16f * arc(course - heading);
    Vector2 f = facing(yaw);
    float v = fabsf(motor) / 42;
    cam->position =
        P(driver.x - f.y * .28f, 1.28f + .012f * v * sinf(elapsed * 24), driver.y + f.x * .28f);
    cam->target = Vector3Add(cam->position, P(14 * f.x, -.63f, 14 * f.y));
    cam->up = P(steer * .037f * f.y, 1, -steer * .037f * f.x);
    cam->fovy = 67 + v * 9 + boostPower * 5;
}
static Vector2 polarDash(float x, float y, float angle, float r) {
    return V(x + r * cosf(angle), y + r * sinf(angle));
}
static void dial(float x, float y, float amount, int increment, Color c) {
    DrawCircleGradient(V(x, y), 51, C(224453), C(080c18));
    DrawRing(V(x, y), 46, 47.4f, 0, 360, 76, C(426378));
    DrawRing(V(x, y), 41, 44, 135, 405, 65, C(233044));
    DrawRing(V(x, y), 41, 44, 135, 135 + 270 * amount, 65, c);
    for (int i = 0; i <= 40; i++) {
        float a = PI * (.75f + 1.5f * i / 40);
        Color ink = i > 34 ? ROSE : MILK;
        line(polarDash(x, y, a, i % 5 ? 37 : 34), polarDash(x, y, a, 40), i % 5 ? .6f : 1.4f, ink);
        if (i % 5 == 0) {
            Vector2 n = polarDash(x, y, a, 27);
            text(TextFormat("%d", increment * i / 5), n.x, n.y - 4, 8, ink);
        }
    }
    float q = PI * (.75f + 1.5f * amount);
    line(polarDash(x, y, q, -8), polarDash(x, y, q, 35), 2.2f, ROSE);
    DrawCircle(x, y, 6, C(597588));
    DrawCircle(x, y, 4, C(18202b));
}
static void insideCar(void) {
    float v = Clamp(fabsf(motor) / 42, 0, 1), sway = steer * 8, x = 400 + sway;
    // Angled windshield pillars, dashboard lining and dimly reflected police lights.
    Color light = heat > .2f && tick % 22 < 11 ? C(1579db) : C(a9345b);
    for (int i = -1; i <= 1; i += 2) {
        Vector2 bottom = V(400 + 428 * i, 322), top = V(400 + 294 * i, -30);
        line(top, bottom, 46, C(060715));
        line(Vector2Add(top, V(-21 * i, 0)), Vector2Add(bottom, V(-21 * i, 0)), 3, C(47416a));
        line(top, bottom, 1.5f, Fade(light, .4f));
    }
    DrawRectangleGradientV(0, 0, 800, 55, Fade(C(081132), .81f), Fade(BLACK, 0));
    DrawRectangleGradientV(0, 314, 800, 136, C(2c2139), C(080919));
    DrawEllipse(400, 320, 470, 16, C(211b32));
    line(V(0, 334), V(800, 334), 3, C(675178));
    line(V(0, 337), V(800, 337), 1.5f, light);
    for (int i = 0; i < 130; i++) {
        int id = i * 77713 % 1951;
        float u = fmodf(.0027f * id + 1.33f * i, 1),
              y = fmodf(id * .137f + elapsed * (.04f + .07f * u), 1);
        if (u > .28f && u < .72f && y > .29f && y < .92f)
            continue;
        float r = .54f + .55f * sinf(i * 3.23f);
        DrawEllipse(800 * u, 312 * y, 1 + r, 2 + r, Fade(C(112939), .37f));
        DrawCircle(800 * u, 312 * y + 1.3f, r + .38f, Fade(MILK, .48f));
    }
    DrawEllipse(x, 409, 201, 106, C(060a18));
    DrawRing(V(x, 426), 132, 134, 200, 340, 57, C(363657));
    dial(x - 79, 383, revTarget / 108, 1, C(ff8046));
    dial(x + 79, 383, v, 20, C(56f8eb));
    text("KM/H", x, 359, 9, SEA);
    text(TextFormat("%03d", (int)(fabsf(motor) * 3.6f)), x, 367, 31, WHITE);
    text(motor < -.1f ? "R" : TextFormat("D%d", gear + 1), x, 395, 12, SUN);
    text(TextFormat("%06d", score), x, 414, 12, WHITE);
    for (int i = 0; i < 14; i++)
        DrawRectangle(x - 34 + i * 5, 344, 3, 6,
                      i < (nitro ? nitro / 60.f : skid) * 14 ? SEA : C(212540));
    for (int i = 0; i < 6; i++)
        line(V(610, 372 + i * 6), V(744, 372 + i * 6), 3, C(040715));
    float h = 480 - 3 * v, turn = steer * .43f;
    DrawRing(V(x, h), 154, 181, 176, 364, 98, C(060713));
    DrawRing(V(x, h), 174, 177, 180, 360, 98, C(4a354a));
    DrawRing(V(x, h), 158, 159, 181, 359, 98, C(754862));
    for (int i = -1; i <= 1; i += 2) {
        Vector2 hand = polarDash(x, h, 1.5f * PI + i * .98f + turn * .55f, 168);
        Vector2 wrist = Vector2Add(hand, V(i * 21, 57));
        line(hand, wrist, 43, C(151628));
        line(hand, wrist, 24, C(1a2132));
        DrawCircleV(hand, 21, C(2c2b42));
        for (int k = 0; k < 4; k++) {
            Vector2 knuckle = Vector2Add(hand, V(i * 3 * (k - 2), -13 + 8 * k));
            line(knuckle, Vector2Add(knuckle, V(-i * 20, 6)), 8, C(111425));
            line(knuckle, Vector2Add(knuckle, V(-i * 14, 4)), 1.5f, C(646074));
        }
        line(Vector2Add(hand, V(-i * 8, 16)), Vector2Add(hand, V(-i * 24, 6)), 12, C(393548));
    }
    line(polarDash(x, h, 1.5f * PI + turn, 158), polarDash(x, h, 1.5f * PI + turn, 180), 6, SUN);
}
