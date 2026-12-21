#pragma once
// A live view fills the screen. The title furniture stays clear of the player.
static Color seriesColor(void) {
    return (Color[]){
        WHITE, C(3bf6ff), C(ff5293), C(ffee85), C(75fff5), C(ff9564), C(ffb633)}[SHOWCASE];
}
static const char *seriesTag(void) {
    return (const char *[]){"",
                            "OFFSHORE SPRINT",
                            "PORT CORAL AFTER DARK",
                            "VALLEY RESCUE",
                            "THE FLOODED VAULT",
                            "CITY DOGFIGHT",
                            "FOUNDRY DEMOLITION"}[SHOWCASE];
}
static void seriesLeft(const char *s, int x, int y, int sz, float spacing, Color col) {
    DrawTextEx(font, s, V(x, y), sz, spacing, col);
}
// Extrusion and chromed edges are drawn behind the letters in the same font atlas.
static void seriesLogo(int x, int y, int maxW) {
    const char *top[] = {"", "HYDRO", "NEON", "WILD", "CRYSTAL", "STAR", "IRON"};
    const char *base[] = {"", "RUSH", "PURSUIT", "WOOD", "DEPTHS", "BREAKER", "WORKS"};
    const char *words[] = {top[SHOWCASE], base[SHOWCASE]};
    int lineY = y;
    for (int j = 0; j < 2; j++) {
        int size = 106;
        while (MeasureTextEx(font, words[j], size, -1).x > maxW)
            size--;
        Color c = j ? seriesColor() : WHITE;
        int xx = x + (j && SHOWCASE != 3 ? 9 : 0);
        int yy = lineY - size * .12f;
        for (int z = 7; z >= 1; z--) {
            Color shade =
                z > 5 ? C(051126) : ColorBrightness(seriesColor(), -.79f + .085f * (6 - z));
            seriesLeft(words[j], xx - z / 2, yy + z, size, -1, shade);
        }
        seriesLeft(words[j], xx, yy - 1, size, -1, WHITE);
        seriesLeft(words[j], xx, yy, size, -1, c);
        lineY += size * .79f;
    }
}
static void seriesTitle(void) {
    Color ac = seriesColor(), shadow = C(050d1a);
    DrawRectangleGradientH(0, 0, 486, 450, Fade(shadow, .91f), Fade(shadow, 0));
    DrawRectangleGradientV(0, 240, 800, 210, Fade(shadow, 0), shadow);
    DrawRectangle(33, 31, 20, 3, ac);
    seriesLeft(seriesTag(), 63, 25, 14, 2, ac);
    seriesLogo(30, 58, 297);
#if SHOWCASE == 2
    DrawRectangleRounded((Rectangle){32,248,327,63},.2f,6,Fade(shadow,.87f));
    cartGlyph(WC_DPAD,55,278,27,"");
    seriesLeft(TextFormat("%s   $%d",vaultNames[districtStart],payouts[districtStart]),80,257,16,1,WHITE);
    if(districtStart<3){
        pill(602,74,168,36,Fade(shadow,.9f));
        cartHint(686,92,23,WC_WEST,"",chooseBike?"C   /   Bike":"C   /   Coupe");
    }
    const char *upgrade[]={"ARMOR","QUICK RELOAD","SCANNER JAMMER","NITRO CELL","STREET CONTACTS"};
    seriesLeft(TextFormat("%s   /   %s",banked&(1<<districtStart)?"OWNED":"UNLOCK",upgrade[districtStart]),80,283,13,1,ac);
#endif
    int fs = 18;
    while (MeasureTextEx(font, RULE, fs, 1).x > 713)
        fs--;
    seriesLeft(RULE, 35, 327, fs, 1, WHITE);
    DrawRectangle(35, 362, 730, 1, Fade(WHITE, .33f));
    compassPad(51, 395, 28, 12);
    seriesLeft(tiers[difficulty], 77, 382, 19, 1, WHITE);
    seriesLeft(medals & (1 << difficulty) ? "CLEARED" : "DIFFICULTY", 77, 405, 10, 1, ac);
    DrawRectangleRounded((Rectangle){614, 23, 140, 34}, .35f, 6, Fade(shadow, .68f));
    text(TextFormat("BEST  %06d", best), 684, 33, 15, WHITE);
    Rectangle button = {574, 378, 192, 42};
    DrawRectangleRounded(button, .24f, 6, ac);
    cartGlyph(WC_SOUTH, 597, 399, 28, "");
    seriesLeft(PROMPT, 620, 388, 20, 1, shadow);
    seriesLeft("SPACE", 707, 393, 11, 1, shadow);
    cartHint(232, 398, 24, WC_DPAD, "", MOVE);
    cartHint(350, 398, 24, WC_SOUTH, "", PRIMARY);
    cartHint(476, 398, 24, WC_EAST, "", SECONDARY);
}
static void seriesIntermission(void) {
    Color ac = seriesColor();
    DrawRectangleGradientV(0, 0, 800, 450, Fade(BLACK, .27f), Fade(BLACK, .76f));
    DrawRectangle(0, 95, 800, 260, Fade(C(050d1a), .88f));
    DrawRectangle(376, 94, 48, 2, ac);
    text(NAME, 400, 114, 14, ac);
    label(mode == PAUSE ? "PAUSED" : result, 400, 137, 704, 43, WHITE);
    if (mode == PAUSE) {
        label(TIP, 400, 197, 704, 17, WHITE);
        controls(245);
#if SHOWCASE == 5
        if (aboard())
            cartHint(400, 382, 25, WC_WEST, "", "Z   Grenade");
        else
            cartHint(400, 382, 25, WC_NORTH, "", "V   Switch view");
#endif
        text("ARROWS", 200, 264, 12, ac);
        text("SPACE", 360, 264, 12, ac);
        text("X", 565, 264, 12, ac);
    } else {
        text(TextFormat("SCORE   %06d      /      BEST   %06d", score, best), 400, 201, 21, WHITE);
        if (earned)
            text(difficulty == REMIX ? "REMIX CLEARED" : "MEDAL EARNED   /   REMIX OPEN", 400, 246,
                 16, ac);
    }
#if SHOWCASE == 2
    if (mode == PAUSE && insideGallery)
        cartHint(400, 407, 25, WC_WEST, "", "C   Hold to duck under blue");
    else if (mode == PAUSE || canContinue)
        cartHint(400, 422, 25, WC_NORTH, "", mode == PAUSE ? "V   City map & garage" : "V   Stay in Port Coral");
#endif
    cartHint(282, 316, 27, WC_SOUTH, "", mode == PAUSE ? "Resume" : "Retry");
    cartHint(516, 316, 27, WC_EAST, "", "Title");
}
