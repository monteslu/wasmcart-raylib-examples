static void skyline(void) {
    backdrop();
    float t = GetTime();
    for (int i = 0; i < 6; i++) {
        float x = fmodf(t * (44 + i * 9) + i * 165, 983) - 81, y = 61 + i * 24;
        line(V(x - 67, y - 13), V(x, y), 1, Fade(MILK, .42f));
        DrawCircle(x, y, 1.8f, MILK);
        glow(x, y, 15, ROSE);
    }
    for (int i = 0; i < 2; i++) {
        float x = i ? 658 : 118;
        glow(x, 116, 18 + 6 * sinf(t * 3), ROSE);
        DrawCircle(x, 116, 2.1f, MILK);
    }
    DrawRectangle(0, 385, 800, 65, INK);
    for (int i = 0; i <= 20; i++)
        line(V(i * 40, 385), V(i * 60 - 200, 450), 1, C(613971));
    for (int i = 0; i < 4; i++)
        DrawRectangle(0, 385 + i * i * 7, 800, 1, C(613971));
    for (int j = -1; j < 2; j += 2) {
        for (int k = 0; k < 58; k++) {
            int x = 400 + j * (5 + k * 7);
            float pulse = .5f + .5f * sinf(t * 3 + k * .26f);
            DrawRectangle(x, 386, 5, 6 + pulse * 6, Fade(j < 0 ? SEA : ROSE, .36f));
        }
    }
    pill(394, 265, 12, 124, MILK);
    glow(400, 265, 25, MILK);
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
        line(a, b, 26 * (1 - u), Fade(tint, .92f * (1 - u)));
        DrawCircleV(b, 12 * (1 - u), Fade(tint, .78f * (1 - u)));
        line(a, b, 8 * (1 - u), Fade(MILK, .82f * (1 - u)));
        for (int side = -1; side <= 1; side += 2) {
            float width = side * (9 + 9 * u);
            Vector2 start = Vector2Add(a, Vector2Scale(normal, width * sinf(phase)));
            Vector2 end = Vector2Add(b, Vector2Scale(normal, width * sinf(phase + .42f)));
            line(start, end, 2, Fade(MILK, .76f * (1 - u)));
            Vector2 spark =
                Vector2Add(a, Vector2Scale(normal, width * (.7f + .84f * sinf(phase * 4 + j))));
            DrawCircleV(spark, 1.8f * (1 - u), MILK);
        }
    }
}
