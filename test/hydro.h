static void checkGame(void) {
    // Hold the wake for half a second, then break left. The free boost
    // does not touch the fuel tank or score again on subsequent frames.
    pad = taps = 0;
    vega.x = lateral;
    for (int i = 0; i < 30; i++) {
        vega.x = lateral;
        opponent();
    }
    assert(tow == 30 && !sling);
    lateral = -6;
    opponent();
    assert(sling == 55 && turbo == 64 && score == 350 && charge == 100);
    opponent();
    assert(sling == 54 && !tow && score == 350);
    // Crossing the line first wins even if the other bow travels farther
    // by the end of the same frame.
    for (int first = 0; first < 2; first++) {
        reset();
        mode = PLAY;
        gates = vega.target = 23;
        travel = marker(23) - (first ? .01f : .24f);
        speed = 16;
        vega.distance = marker(23) - .17f;
        vega.velocity = 35;
        vega.jet = 4;
        step();
        assert(mode == END && vega.distance > travel);
        assert(!strcmp(result, first ? "GOLD   +3000" : "SILVER"));
    }
    medals = 0;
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
        // A late roll eats into the usual landing window. Tapping during
        // rotation is a rough landing even with fewer than 18 frames left.
        for (int early = 0; early < 2; early++) {
            reset();
            charge = 0;
            air = ROLL_FRAMES + 6;
            taps = 4;
            step();
            assert(rolling && rollSide);
            while (air) {
                taps = air == (early ? 10 : 4);
                step();
            }
            assert(!rolling && !bankAngle());
            if (early)
                assert(clean < 0 && score == 0 && !turbo);
            else
                assert(clean == 1 && score == 1450 && charge > 33 && turbo);
        }
        reset();
        air = ROLL_FRAMES;
        taps = 4;
        step();
        assert(!rolling && !rollSide);
        taps = 0;
        reset();
        pad = 2048;
        for (tick = 1; tick < 3000 && mode == PLAY; tick++)
            step();
        assert(mode == END && left <= 0 && !earned);
        mode = PLAY;
        reset();
        assert(gates == 0 && travel == 0 && charge == 100);
        int passes = 0, drafts = 0;
        bool ahead = false;
        for (tick = 1; tick < 3200 && mode == PLAY; tick++) {
            float delta = lane(gates) - lateral - yaw;
            pad = delta > .22f ? 2048 : delta < -.22f ? 1024 : 0;
            taps = air ? air == 10 : i == REMIX ? !turbo && charge >= 33 : tick % 137 == 1;
            if (air == FLIGHT - 7 && (jumps <= 3 || jumps == 6))
                taps |= 4;
            if (tick == 187 || tick == 505 || tick == 960 || tick == 1290)
                taps |= 8;
            if (i == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
            if (ahead != (travel > vega.distance)) {
                passes++;
                ahead = !ahead;
            }
            drafts += sling == 55;
            if (tick == 188)
                assert(cockpit);
        }
        if (i == ARCADE)
            assert(drafts && passes >= 3);
        assert(!cockpit && ahead && !strcmp(result, "GOLD   +3000"));
        taps = 0;
        assert(mode == END && gates == 24 && earned && score > 5000);
    }
    fclose(trace);
}
