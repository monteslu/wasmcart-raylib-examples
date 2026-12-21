#pragma once
// Let the live world fill the center of the shot. Horizontal input changes
// activities, vertical input changes the challenge within that activity.
static void missionText(const char *s, int x, int y, int size, Color c) {
    DrawTextEx(font, s, V(x, y), size, 1, c);
}
static void missionMenu(void) {
#ifdef RACE_GAME
    const char *names[] = {"SLALOM", "RESCUE", "RACING"};
    const char *objectives[] = {
        RULE, "Winch four survivors aboard and return to the hospital ship.", MATCH_RULE};
    int count = 3, current = matchSelected ? 2 : rescueMode ? 1 : 0;
    Color ink = C(061832), light = C(ffce5c);
    bool multi = matchSelected;
#else
    const char *names[] = {"THE LAST DESCENT", "PEARL DIVE"};
    const char *objectives[] = {"Leave the sub, explore three wreck decks and save six divers.",
                                RULE};
    int count = 2, current = abyssMode ? 0 : 1;
    Color ink = C(021222), light = C(67fddf);
    bool multi = false;
#endif
    DrawRectangleGradientH(0, 0, 535, 200, Fade(ink, .94f), Fade(ink, 0));
    DrawRectangleGradientV(0, 212, 800, 238, Fade(ink, 0), ink);
    DrawRectangle(32, 29, 25, 3, light);
    missionText(multi ? "LOCAL   /   1 - 4 PLAYERS" : "SOLO   /   1 PLAYER", 68, 23, 14, light);
    missionText(NAME, 30, 50, 46, ink);
    missionText(NAME, 30, 47, 46, WHITE);
    pill(593, 22, 180, 37, Fade(ink, .85f));
#ifdef RACE_GAME
    int record = multi ? matchBest : best;
#else
    int record = best;
#endif
    text(TextFormat("BEST   %06d", record), 683, 32, 16, WHITE);
    pill(26, 266, 748, 44, Fade(ink, .86f));
    cartGlyph(WC_HORIZONTAL, 53, 288, 25, "");
    int width = 686 / count;
    for (int i = 0; i < count; i++) {
        int x = 75 + width * i;
        if (current == i)
            pill(x, 271, width - 4, 34, light);
        text(names[i], x + width / 2 - 2, 278, 18, current == i ? ink : WHITE);
    }
    label(objectives[current], 400, 328, 736, 18, WHITE);
    DrawRectangle(32, 367, 736, 1, Fade(WHITE, .33f));
    compassPad(51, 401, 28, 12);
    missionText(tiers[difficulty], 77, 386, 19, WHITE);
    missionText(medals & badgeFor(multi) ? "CLEARED" : "DIFFICULTY", 77, 409, 10, light);
#ifdef RACE_GAME
    cartHint(254, 401, 25, WC_DPAD, "", rescueMode ? "Fly" : MOVE);
    cartHint(388, 401, 25, WC_SOUTH, "", rescueMode ? "Winch" : PRIMARY);
    cartHint(511, 401, 25, WC_EAST, "", rescueMode ? "Hover" : SECONDARY);
#else
    cartHint(241, 401, 25, WC_DPAD, "", MOVE);
    cartHint(366, 401, 25, WC_SOUTH, "", abyssMode ? "Sonar" : PRIMARY);
    cartHint(518, 401, 25, WC_EAST, "", abyssMode ? "Silent" : SECONDARY);
#endif
    pill(610, 381, 158, 40, light);
    cartGlyph(WC_SOUTH, 634, 401, 27, "");
    missionText(multi ? "Join" : "Start", 656, 391, 19, ink);
    missionText("SPACE", 715, 395, 11, ink);
}
static void missionPause(void) {
    DrawRectangle(0, 0, 800, 450, Fade(INK, .61f));
    panel(66, 60, 668, 333, accent());
    text("PAUSED", 400, 83, 37, WHITE);
#ifdef RACE_GAME
    text("Hold the winch until the basket reaches the survivor.", 400, 146, 18, MILK);
    text("Release to lift. Return to the hospital ship with all four.", 400, 173, 18, MILK);
    cartHint(224, 229, 26, WC_SOUTH, "", "Winch / Space");
    cartHint(545, 229, 26, WC_EAST, "", "Hover / X");
    text("Left shoulder or Q descends. Right shoulder or E climbs.", 400, 274, 17, accent());
#else
    if (divingOutside()) {
        text("Work on the gold targets, then return to the hatch.", 400, 143, 18, MILK);
        cartHint(229, 208, 26, WC_SOUTH, "", "Kick / Space");
        cartHint(550, 208, 26, WC_EAST, "", "Shield / X");
        cartHint(229, 266, 26, WC_WEST, "", "Hold tool / Z");
        text("Release shield to recharge.", 550, 257, 16, MILK);
    } else {
        text("Search the wreck and bring the crew back alive.", 400, 143, 18, MILK);
        cartHint(229, 208, 26, WC_SOUTH, "", "Sonar / Space");
        cartHint(550, 208, 26, WC_EAST, "", "Silent / X");
        cartHint(229, 266, 26, WC_WEST, "", "Repair or dock / Z");
        cartHint(550, 266, 26, WC_NORTH, "", "Decoy / V");
    }
#endif
    cartHint(244, 342, 27, WC_SOUTH, "", "Resume");
    cartHint(546, 342, 27, WC_EAST, "", "Title");
}
