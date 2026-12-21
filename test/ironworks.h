static void checkRun(int tier, FILE *trace) {
    pad = taps = 0;
    mode = PLAY;
    difficulty = tier;
    medals = 0;
    tick = 0;
    reset();
    assert(stage == 0 && reactors == 3 && rounds == (tier == EASY ? 11 : tier == ARCADE ? 8 : 6));
    pad = 1;
    for (int i = 0; i < 400 && mode == PLAY; i++) {
        tick++;
        step();
    }
    assert(mode == END && !earned);
    mode = PLAY;
    tick = 0;
    reset();
    for (int i = 0; i < 5000 && mode == PLAY; i++) {
        pad = 0;
        if (!flight && reactors)
            for (int j = 0; j < blockCount; j++)
                if (slabs[j].kind == 2) {
                    float x = slabs[j].p.x - aim.x, y = slabs[j].p.y - aim.y;
                    if (fabsf(x) > .15f)
                        pad |= x < 0 ? 1024 : 2048;
                    if (fabsf(y) > .15f)
                        pad |= y < 0 ? 512 : 256;
                    if (!pad)
                        pad = 3;
                    break;
                }
        if (tier == ARCADE)
            fprintf(trace, "%d\n", pad | taps);
        tick++;
        step();
    }
    assert(mode == END && earned && stage == 2 && !reactors);
}

static void checkGame(void) {
    FILE *trace = fopen(".work/ironworks-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++)
        checkRun(i, trace);
    fclose(trace);
}
