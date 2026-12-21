// Print layouts use the same two typefaces packed with Rink Slider.
// Each portrait has 300 x 450 logical units, centered at x = 400.
#if defined(SHOWCASE) || defined(STORY_ACTIVE)
static const bool livePhoto = true;
#else
static const bool livePhoto = false;
#endif
static Font display;
static void word(Font face, const char *s, float x, float y, float width, float tracking,
                 float tilt, Color color, Color outline, float depth) {
    float size = 110;
    while (MeasureTextEx(face, s, size, tracking).x > width)
        size -= .5f;
    Vector2 center = Vector2Scale(MeasureTextEx(face, s, size, tracking), .5f);
    for (int i = 0; i < 8; i++) {
        float a = PI * i / 4;
        DrawTextPro(face, s, V(x + depth * cosf(a), y + depth * (.6f + sinf(a))), center, tilt,
                    size, tracking, outline);
    }
    DrawTextPro(face, s, V(x, y), center, tilt, size, tracking, color);
}
static void printTitle(void) {
    if (!display.texture.id) {
        display = LoadFontEx("rowdies_regular.ttf", 192, NULL, 0);
        SetTextureFilter(display.texture, TEXTURE_FILTER_BILINEAR);
    }
    Color night = C(061124);
    DrawRectangleGradientV(250, 0, 300, 160, Fade(night, .85f), Fade(night, 0));
#if SHOWCASE == 1
    for (int k = 0; k < 3; k++)
        line(V(268, 92 + 8 * k), V(336 - k * 9, 82 + 8 * k), 5, k == 0 ? WHITE : C(ffa325));
    word(font, "HYDRO", 386, 47, 230, -2, -7, WHITE, C(002549), 3);
    word(font, "RUSH", 434, 100, 191, -1, -7, C(ffe443), C(042850), 3);
#elif SHOWCASE == 2
    word(font, "N E O N", 400, 34, 195, 0, 0, night, C(18ffff), 1.4f);
    word(display, "Pursuit", 400, 84, 250, -1, -8, C(ff477d), C(250d30), 3);
    line(V(298, 137), V(514, 102), 2, C(ff5296));
#elif SHOWCASE == 3
    word(display, "Wildwood", 400, 64, 272, -1, 0, C(fffad8), C(193523), 2.6f);
    for (int i = -1; i <= 1; i += 2) {
        line(V(400 + 11 * i, 104), V(400 + 82 * i, 98), 1.5f, C(fffac9));
        DrawEllipse(400 + 68 * i, 96, 9, 2, SUN);
    }
    star(400, 103, 9, SUN);
#elif SHOWCASE == 4
    word(font, "CRYSTAL", 400, 39, 259, 1, 0, WHITE, C(0f2349), 2);
    word(font, "DEPTHS", 400, 90, 211, 6, 0, C(68ffff), C(0f2349), 1.5f);
    for (int j = -1; j <= 1; j += 2)
        star(400 + 121 * j, 88, 10, C(7ceefe));
#elif SHOWCASE == 5
    word(font, "STAR", 400, 45, 179, 0, 0, WHITE, night, 2);
    word(font, "BREAKER", 400, 97, 266, -1, 0, C(ffba77), night, 2);
    star(511, 34, 11, WHITE);
    line(V(488, 43), V(527, 26), 1.5f, WHITE);
#elif SHOWCASE == 6
    DrawRectangle(265, 22, 270, 73, night);
    for (int i = 0; i < 13; i++)
        line(V(268 + 21 * i, 96), V(275 + 21 * i, 88), 6, C(ff9819));
    word(font, "IRONWORKS", 400, 54, 246, -1, 0, C(ffc148), night, 1);
#elif STYLE == 1 && !defined(PARTY)
    word(display, "BRINE", 390, 47, 201, 0, -5, WHITE, C(00233c), 3);
    word(display, "& BRASS", 409, 99, 219, -1, -5, SUN, C(042840), 3);
    word(font, "THE LAST DESCENT", 400, 400, 196, 2, 0, C(a7fffb), night, 2);
#elif STYLE == 1
    word(display, "Reef", 385, 43, 156, 0, 5, C(b3fff2), C(021f41), 3);
    word(display, "Raiders", 410, 99, 240, 0, 5, C(ffca26), C(021f41), 3);
#elif STYLE == 2
    word(font, "SUNSKIP", 400, 71, 266, -1, -6, C(fffada), C(882944), 2);
    word(font, "AIR RESCUE", 400, 398, 182, 2, 0, C(ffe795), night, 2);
    for (int k = 0; k < 3; k++)
        line(V(287 + 10 * k, 113 + k * 7), V(508, 90 + k * 7), 4, k == 0 ? SUN : ROSE);
#elif STYLE == 3
    word(display, "COMET", 381, 47, 204, -1, -9, SEA, C(320638), 3);
    word(display, "COURT", 422, 101, 203, -1, -9, C(ff5096), C(320638), 3);
    star(504, 33, 12, MILK);
#elif STYLE == 4
    word(font, "CIRCUIT", 400, 48, 259, 1, 0, C(051331), SEA, 2);
    word(font, "PANIC", 400, 103, 175, 0, -4, C(ff316f), C(1b082a), 3);
#elif STYLE == 5
    DrawRectangleGradientV(250, 0, 300, 148, night, Fade(night, 0));
    word(display, "Mothlight", 400, 67, 254, -1, 0, MILK, C(301834), 2);
    star(400, 110, 11, SUN);
#endif
}
