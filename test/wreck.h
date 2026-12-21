// Fly the suit with the actual button and collision code. Device targets
// are deliberately offset so the operator is beside the work, not on top.
static int suitPilot(int *waypoint) {
    static const Vector2 route[3][18] = {{{185, 300},
                                          {395, 300},
                                          {397, 145},
                                          {642, 145},
                                          {397, 145},
                                          {395, 300},
                                          {185, 300},
                                          {75, 158}},
                                         {{264, 318},
                                          {264, 116},
                                          {156, 116},
                                          {264, 116},
                                          {264, 322},
                                          {368, 322},
                                          {546, 322},
                                          {546, 124},
                                          {636, 124},
                                          {546, 124},
                                          {546, 322},
                                          {75, 320}},
                                         {{120, 288},
                                          {187, 311},
                                          {370, 310},
                                          {372, 132},
                                          {461, 132},
                                          {637, 132},
                                          {677, 282},
                                          {637, 130},
                                          {390, 131},
                                          {386, 304},
                                          {181, 304},
                                          {76, 133}}};
    static const int stops[3][3] = {{3}, {2, 5, 8}, {0, 3, 6}};
    int stage = dive.stage;
    assert(*waypoint < 18);
    Vector2 dest = route[stage][*waypoint];
    assert(dest.x > 0);
    Vector2 gap = Vector2Subtract(dest, Vector2Add(suit.p, Vector2Scale(suit.v, 3.2f)));
    int mask = stage == 2 && suit.p.y < 280 && suit.p.x > 360 && suit.p.x < 452 ? 2 : 0;
    if (stage == 1 && suit.cleared == 3 && Vector2Distance(suit.p, rooms[1].hatch) < 30)
        return 0;
    for (int i = 0; i < (stage ? 2 : 1); i++)
        if (Vector2Distance(suit.p, siphon(i)) < 59)
            mask = 2;
    if (Vector2Length(gap) < 7) {
        for (int i = 0; i < rooms[stage].count; i++)
            if (*waypoint == stops[stage][i] && suit.work[i] < TOOL_TIME)
                return 4 | mask;
        (*waypoint)++;
        return mask;
    }
    return mask |
           (gap.x > 4    ? 2048
            : gap.x < -4 ? 1024
                         : 0) |
           (gap.y > 4    ? 512
            : gap.y < -4 ? 256
                         : 0);
}
static void testBoarding(void) {
    reset();
    boardWreck();
    pad = 4;
    for (int i = 0; i < 65; i++)
        step();
    assert(suit.inside && !suit.cleared);
    suit.p = V(232, 114);
    pad = 2048;
    for (int i = 0; i < 25; i++)
        step();
    assert(suit.p.x < 238 && !suitBlocked(suit.p));
    suit.p = siphon(0);
    pad = 2;
    step();
    assert(suit.guard && !suit.shock);
    pad = 0;
    int air = dive.air;
    step();
    assert(suit.shock && dive.air < air - 1);
    dive.air = 1;
    step();
    assert(mode == END && !strcmp(result, "OUT OF AIR"));
    mode = PLAY;
    reset();
    assert(!suit.inside && !suit.shock);
}
