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
        if (flight == 8)
            pad = 2;
        if (!flight && !squeeze && reactors)
            for (int j = stage == 3 && reactors > 1; j < blockCount; j++)
                if (slabs[j].kind == 2) {
                    if (fabsf(slabs[j].v.y) > .01f)
                        break;
                    Vector3 point = slabs[j].p;
                    if (stage == 3) {
                        point = rotor(j, tick + 21);
                    }
                    float x = point.x - aim.x, y = point.y - aim.y;
                    if (fabsf(x) > .15f)
                        pad |= x < 0 ? 1024 : 2048;
                    if (fabsf(y) > .15f)
                        pad |= y < 0 ? 512 : 256;
                    if (!pad)
                        pad = 1;
                    break;
                }
        if (tier == ARCADE)
            fprintf(trace, "%d\n", pad | taps);
        tick++;
        step();
        if (stage == 3 && reactors > 1)
            assert(heart == 3);
    }
    assert(heart == 0);
    assert(mode == END && earned && stage == 3 && !reactors);
}

static void checkGame(void) {
    FILE *trace = fopen(".work/ironworks-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++)
        checkRun(i, trace);
    fclose(trace);
    // The same shot between stacked reactors misses both with an ordinary shell.
    mode = PLAY;
    difficulty = ARCADE;
    pad = taps = tick = 0;
    reset();
    stage = 1;
    buildStacks();
    shell = P(-6.32f, 3.52f, 0);
    detonate();
    assert(reactors == 5 && !reward);
    buildStacks();
    int original = rounds;
    aim = shell;
    for (int i = 0; i < 33; i++) {
        pad = i == 0 ? 1 : i == 13 ? 2 : 0;
        tick++;
        step();
        if (i == 20)
            assert(squeeze && charged && rounds == original - 1);
    }
    assert(combo == 2 && reactors == 3 && reward && rounds == original);
    stage = 3;
    buildStacks();
    shell = slabs[0].p;
    detonate();
    assert(reactors == 6 && heart == 3);
    reset();
    assert(!reward && !squeeze && !magnet && !charged && !score);
}
