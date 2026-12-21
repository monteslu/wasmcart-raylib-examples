#pragma once
static void checkBuyer(void) {
    assert(!blocked(yard));
    difficulty = ARCADE;
    districtStart = 4;
    mode = PLAY;
    taps = pad = tick = 0;
    reset();
    FILE *trace = fopen(".work/neon-yard-input.txt", "w");
    assert(trace);
    int turn = 0;
    for (tick = 1; tick < 4100 && mode == PLAY && !lastSale; tick++) {
        taps = pad = 0;
        if (walking) {
            if (tick < 39)
                pad = 2048;
            else if (driver.x < 188)
                pad = 256;
            else if (nearbyRide() == 14)
                taps = 16;
        } else {
            Vector2 path[] = {{192, 128}, {0, 128}, {0, 192}, yard};
            if (turn < 3 && Vector2Distance(path[turn], driver) < 10)
                turn++;
            Vector2 to = Vector2Subtract(path[turn], driver);
            float a = arc(atan2f(to.x, -to.y) - heading - .116f * steer);
            pad = 1 | (fabsf(a) > .09f ? (a > 0 ? 2048 : 1024) : 0) | (fabsf(a) > .31f ? 2 : 0);
            if (turn == 3 && Vector2Length(to) < 9 + motor * motor / 84) {
                pad = motor > 2 ? 512 : 0;
                if (atHandoff() && motor <= 2)
                    taps = 32;
            }
        }
        fprintf(trace, "%d\n", pad | taps);
        step();
        assert(!inVan(driver, walking ? .38f : 1.36f));
    }
    fclose(trace);
    assert(lastSale && walking && !ride && !job && !wanted && score >= lastSale);
}
