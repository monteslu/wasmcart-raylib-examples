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
