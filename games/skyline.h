static void skyline(void) {
    DrawRectangleGradientV(0, 0, 800, 450, C(110e31), C(862378));
    float t = GetTime();
    for (int i = 0; i < 135; i++)
        DrawCircle(i * 97 % 800, i * 1559 % 375, 1 + .7f * sinf(t * 3 + i), Fade(MILK, .6f));
    glow(420, 184, 192, ROSE);
    for (int i = 0; i < 17; i++) {
        float y = i * 10 - 80, w = sqrtf(88 * 88 - y * y);
        DrawRectangle(420 - w, 185 + y, 2 * w, 10 - i * .38f, ColorLerp(SUN, ROSE, i / 16.f));
    }
    for (int i = 0; i < 28; i++) {
        float x = 31 * i, y = 256 + sin(i * .46f) * 33 + 22 * cosf(i * .77f);
        DrawTriangle(V(x - 96, 359), V(x + 116, 359), V(x, y), C(61225e));
        DrawTriangle(V(x - 96, 359), V(x, 359), V(x, y), C(451c57));
        line(V(x - 96, 359), V(x, y), 1, Fade(ROSE, .4f));
    }
    for (int i = 0; i < 4; i++) {
        float x = fmodf(i * 193 + 65 * t, 968) - 80, y = 95 + i * 41;
        line(V(x - 75, y - 13), V(x, y), 1, Fade(MILK, .52f));
        DrawCircle(x, y, 2, MILK);
    }
    for (int i = 0; i < 42; i++) {
        int h = 41 + (i * 139) % 109;
        DrawRectangle(i * 20, 385 - h, 19, h, C(241947));
        if (i % 3 == 1) {
            DrawRectangle(i * 20 + 8, 355 - h, 2, 32, C(241947));
            DrawCircle(i * 20 + 9, 355 - h, 2, ROSE);
            glow(i * 20 + 9, 355 - h, 13, ROSE);
        }
        for (int j = 0; j < h - 10; j += 10)
            DrawRectangle(i * 20 + 4, 393 - h + j, 11, 3, (i + j) % 3 ? C(513170) : C(b0398c));
    }
    DrawRectangle(0, 385, 800, 65, INK);
    for (int i = 0; i <= 20; i++)
        line(V(i * 40, 385), V(i * 60 - 200, 450), 1, C(613971));
    for (int i = 0; i < 4; i++)
        DrawRectangle(0, 385 + i * i * 7, 800, 1, C(613971));
    pill(394, 265, 12, 124, MILK);
    glow(400, 265, 25, MILK);
}
