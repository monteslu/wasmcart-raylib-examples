#pragma once
static void testPack(void) {
    for (int upgrade = 0; upgrade < 2; upgrade++)
        for (int offset = -8; offset <= 8; offset++) {
            mode = PLAY;
            districtStart = 2;
            difficulty = ARCADE;
            banked = upgrade ? 2 : 0;
            pad = taps = 0;
            reset();
            beginRaid(2);
            clips = 0;
            reload = reloadTicks() / 2 + offset;
            int was = reload;
            taps = upgrade ? 32 : 8;
            feedPack();
            assert(!score);
            if (abs(offset) <= 6) {
                assert(capacitor.primed && clips == 10 && reload == 0);
                guards[0].pos = V(0, 0);
                guards[1].pos = V(3, 0);
                guards[2].pos = V(1, 0);
                capacitorHit(0);
                assert(guards[0].hp == 5 && guards[2].hp == 5 && guards[1].hp == 8);
                assert(!capacitor.primed && capacitor.targets == 2 && score == 225);
                capacitorHit(0);
                assert(guards[0].hp == 4 && guards[2].hp == 5 && score == 225);
            } else {
                assert(!capacitor.primed && reload == was - 1);
                while (reload)
                    feedPack();
                assert(!capacitor.primed && clips == 10);
            }
        }
    reset();
    assert(!capacitor.life && !capacitor.primed);
    beginRaid(0);
    guards[0].pos = V(0, 0);
    guards[1].pos = V(0, 8);
    capacitor.primed = true;
    capacitorHit(0);
    assert(capacitor.targets == 1 && score == 75 && guards[1].hp == 6);
}
static void glassRun(void) {
    testPack();
    districtStart = 2;
    difficulty = ARCADE;
    banked = medals = 0;
    readAccount(0);
    chooseBike = false;
    mode = PLAY;
    reset();
    FILE *trace = fopen(".work/neon-glass-input.txt", "w");
    assert(trace);
    int phase = 0, corner = 0, chains = 0;
    Vector2 turns[] = {{96, -128}, {192, -128}, {192, 128}, {128, 128}};
    for (tick = 1; tick < 3600 && mode == PLAY; tick++) {
        taps = pad = 0;
        if (!phase) {
            if (raid < 0 || remaining()) {
                pad = reload ? 0 : 8;
                if (reload == reloadTicks() / 2) {
                    taps = pad = 8;
                }
                for (int i = 0; i < 4; i++)
                    if (guards[i].hp && guards[i].charge == 11) {
                        if (!gloveWait)
                            taps |= 4;
                        else if (jumpY <= 0)
                            taps |= 2;
                    }
            } else if (!cash)
                pad = 1;
            else
                phase = 1;
        }
        if (phase == 1) {
            if (nearbyRide() == 0) {
                taps = 16;
                phase = 2;
            } else
                pad = 512;
        } else if (phase == 2) {
            if (corner < 3 && Vector2Distance(turns[corner], driver) < 10)
                corner++;
            Vector2 d = Vector2Subtract(turns[corner], driver);
            float a = arc(atan2f(d.x, -d.y) - heading - .116f * steer);
            pad = 1 | (fabsf(a) > .09f ? (a > 0 ? 2048 : 1024) : 0) | (fabsf(a) > .31f ? 2 : 0);
        }
        pad |= taps;
        fprintf(trace, "%d\n", pad);
        step();
        if (capacitor.life == 19 && capacitor.targets == 2)
            chains++;
    }
    fclose(trace);
    printf("Glass %d points at %d with %d chains, %s\n", score, tick, chains, result);
    assert(chains && earned && mode == END && cash == 6000);
}
