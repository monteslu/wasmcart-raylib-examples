static void checkSkyjack(void) {
    FILE *out = fopen(".work/neon-bike-input.txt", "w");
    assert(out);
    districtStart = 3;
    for (int tier = EASY; tier <= REMIX; tier++) {
        difficulty = tier;
        mode = PLAY;
        banked = 0;
        reset();
        int stop = 0;
        Vector2 stops[] = {{192, 0}, {0, 0}, {0, 128}, {128, 128}};
        for (tick = 1; tick < 3800 && mode == PLAY; tick++) {
            taps = pad = 0;
            if (rotors) {
                float gap = driver.y - target.y;
                pad = (deflector ? 0 : 32) | (gap > 20 ? 1 : gap < 14 ? 512 : 0);
            } else if (!cash) {
                float gap = driver.y - target.y;
                if (!walking) {
                    if (gap < 4.2f && fabsf(motor) < 5.9f)
                        taps = 16;
                    else if (gap < motor * motor / 84 + 3.6f && motor > 1)
                        pad = 512;
                    else if (gap > 3.9f)
                        pad = 1;
                } else {
                    Vector2 d = Vector2Subtract(target, driver);
                    float a = arc(atan2f(d.x, -d.y) - heading);
                    if (fabsf(a) > .09f)
                        pad = a > 0 ? 2048 : 1024;
                    else
                        pad = 1;
                }
            } else if (walking) {
                if (nearbyRide() == 0)
                    taps = 16;
                else {
                    Vector2 d = Vector2Subtract(parked, driver);
                    float a = arc(atan2f(d.x, -d.y) - heading);
                    pad = fabsf(a) > .09f ? (a > 0 ? 2048 : 1024) : 1;
                }
            } else {
                if (stop < 3 && Vector2Distance(driver, stops[stop]) < 10)
                    stop++;
                Vector2 v = Vector2Subtract(stops[stop], driver);
                float a = arc(atan2f(v.x, -v.y) - heading - .115f * steer);
                pad =
                    1 | (fabsf(a) > .095f ? (a > 0 ? 2048 : 1024) : 0) | (fabsf(a) > .34f ? 2 : 0);
            }
            if (tier == ARCADE)
                fprintf(out, "%d\n", pad | taps);
            step();
        }
        assert(mode == END && cash == 8100 && banked == 8);
    }
    fclose(out);
    mode = PLAY;
    reset();
    assert(nitroReady && !nitro);
    rotors = 0;
    taps = 32;
    pad = 1;
    step();
    assert(!nitroReady && nitro);
    // Idle under a marked pulse. No damage is taken outside its radius.
    banked = taps = 0;
    reset();
    pad = 0;
    for (tick = 1; tick <= 12; tick++) {
        pad = 32;
        step();
    }
    assert(rotors > 0);
    int before = armor;
    lockPoint = Vector2Add(driver, V(6, 0));
    volley = 1;
    step();
    assert(armor == before);
    pad = 0;
    for (int i = 0; i < before; i++) {
        lockPoint = driver;
        volley = 1;
        step();
    }
    assert(mode == END && !strcmp(result, "PULSE OVERLOAD"));
    mode = PLAY;
    reset();
    assert(rotors && !falling && !cash && armor == before && ride == BIKE);
    districtStart = 0;
    chooseBike = true;
    reset();
    assert(walking && ride == BIKE);
    taps = 16;
    step();
    assert(ridingBike() && !wanted);
    chooseBike = false;
}
