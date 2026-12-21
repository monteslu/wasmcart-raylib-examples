// Switch stadium colors as the rally accelerates. The glowstick crowd is drawn
// in the same pass as the moving aurora and floodlights.
static void skyline(Vector2 p, Vector2 speed, int hits, int resting, int power, int left, int right,
                    int contact) {
    static Shader sky;
    if (!sky.id)
        sky = LoadShader(NULL, "cosmos.fs");
    float t = (mode == TITLE ? age : tick) / 60.f;
    Vector4 state = {t, hits, resting / 60.f, power / 32.f}, motion = {p.x, p.y, speed.x, speed.y},
            teams = {left, right, contact, 0};
    SetShaderValue(sky, GetShaderLocation(sky, "matchState"), &state, SHADER_UNIFORM_VEC4);
    SetShaderValue(sky, GetShaderLocation(sky, "flight"), &motion, SHADER_UNIFORM_VEC4);
    SetShaderValue(sky, GetShaderLocation(sky, "players"), &teams, SHADER_UNIFORM_VEC4);
    BeginShaderMode(sky);
    backdrop();
    EndShaderMode();
    for (int i = 0; i < 5; i++) {
        float u = fmodf(t * (.126f + .048f * i) + 1.754f * i, 1);
        float x = 957 * u - 82, y = 68 + i * 18 + 29 * sinf(i + u);
        float alpha = sinf(PI * u);
        line(V(x - 48 - i * 7, y - 13), V(x, y), 1, Fade(MILK, .54f * alpha));
        DrawCircle(x, y, 1.46f, MILK);
        glow(x, y, 11, ROSE);
    }
    // Digitized score panels are part of the grandstand.
    for (int i = 0; i < 2; i++) {
        int cx = i ? 692 : 108;
        Color c = i ? ROSE : SEA;
        float y = 252;
        DrawRectangle(cx - 57, y - 18, 114, 36, C(10102b));
        DrawRectangleLinesEx((Rectangle){cx - 57, y - 18, 114, 36}, 1.5f, c);
        text(i ? "NOVA" : "ORBIT", cx, y - 12, 16, c);
        for (int j = 0; j < 7; j++)
            DrawRectangle(cx - 45 + 13 * j, y + 6, 11, 5, (i ? right : left) > j ? c : C(43315a));
        for (int j = 0; j < 10; j++)
            DrawRectangle(cx - 55, y - 16 + j * 3, 110, 1, Fade(INK, .4f));
        DrawRectangle(cx - 55, y - 15 + (int)(t * 30) % 30, 110, 1, Fade(c, .59f));
        for (int j = -1; j <= 1; j += 2) {
            int x = cx + j * 48;
            line(V(x, y + 18), V(x, 292), 3, C(1e1939));
            glow(x, y - 18, 9, c);
        }
    }
    if (resting > 6 && left + right) {
        for (int i = 0; i < 5; i++) {
            float age = (60 - resting) * .018f - .09f * i;
            if (age <= 0 || age >= 1)
                continue;
            Vector2 center = V(116 + fmodf(i * 137 + 61 * (left + right), 551),
                               80 + fmodf(i * 47 + 11 * left, 89));
            Color c = i % 2 == 0 ? SUN : contact ? ROSE : SEA;
            for (int j = 0; j < 29; j++) {
                float a = j * 2.4f;
                Vector2 d = V(cosf(a), sinf(a));
                float r = (39 + 23 * sinf(i + j * 33.5f)) * sqrtf(age);
                Vector2 point = Vector2Add(center, Vector2Scale(d, r));
                point.y += 21 * age * age;
                line(point, Vector2Subtract(point, Vector2Scale(d, 7 * (1 - age))), 1.57f,
                     Fade(c, 1 - age));
            }
            glow(center.x, center.y, 34 * (1 - age), c);
        }
    }
    DrawRectangle(0, 385, 800, 65, INK);
    DrawRectangle(0, 388, 800, 2, C(633387));
    for (int i = 0; i < 2; i++) {
        glow(i ? 650 : 150, 388, 55, i ? ROSE : SEA);
        int cx = i ? 666 : 134;
        pill(cx - 97, 8, 194, 39, Fade(INK, .76f));
    }
    pill(295, 8, 210, 39, Fade(INK, .78f));
    pill(393, 265, 14, 124, INK);
    pill(395, 265, 10, 124, MILK);
    DrawRectangle(399, 270, 3, 115, C(8f88be));
    DrawCircle(400, 265, 8, MILK);
    glow(400, 265, 21, SEA);
}

