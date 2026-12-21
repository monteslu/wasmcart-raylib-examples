static void checkGame(void) {
    FILE *trace = fopen(".work/neon-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++) {
        difficulty = i;
        mode = PLAY;
        reset();
        pad = taps = 0;
        // The same traffic hit should only cost armour without nitro.
        for (int boost = 0; boost <= 1; boost++) {
            reset();
            road = front(0);
            ped = lineX(0);
            int initial = life;
            taps = boost;
            step();
            assert(removed[0] && life == initial - 1 + boost);
            assert(boost ? nitro && !hit : hit && !nitro);
        }
        taps = 0;
        reset();
        // Hold a draft without spending fuel, then steer out and overtake.
        gas = 0;
        road = front(0) - 20;
        ped = lineX(0);
        int initial = life;
        float side = ped > 0 ? -1 : 1;
        for (int j = 0; j < 100 && !removed[0]; j++) {
            float aim = lineX(0) + (draft == LOCK ? side * 2.48f : 0);
            float delta = aim - ped - .59f * steer;
            pad = delta > .12f ? 2048 : delta < -.12f ? 1024 : 0;
            step();
        }
        assert(life == initial && nitro && sling && combo == 1 && score == 590 && burst);
        pad = 0;
        reset();
        target = 1799.9f;
        step();
        assert(mode == END && !earned && life > 0);
        mode = PLAY;
        reset();
        for (tick = 1; tick <= 3500 && mode == PLAY; tick++)
            step();
        assert(mode == END && !earned && life == 0);
        mode = PLAY;
        reset();
        assert(life > 0 && road == 0 && !caught && gas == 100);
        for (tick = 1; tick <= 3500 && mode == PLAY; tick++) {
            float delta = rival() - ped - steer * .65f;
            pad = delta > .19f ? 2048 : delta < -.19f ? 1024 : 0;
            taps = gas > 92;
            for (int j = 0; j < 120; j++) {
                if (removed[j] || front(j) < -4 || front(j) > 10)
                    continue;
                if (fabsf(lineX(j) - ped) < 2.35f) {
                    if (gas >= 36)
                        taps = 1;
                    else if (!nitro)
                        pad = lineX(j) > ped ? 1024 : 2048;
                    break;
                }
            }
            if (tick % 2 == 0)
                taps = 0;
            if (i == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
        }
        assert(mode == END && caught == 3 && earned && score > 3000);
    }
    fclose(trace);
}
