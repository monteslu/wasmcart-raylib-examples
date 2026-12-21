#pragma once
// Adapted from Cartwheel Engine src/ui/prompt.c (pen_of, draw_face,
// draw_dpad), Copyright (c) 2026 Luis Montes, MIT. Coordinates here
// are centred like the raylib SDK's wcGlyph.
static void compassPad(float x, float y, float s, unsigned lit) {
    Color shade = {8, 8, 15, 209};
    float w = fmaxf(1.25f, s * .075f), arm = s * .30f, a = s * .10f, b = s * .46f, len = b - a;
    DrawRectangleRounded((Rectangle){x - b - w, y - arm / 2 - w, 2 * (b + w), arm + 2 * w},
                         .16f * s / (arm + 2 * w), 6, shade);
    DrawRectangleRounded((Rectangle){x - arm / 2 - w, y - b - w, arm + 2 * w, 2 * (b + w)},
                         .16f * s / (arm + 2 * w), 6, shade);
    Rectangle arms[] = {{x - b, y - arm / 2, len, arm},
                        {x + a, y - arm / 2, len, arm},
                        {x - arm / 2, y - b, arm, len},
                        {x - arm / 2, y + a, arm, len}};
    for (int i = 0; i < 4; i++) {
        Rectangle rect = arms[i];
        if (lit & (1u << i))
            DrawRectangleRounded(rect, 1.f / 3, 6, WHITE);
        else {
            rect.x += w;
            rect.y += w;
            rect.width -= w * 2;
            rect.height -= w * 2;
            DrawRectangleRoundedLinesEx(rect, .2f, 6, w, WHITE);
        }
    }
}

static void cartGlyph(WcGlyph g, int x, int y, int h, const char *key) {
    if (g <= WC_NORTH) {
        DrawCircle(x, y, h * .5f, (Color){8, 8, 15, 209});
        const Vector2 dir[] = {{0, 1}, {1, 0}, {-1, 0}, {0, -1}};
        float d = h * .29f, r = h * .115f, w = fmaxf(1.25f, h * .075f);
        for (int i = 0; i < 4; i++) {
            Vector2 p = {x + d * dir[i].x, y + d * dir[i].y};
            if (i == (int)g)
                DrawCircleV(p, r + w * .5f, WHITE);
            else
                DrawRing(p, r - w * .5f, r + w * .5f, 0, 360, 24, WHITE);
        }
    } else if (g == WC_DPAD || g == WC_HORIZONTAL) {
        compassPad(x, y, h, g == WC_DPAD ? 15 : 3);
    } else
        wcGlyph(g, x, y, h, key);
}

static void cartHint(int x, int y, int h, WcGlyph g, const char *key, const char *action) {
    if (g == WC_KEY || g == WC_START || g == WC_STICK) {
        wcHint(x, y, h, g, key, action);
        return;
    }
    int size = h * 2 / 3;
    int width = MeasureTextEx(font, action, size, 1).x;
    int left = x - (h + 7 + width) / 2;
    cartGlyph(g, left + h / 2, y, h, key);
    text(action, left + h + 7 + width / 2, y - size / 2, size, WHITE);
}