static void champion(int id, Vector2 p, Vector2 velocity, Vector2 orb, bool flash, bool doubles,
                     Color col) {
    float x = p.x, y = p.y;
    int f = id % 2 ? -1 : 1;
    int r = doubles ? 21 : 24;
    float stride = sinf(tick * .36f + id) * Clamp(velocity.x * .86f, -5, 5);
    float lift = Clamp((358 - y) * .08f, 0, 1);
    DrawEllipse(x, 388, 30 - 8 * lift, 5, Fade(BLACK, .62f));
    if (flash || fabsf(velocity.x) > 6) {
        for (int j = -1; j <= 1; j++) {
            float speed = fabsf(velocity.x) > 6 ? velocity.x : f * 5;
            line(V(x - speed, y + j * 13), V(x - speed * 6, y + j * 11), 4, Fade(col, .55f));
        }
        DrawRing(p, 31, 33, 0, 360, 48, SUN);
    }
    // Helmet fins, hinged gauntlets, translucent soles and independent leg pose.
    for (int j = -1; j <= 1; j += 2) {
        float sx = x + j * r * .55f, sy = y + 18 + j * stride + 3 * lift;
        DrawEllipse(sx, sy + 3, 11, 6, INK);
        enamel(sx, sy, 10, 5, col);
        line(V(sx - 6, sy + 4), V(sx + 6, sy + 4), 1.6f, MILK);
        Vector2 hand = V(x + j * (r + 3), y + 3 - lift * 9 - (flash ? 7 : 0) - j * stride);
        line(V(x + 11 * j, y + 10), hand, 9, INK);
        enamel(hand.x, hand.y, 7, 8, flash ? SUN : MILK);
        DrawCircleV(hand, 3, col);
    }
    glow(x, y, 49, col);
    if (id == 0 || id == 3) {
        Vector2 tip = V(x - 14 * f, y - 29 - 1.4f * sinf(tick * .14f));
        line(V(x, y - r + 3), tip, 2.7f, INK);
        DrawCircleV(tip, 4, col);
    } else
        for (int j = -1; j <= 1; j += 2) {
            line(V(x + j * 11, y - 10), V(x + j * 18, y - 24), 6, INK);
            line(V(x + j * 11, y - 10), V(x + j * 18, y - 24), 3, col);
        }
    helmet(x, y, r, col);
    DrawRing(p, r - 4, r - 2, 224, 281, 12, Fade(MILK, .57f));
    int cx = x + 3 * f;
    pill(cx - r + 4, y - 12, 2 * r - 8, 23, C(163355));
    pill(cx - r + 5, y - 11, 2 * r - 10, 20, INK);
    if (doubles)
        text(TextFormat("%d", id + 1), cx, y - 10, 17, MILK);
    else {
        float focus = Clamp((orb.x - x) * .037f, -4, 4), vy = Clamp((orb.y - y) * .026f, -4, 3);
        for (int j = -1; j <= 1; j += 2) {
            int ex = cx + focus + j * 7;
            if (flash)
                line(V(ex - 3, y - 4 - j * f * 3), V(ex + 3, y - 4 + j * f * 3), 3, SUN);
            else
                pill(ex - 2, y - 5 + vy, 5, 10, MILK);
        }
    }
}
// A tapered ribbon follows the actual ball history through bounces.
// Perpendicular filaments and sparks spread out toward the trailing end.
static void cometTrail(Vector2 *history, int count, Color tint) {
    for (int j = count - 1; j > 0; j--) {
        Vector2 a = history[j], b = history[j - 1];
        float u = j / (float)count;
        Vector2 tangent = Vector2Subtract(b, a);
        if (Vector2LengthSqr(tangent) < .1f)
            continue;
        Vector2 normal = Vector2Normalize(V(-tangent.y, tangent.x));
        float phase = tick * .18f - j * .42f;
        float speed = Vector2Length(tangent);
        float energy = Clamp(speed / 12, 0, 1);
        line(a, b, (35 + 11 * energy) * (1 - u), Fade(tint, .21f * (1 - u)));
        line(a, b, 26 * (1 - u), Fade(tint, .92f * (1 - u)));
        DrawCircleV(b, 12 * (1 - u), Fade(tint, .78f * (1 - u)));
        line(a, b, 8 * (1 - u), Fade(MILK, .82f * (1 - u)));
        for (int side = -1; side <= 1; side += 2) {
            float width = side * (8 + (6 + 12 * energy) * u);
            Vector2 start = Vector2Add(a, Vector2Scale(normal, width * sinf(phase)));
            Vector2 end = Vector2Add(b, Vector2Scale(normal, width * sinf(phase + .42f)));
            line(start, end, 2, Fade(MILK, .76f * (1 - u)));
            Vector2 spark =
                Vector2Add(a, Vector2Scale(normal, width * (.7f + .84f * sinf(phase * 4 + j))));
            DrawCircleV(spark, 1.8f * (1 - u), MILK);
        }
    }
}
static void comet(Vector2 orb, Vector2 speed, int r, bool power) {
    Color c = power ? SEA : SUN;
    glow(orb.x, orb.y, 50, c);
    float a = tick * 7;
    DrawRing(orb, r + 4, r + 5, a, a + 248, 28, c);
    DrawCircleV(orb, r + 1, c);
    enamel(orb.x, orb.y, r - 2, r - 2, power ? MILK : C(ffe287));
    DrawCircleV(orb, r - 6, MILK);
    float energy = Clamp(Vector2Length(speed) * .083f, 0, 1);
    for (int i = 0; i < 4; i++) {
        float phase = a * DEG2RAD + i * PI * .5f;
        Vector2 dir = V(cosf(phase), sinf(phase));
        line(Vector2Add(orb, Vector2Scale(dir, r - 4)),
             Vector2Add(orb, Vector2Scale(dir, r + energy * 9)), 1.6f, c);
    }
}
