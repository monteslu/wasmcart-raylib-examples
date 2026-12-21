static void inkAudit(void) {
    int totals[5] = {0};
    for (int y = 0; y < ROWS; y++)
        for (int x = 0; x < COLS; x++) {
            assert(pigment[y][x] <= 4);
            totals[pigment[y][x]]++;
        }
    for (int i = 0; i < 4; i++)
        assert(totals[i + 1] == divers[i].bank);
}
static int swimmer(int id, int phase) {
    // Sweep long diagonals and bank off the edge before firing a fan.
    Diver d = divers[id];
    int x = (tick + phase) % 268, y = (tick + phase) % 148;
    int keys = (x < 134 ? 2048 : 1024) | (y < 74 ? 512 : 256);
    if (!d.dash && tick % 4 == 0)
        keys |= 1;
    if (!d.charge && d.p.x > 85 && d.p.x < 715 && d.p.y > 128 && d.p.y < 382)
        keys |= 2;
    if (!special[id] && (tick + phase) % 45 == 0)
        keys |= 4;
    return keys;
}
static void checkInk(void) {
    inkTide = true;
    mode = PLAY;
    difficulty = ARCADE;
    reset();
    paint(1, V(200, 200), 80);
    assert(divers[1].bank > 1000);
    paint(0, V(200, 200), 80);
    assert(!divers[1].bank);
    inkAudit();
    for (int i = 0; i < 4; i++)
        party.device[i] = i;
    reset();
    divers[0].p = V(360, 230);
    divers[1].p = V(330, 230);
    pad = 2049;
    wing[1] = 2;
    step();
    assert(divers[0].parry && !divers[0].stun);
    pad = wing[1] = 0;
    for (int i = 0; i < 4; i++)
        special[i] = 0;
    pad = wing[1] = wing[2] = wing[3] = 4;
    step();
    assert(sprayClock == 29);
    for (int i = 0; i < 4; i++)
        assert(special[i] == RELOAD);
    pad = wing[1] = wing[2] = wing[3] = 0;
    for (int i = 0; i < 48; i++)
        step();
    inkAudit();
    for (int i = 0; i < 64; i++)
        assert(!spores[i].age);
    wcPartyReset(&party, 4);
    int wins[4] = {0};
    for (int round = 0; round < 48; round++) {
        mode = PLAY;
        difficulty = round / 12;
        reset();
        for (tick = 1; mode == PLAY && tick <= INK_TIME; tick++)
            step();
        inkAudit();
        assert(mode == END && !earned && score > 0 && !medals);
        for (int i = 0; i < 4; i++)
            if (divers[i].bank == score)
                wins[i]++;
    }
    for (int i = 0; i < 4; i++) {
        printf("P%d won %d / 48 Ink Tide tests\n", i + 1, wins[i]);
    }
    difficulty = ARCADE;
    mode = PLAY;
    matchVariation = 0;
    best = 0;
    reset();
    party.device[0] = 0;
    FILE *trace = fopen(".work/reef-input.txt", "w");
    assert(trace);
    for (tick = 1; tick <= INK_TIME; tick++) {
        pad = swimmer(0, 0);
        fprintf(trace, "%d\n", pad);
        step();
        if (tick % 90 == 0)
            inkAudit();
    }
    fclose(trace);
    fprintf(stderr, "Ink Tide %s %d %d %d %d\n", result, divers[0].bank, divers[1].bank,
            divers[2].bank, divers[3].bank);
    assert(mode == END && earned && medals == 512 && best == divers[0].bank);
    assert(inkTide && badgeFor(true) == 512 && !strcmp(scoreKey(), "ink"));
    inkTide = false;
    assert(badgeFor(true) == 32 && !strcmp(scoreKey(), "record"));
    inkTide = true;
    mode = PLAY;
    best = medals = matchVariation = 0;
    reset();
    for (int i = 0; i < 4; i++)
        party.device[i] = i;
    trace = fopen(".work/reef-team-input.txt", "w");
    assert(trace);
    for (tick = 1; tick <= INK_TIME; tick++) {
        pad = swimmer(0, 0);
        for (int i = 1; i < 4; i++)
            wing[i] = swimmer(i, i * 67);
        fprintf(trace, "%d %d %d %d\n", pad, wing[1], wing[2], wing[3]);
        step();
    }
    fclose(trace);
    inkAudit();
    assert(mode == END && earned && medals == 512);
    fprintf(stderr, "Ink Tide four seats %s %d\n", result, score);
    mode = PLAY;
    medals = pad = wing[1] = wing[2] = wing[3] = 0;
    reset();
    timeLeft = 1;
    paint(3, V(410, 251), 100);
    party.device[3] = WC_CPU;
    step();
    assert(mode == END && !earned && !medals && !strcmp(result, "P4 WINS"));
    tick = pad = medals = best = score = saved = 0;
    wcPartyReset(&party, 4);
    inkTide = false;
    mode = PLAY;
    reset();
}
