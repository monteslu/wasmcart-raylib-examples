static void checkDispatch(void) {
    readAccount(0);
    wireRun(ARCADE, true, true, NULL, false);
    assert(wallet == 6500 && canContinue);
    Vector2 exit = driver;
    FILE *source = fopen(".work/neon-wire-input.txt", "r");
    FILE *trace = fopen(".work/neon-city-input.txt", "w");
    assert(source && trace);
    int input;
    while (fscanf(source, "%d", &input) == 1)
        fprintf(trace, "%d\n", input);
    fclose(source);
    // Keep the same street, buy a V8, route to Pier Payroll and take the wheel.
    int sequence[][2] = {{0,64}, {8,1}, {0,84}, {2048,1}, {0,48}, {512,1}, {0,60},
                         {512,1}, {0,70}, {1,1}, {0,64}, {1024,1}, {0,38},
                         {1,1}, {0,36}, {16,1}, {0,40}, {1,52}, {0,28}};
    for (int i = 0; i < sizeof sequence / sizeof *sequence; i++)
        for (int j = 0; j < sequence[i][1]; j++) {
            pad = sequence[i][0];
            taps = j ? 0 : pad;
            fprintf(trace, "%d\n", pad);
            age++;
            if (!cityInput() && mode == PLAY) {
                tick++;
                step();
            }
            if (i == 2)
                assert(cityOpen && !canContinue && !score && !Vector2Distance(exit,driver));
            if (i == 10)
                assert(wallet == 500 && vehicleOwned(2) && ride == CUSTOM);
            if (i == 14)
                assert(routing() && pin == 0 && mode == PLAY);
        }
    assert(mode == PLAY && !walking && ride == CUSTOM && !hotCar() && !wanted);
    int stage = 0, corner = 0;
    Vector2 getaway[] = {{192,192},{0,192},{0,128},{128,128}};
    for (int frame = 0; frame < 2700 && mode == PLAY; frame++) {
        taps = pad = 0;
        if (!stage) {
            if (driver.y + motor * motor / 84 < 91)
                pad = 1;
            else if (motor > 3)
                pad = 512;
            else {
                taps = 16;
                stage++;
            }
        } else if (stage == 1) {
            Vector2 to = Vector2Subtract(vaults[0],driver);
            float a = arc(atan2f(to.x,-to.y) - heading);
            if (fabsf(a) > .036f)
                pad = a > 0 ? 2048 : 1024;
            else if (raid < 0 || remaining()) {
                pad = 8;
                if (guards[0].charge == 10 && !gloveWait)
                    taps = 4;
            } else if (!cash)
                pad = 1;
            if (cash)
                stage++;
        } else if (stage == 2) {
            if (nearbyRide() == 0) {
                taps = 16;
                stage++;
            } else {
                Vector2 to = Vector2Subtract(driver,parked);
                float a = arc(atan2f(to.x,-to.y) - heading);
                pad = 512 | (fabsf(a) > .03f ? a > 0 ? 2048 : 1024 : 0);
            }
        } else {
            if (corner < 3 && Vector2Distance(driver, getaway[corner]) < 10)
                corner++;
            Vector2 to = Vector2Subtract(getaway[corner],driver);
            float a = arc(atan2f(to.x,-to.y) - heading - .116f * steer);
            pad = (corner == 3 && Vector2Length(to) < 8 ? 0 : 1) |
                  (fabsf(a) > .09f ? a > 0 ? 2048 : 1024 : 0) | (fabsf(a) > .31f ? 2 : 0);
        }
        fprintf(trace, "%d\n", pad | taps);
        tick++;
        step();
    }
    fclose(trace);
    assert(mode == END && canContinue && wallet == 3000 && banked == 17);
    mode = PLAY;
    // Reload, reject an unaffordable purchase, then recall the V8 free.
    reset();
    readAccount(500*4+2);
    choice = 1;
    dispatchCar();
    assert(!vehicleOwned(1) && wallet == 500 && !ride);
    choice = 2;
    dispatchCar();
    assert(ride == CUSTOM && wallet == 500 && nearbyRide() == 0);
    wanted = 1;
    choice = 0;
    dispatchCar();
    assert(ride == CUSTOM);
    // No in-mission garage shortcut. Keep a purchased bike after a theft
    // and sale, with damage deducted once from the credited payment.
    wanted = 0;
    readAccount(3500 * 4);
    choice = 1;
    dispatchCar();
    assert(ride == BIKE && wallet == 0 && owned == 1);
    roaming = true;
    driver = traffic(9);
    taps = 16;
    step();
    assert(hotCar() && homeRide == BIKE);
    wanted = 0;
    choice = 0;
    dispatchCar();
    assert(hotCar());
    dents = 2;
    int quote = offerPrice();
    driver = yard;
    motor = 0;
    taps = 32;
    step();
    assert(wallet == quote && ride == BIKE && walking);
    step();
    assert(wallet == quote);
    mode = PAUSE;
    taps = 8;
    assert(cityInput() && cityOpen);
    taps = 2;
    assert(cityInput() && !cityOpen && mode == PLAY);
    readAccount(0);
    reset();
}
