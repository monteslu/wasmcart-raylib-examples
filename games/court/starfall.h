// The attacker retains control until a return. A short buffer lets a press
// just before the tape count, but it cannot spill over into another volley.
enum { STARS = 3 };
static int charge[2], requestDive, falling;

static bool overNet(void) { return rally && (last ? ball.x < 377 : ball.x > 423); }

static void starfall(void) {
    if (falling)
        falling--;
    if (!rally || charge[last] < STARS)
        return;
    bool trigger =
        !last ? pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C)
        : duo ? IsGamepadButtonPressed(1, GAMEPAD_BUTTON_RIGHT_FACE_LEFT) || IsKeyPressed(KEY_F)
              : difficulty != EASY && ball.x < (difficulty == ARCADE ? 284 : 351) &&
                    fabsf(side[0].p.x - (ball.x + v.x * 3)) > (difficulty == ARCADE ? 97 : 57);
    if (trigger)
        requestDive = 9;
    if (!requestDive)
        return;
    requestDive--;
    if (!overNet())
        return;
    requestDive = charge[last] = 0;
    v = V(v.x * .19f, fmaxf(10.8f, v.y));
    returned(last, ball, true, 0, false);
    playCall = "STARFALL";
    falling = 32;
    spray(ball, SUN, 34);
    ping(12);
    ping(5);
}

static void stars(int i) {
    if (hideHud())
        return;
    int x = 200 + 400 * i;
    bool full = charge[i] == STARS, live = full && last == i && overNet();
    Color tint = i ? ROSE : SEA;
    for (int j = 0; j < STARS; j++) {
        Vector2 p = V(x - 106 + j * 19, 424);
        bool lit = j < charge[i];
        if (lit)
            glow(p.x, p.y, 11, full ? SUN : tint);
        DrawPoly(p, 4, 8, 0, lit ? full ? SUN : tint : C(49386f));
        if (lit)
            DrawPoly(p, 4, 4, 0, MILK);
    }
    if (live)
        pill(x - 51, 411, 167, 26, Fade(tint, .44f));
    if (!i || duo)
        wcGlyph(WC_WEST, x - 35, 424, 21, "");
    text(i && !duo ? "CPU STARFALL"
         : i       ? "STARFALL / F"
                   : "STARFALL / C",
         x + 44, 416, 15,
         live   ? WHITE
         : full ? SUN
                : C(8a89ae));
}
static void plunge(void) {
    if (!falling)
        return;
    for (int k = 0; k < 3; k++) {
        float age = (32 - falling) - k * 4;
        if (age < 0 || age >= 17)
            continue;
        Vector2 p = V(strikePoint.x + age * v.x, strikePoint.y + age * 6.4f);
        float radius = 15 + 49 * sqrtf(age / 17);
        Color c = Fade(k == 1 ? MILK : SUN, 1 - age / 17);
        Vector2 prev = V(p.x + radius, p.y);
        for (int j = 1; j <= 36; j++) {
            Vector2 q =
                V(p.x + radius * cosf(j * PI / 18), p.y + radius * .29f * sinf(j * PI / 18));
            line(prev, q, 2.6f, c);
            prev = q;
        }
    }
}
