static void checkGame(void) {
    FILE *trace = fopen(".work/hydro-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++) {
        difficulty = i;
        mode = PLAY;
        reset();
        // A tight pass at the fifth gate tops up an empty tank.
        pad = taps = 0;
        chain = gates = 4;
        lateral = lane(gates);
        travel = marker(gates) - .01f;
        charge = 0;
        float initial = left;
        step();
        assert(gates == 5 && chain == 5 && left > initial + 1 && charge == 100 && score == 900);
        // Missing a gate breaks the streak, but does not end the run.
        lateral = 14;
        travel = marker(gates) - .01f;
        step();
        assert(gates == 6 && chain == 0 && mode == PLAY && score == 900);
        reset();
        pad = 2048;
        for (tick = 1; tick < 3000 && mode == PLAY; tick++)
            step();
        assert(mode == END && left <= 0 && !earned);
        mode = PLAY;
        reset();
        assert(gates == 0 && travel == 0 && charge == 100);
        for (tick = 1; tick < 3200 && mode == PLAY; tick++) {
            float delta = lane(gates) - lateral - yaw;
            pad = delta > .22f ? 2048 : delta < -.22f ? 1024 : 0;
            taps = tick % 137 == 1 ? 1 : 0;
            if (i == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
        }
        taps = 0;
        assert(mode == END && gates == 24 && earned && score > 5000);
    }
    fclose(trace);
}
