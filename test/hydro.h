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
        assert(gates == 5 && chain == 5 && left > initial + 1 && charge == 100 && score == 1025);
        // Missing a gate breaks the streak, but does not end the run.
        lateral = 14;
        travel = marker(gates) - .01f;
        step();
        assert(gates == 6 && chain == 0 && mode == PLAY && score == 1025);
        for (int early = 0; early < 2; early++) {
            reset();
            travel = marker(0) - .01f;
            lateral = lane(0);
            step();
            assert(air == FLIGHT && jumps == 1 && lift() > 1);
            charge = 0;
            while (air) {
                taps = air == (early ? FLIGHT - 2 : 10);
                step();
            }
            assert(splash && (early ? !turbo && clean == -1 : turbo && clean == 1));
        }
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
            taps = air ? air == 10 : tick % 137 == 1;
            if (i == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
        }
        taps = 0;
        assert(mode == END && gates == 24 && earned && score > 5000);
    }
    fclose(trace);
}
