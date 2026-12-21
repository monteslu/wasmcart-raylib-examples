static void checkGame(void) {
    // Idle players eventually hit enough logs to lose the run.
    for (tick = 1; mode == PLAY && tick < 4000; tick++)
        step();
    assert(mode == END && !earned && !hp);
    // A runner on the outside shoulder evades logs but cannot win empty-handed.
    mode = PLAY;
    reset();
    pad = 1024;
    for (tick = 1; mode == PLAY && tick < 4000; tick++) {
        for (int i = 0; i < ROWS; i++) {
            float lead = trail[i].d - s;
            if (lead >= 0 && lead < pace * 16 && !height) {
                taps = 1;
                break;
            }
        }
        step();
        taps = 0;
    }
    assert(mode == END && !earned && s >= 540 && hp > 0 && buds < needed);
    // A miss only breaks one chain, never every following chain.
    mode = PLAY;
    pad = taps = 0;
    reset();
    s = trail[0].d + 2;
    chain = 3;
    step();
    assert(!chain);
    chain = 1;
    step();
    assert(chain == 1);
    FILE *trace = fopen(".work/wildwood-input.txt", "w");
    assert(trace);
    for (difficulty = EASY; difficulty <= REMIX; difficulty++) {
        mode = PLAY;
        reset();
        assert(s == 0 && buds == 0 && hp > 0 && score == 0);
        int row = 0, jumps = 0, barks = 0;
        for (tick = 1; mode == PLAY && tick < 5000; tick++) {
            pad = taps = 0;
            if (row < ROWS) {
                Clearing next = trail[row];
                float error = next.bloom - side - vx * 3;
                float lead = next.d - s;
                pad = error < -.12f ? 1024 : error > .12f ? 2048 : 0;
                if (next.sky && !echo && lead < 8 && lead > 5.7f && !dash) {
                    if (!height) {
                        taps = 1;
                        jumps++;
                    } else if (height > .56f) {
                        taps = 2;
                        barks++;
                    }
                } else if (!next.gone && lead < pace * 17) {
                    if (echo == 0) {
                        taps = 2;
                        barks++;
                    } else if (height < .01f) {
                        taps = 1;
                        jumps++;
                    }
                }
                if (lead < 0)
                    row++;
            }
            if (difficulty == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
        }
        assert(skyWins > 0 && finale > 0);
        assert(earned && mode == END && buds >= needed && hp > 0 && jumps && barks);
    }
    fclose(trace);
}
