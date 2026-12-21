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
    float eyeHeight = ride && (ride - 1) % 3 == 1 ? 1.79f : 1.28f;
    cam->position =
        P(driver.x - f.y * .28f, eyeHeight + .012f * v * sinf(elapsed * 24), driver.y + f.x * .28f);
    cam->target = Vector3Add(cam->position, P(14 * f.x, -.63f, 14 * f.y));
    cam->up = P(steer * .037f * f.y, 1, -steer * .037f * f.x);
    cam->fovy = 67 + v * 9 + boostPower * 5;
}
static Vector2 polarDash(float x, float y, float angle, float r) {
    return V(x + r * cosf(angle), y + r * sinf(angle));
}
static void dial(float x, float y, float amount, int increment, Color c) {
    DrawCircle(x, y, 53, C(040715));
    DrawRing(V(x, y), 49, 52, 180, 360, 48, C(4f5265));
    DrawRing(V(x, y), 50, 51, 205, 275, 32, C(b7d8e6));
    DrawCircleGradient(V(x, y), 49, C(224453), C(080c18));
    DrawRing(V(x, y), 37, 44, 135, 405, 80, Fade(c, .15f));
    DrawRing(V(x, y), 38, 42, 359, 405, 24, Fade(ROSE, .7f));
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
// Leather gloves follow the wheel tangent. The forearms stay anchored at
// the bottom of the seat even when the steering is at full lock.
static void gloveStroke(Vector2 a, Vector2 b, float width, Color c) {
    line(a, b, width, c);
    DrawCircleV(a, width * .5f, c);
    DrawCircleV(b, width * .5f, c);
}
static void steeringGlove(float x, float h, float turn, int side, Color light) {
    float a = 1.5f * PI + side * 1.03f + turn;
    Vector2 palm = polarDash(x, h, a, 165);
    Vector2 elbow = V(400 + side * 233, 522);
    Vector2 wrist = Vector2Lerp(palm, elbow, .37f);
    Color seam = C(e47744);
    gloveStroke(elbow, wrist, 60, C(040816));
    gloveStroke(elbow, wrist, 51, C(243149));
    gloveStroke(Vector2Add(elbow, V(11 * side, 0)), Vector2Add(wrist, V(11 * side, 0)), 24,
                C(111726));
    gloveStroke(wrist, palm, 48, C(060b14));
    gloveStroke(wrist, palm, 42, C(263448));
    for (int i = 0; i < 4; i++) {
        Vector2 center = Vector2Lerp(wrist, palm, .09f * i);
        gloveStroke(Vector2Add(center, V(-18, 0)), Vector2Add(center, V(18, -5 * side)), 5,
                    i == 2 ? seam : C(090f21));
    }
    DrawCircleGradient(palm, 30, C(404559), C(0a101b));
    for (int i = 0; i < 4; i++) {
        float phase = a + side * (i - 1.58f) * .068f;
        Vector2 base = polarDash(x, h, phase, 187);
        Vector2 knuckle = polarDash(x, h, phase + .012f * side, 168);
        Vector2 finger = polarDash(x, h, phase + .021f * side, 151);
        gloveStroke(base, finger, 14, C(050911));
        gloveStroke(base, knuckle, 11, C(343e51));
        gloveStroke(knuckle, finger, 9, C(1b293d));
        gloveStroke(Vector2Add(base, V(-2, -3)), Vector2Add(knuckle, V(-2, -3)), 3, C(647088));
        DrawCircleGradient(knuckle, 6, C(647088), C(111929));
        line(Vector2Add(knuckle, V(0, -4)), Vector2Add(knuckle, V(-side * 5, -3)), 1.3f, seam);
    }
    Vector2 root = polarDash(x, h, a + side * .126f, 167);
    Vector2 thumb = polarDash(x, h, a + side * .072f, 141);
    gloveStroke(root, thumb, 18, C(080d1b));
    gloveStroke(root, thumb, 14, C(35455d));
    gloveStroke(Vector2Add(root, V(0, -3)), Vector2Add(thumb, V(0, -4)), 4, C(7e7a8b));
    DrawCircleGradient(Vector2Add(palm, V(10 * side, -10)), 35, Fade(light, .21f), BLANK);
}
static void trimVent(float x, float y, Color light) {
    pill(x - 58, y - 23, 116, 46, C(423d54));
    pill(x - 56, y - 21, 112, 42, C(080c18));
    for (int i = -3; i <= 3; i++) {
        line(V(x - 49, y + i * 5), V(x + 49, y + i * 5), 2.1f, C(1e2635));
        line(V(x - 48, y + i * 5), V(x + 47, y + i * 5), .61f, C(656578));
    }
    pill(x - 11, y - 5, 22, 10, C(050a12));
    pill(x - 9, y - 3, 18, 5, C(868599));
    glow(x, y + 19, 26, Fade(light, .52f));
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
    // Raked bonnet, inset defroster grilles and a strip of reflected city light.
    DrawEllipse(400, 313, 347, 27, C(3b3355));
    DrawEllipse(400, 319, 346, 29, C(141428));
    DrawEllipse(400, 308, 220, 9, C(070917));
    for (int s = -1; s <= 1; s += 2) {
        line(V(400 + s * 158, 291), V(400 + s * 248, 309), 3, C(626185));
        line(V(400 + s * 158, 293), V(400 + s * 247, 310), 1, C(9693b2));
    }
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
    if (ride) {
        const char *badge[] = {"GT", "PANEL", "V8"};
        text(badge[(ride - 1) % 3], 92, 436, 12, SUN);
    }
    trimVent(92, 395, light);
    trimVent(703, 379, light);
    pill(644, 416, 118, 31, C(0c1822));
    text(station == 3   ? "FM OFF"
         : station == 1 ? "89.3 FM"
         : station == 2 ? "104.5 FM"
                        : "98.6 FM",
         702, 421, 13, SEA);
    for (int s = -1; s < 2; s += 2) {
        float u = 400 + s * 189;
        DrawRectangleGradientV(u - 14, 350, 28, 93, C(343b48), C(0e1123));
        for (int i = 0; i < 4; i++) {
            DrawRectangle(u - 10, 360 + i * 19, 20, 16, C(091124));
            DrawRectangle(u - 6, 366 + i * 19, 12, 2, i % 2 ? SEA : SUN);
        }
        for (int i = 0; i < 22; i++)
            line(V(400 + s * (215 + i * 9), 347), V(400 + s * (220 + i * 9), 347), .9f, C(8e6784));
    }
    DrawEllipse(x, 409, 180, 113, C(554765));
    DrawEllipse(x, 409, 177, 110, C(060a18));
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
    float h = 474 - 3 * v, turn = steer * .34f;
    DrawRing(V(x, h), 152, 184, 176, 364, 98, C(030511));
    DrawRing(V(x, h), 155, 181, 176, 364, 98, C(1b1e30));
    DrawRing(V(x, h), 161, 178, 176, 364, 98, C(292c3c));
    DrawRing(V(x, h), 175, 177, 180, 360, 92, C(765671));
    DrawRing(V(x, h), 158, 160, 181, 359, 98, C(0b1019));
    for (int i = 0; i < 94; i++) {
        float a = PI + .034f * i + turn * .13f;
        line(polarDash(x, h, a, 160), polarDash(x, h, a + .016f, 163), 1.1f, C(926745));
    }
    for (int s = -1; s <= 1; s += 2) {
        float a = 1.5f * PI + s * 1.35f + turn;
        Vector2 outer = polarDash(x, h, a, 158), inner = polarDash(x, h, a, 92);
        gloveStroke(inner, outer, 26, C(0d1520));
        gloveStroke(inner, outer, 16, C(4f5667));
        gloveStroke(inner, outer, 10, C(131427));
        steeringGlove(x, h, turn, s, light);
    }
    DrawCircle(x, h, 44, C(0e1122));
    DrawRing(V(x, h), 40, 42, 180, 360, 42, C(585675));
    line(polarDash(x, h, 1.5f * PI + turn, 153), polarDash(x, h, 1.5f * PI + turn, 183), 7, SUN);
}
