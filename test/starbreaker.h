static void checkRun(int tier, FILE *trace) {
    pad = taps = 0;
    mode = PLAY;
    difficulty = tier;
    medals = 0;
    tick = 0;
    reset();
    assert(shield == hullMax && wave == 1);
    for (int i = 0; i < 4000 && mode == PLAY; i++) {
        tick++;
        step();
    }
    assert(mode == END && !earned);
    mode = PLAY;
    tick = 0;
    reset();
    int previous = 0;
    for (int i = 0; i < 5000 && mode == PLAY; i++) {
        int target = 0;
        while (target < count() && !bots[target].hp)
            target++;
        pad = 1;
        taps = 0;
        if (target < count()) {
            Vector3 p = bots[target].p;
            float x = p.x * .59f - ship.x, y = (p.y - 3) * .78f - ship.y;
            if (fabsf(x) > .18f)
                pad |= x < 0 ? 1024 : 2048;
            if (fabsf(y) > .18f)
                pad |= y < 0 ? 512 : 256;
        }
        for (int j = 0; j < 64; j++)
            if (bolts[j].life && bolts[j].p.z > -4)
                taps = 2;
        // Sample steering every four ticks and tap pulse only when charged.
        if (i % 4)
            pad = previous;
        previous = pad;
        if (charge)
            taps = 0;
        if (tier == ARCADE)
            fprintf(trace, "%d\n", pad | taps);
        tick++;
        step();
    }
    assert(mode == END && earned && wave == 4 && shield > 0);
}

static void checkGame(void) {
    FILE *trace = fopen(".work/starbreaker-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++)
        checkRun(i, trace);
    fclose(trace);
}
