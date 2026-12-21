#pragma once
static void checkSearch(void) {
    districtStart = 4;
    mode = PLAY;
    taps = pad = tick = banked = 0;
    reset();
    driver = V(0, 0);
    alertCops(3);
    patrol[0] = V(0, 24);
    patrol[1] = V(0, -96);
    patrol[2] = V(-128, 0);
    streetStep();
    assert(!unseen);
    // Slip around a corner. A second location behind cover must produce
    // the same steering, even though it lies within detection range.
    driver = V(24, 0);
    assert(!sight(driver, patrol[0]) && Vector2Distance(driver, patrol[0]) < WATCH_RANGE);
    streetStep();
    assert(unseen == 1 && Vector2Length(lastSeen) == 0);
    Vector2 aim = pursuitPoint(patrol[0], 0);
    driver = V(25, 0);
    assert(!sight(driver, patrol[0]));
    assert(Vector2Distance(pursuitPoint(patrol[0], 0), aim) == 0);
    unseen = 120;
    assert(Vector2Distance(searchPoint(1), searchPoint(2)) > 60);
    driver = V(0, 11);
    streetStep();
    assert(!unseen && Vector2Distance(driver, lastSeen) == 0);
    driver = V(192, 192);
    for (int i = 1; i < escapeTime(); i++)
        streetStep();
    assert(wanted == 3 && unseen == escapeTime() - 1);
    streetStep();
    assert(!wanted && score == 500);
}
static void checkBuyer(void) {
    checkSearch();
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
    printf("Quinn paid $%d at frame %d\n", lastSale, tick);
    assert(lastSale && walking && !ride && !job && !wanted && score >= lastSale);
}
