static void checkGame(void) {
    // The player is free to stop, explore and double back.
    for (tick = 1; tick < 100; tick++)
        step();
    assert(mode == PLAY && den.x == 0 && den.y == 6 && score == 0);
    hp = 1;
    wolves[0].p = den;
    step();
    assert(mode == END && !hp && !earned);
    reset();
    mode = PLAY;
    assert(!freeGround(rescue[0]));
    den = Vector2Add(rescue[0], V(0, 2.5f));
    taps = 2;
    for (int i = 0; i < FLOWERS; i++)
        picked[i] = true;
    step();
    assert(!saved && !freed[0] && echo);
    taps = 1;
    step();
    assert(height > 0);
    den = wisps[0];
    height = 1.8f;
    hp = 3;
    taps = 0;
    step();
    assert(caught[0] && hp == 5);
    step();
    assert(hp == 5);
    FILE *trace = fopen(".work/wildwood-input.txt", "w");
    assert(trace);
    for (difficulty = EASY; difficulty <= REMIX; difficulty++) {
        reset();
        mode = PLAY;
        assert(!saved && !score && !buds);
        int way = 0;
        int route[] = {-1, 0, 1, 2, 3, -1};
        for (tick = 1; tick < 6000 && mode == PLAY; tick++) {
            int k = route[way];
            if (k >= 0 && (difficulty % 2) == 0)
                k = 3 - k;
            Vector2 dest = k < 0 ? shrine : rescue[k];
            Vector2 diff = Vector2Subtract(dest, den);
            if (way < 5 && Vector2Length(diff) < 1.24f && (k < 0 || freed[k]))
                way++;
            pad = 2;
            taps = 0;
            if (fabsf(diff.x) > .31f)
                pad |= diff.x > 0 ? 2048 : 1024;
            if (fabsf(diff.y) > .31f)
                pad |= diff.y > 0 ? 512 : 256;
            if (tick % 186 == 57)
                taps = 1;
            if (difficulty == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
        }
        assert(freeGround(rescue[0]));
        assert(mode == END && earned && arrival && saved == 4 && defeated && hp);
    }
    fclose(trace);
}
