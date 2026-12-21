static void checkGame(void) {
    for (tick = 1; mode == PLAY && tick < 7000; tick++)
        step();
    assert(mode == END && !earned && fuel == 0);
    // Orbiting drones can sink a hull independently of the oxygen clock.
    mode = PLAY;
    tick = 0;
    reset();
    shield = 1;
    hull = foe(0);
    step();
    assert(mode == END && shield == 0 && !earned && fuel > 0);
    // A mining pulse at point blank range restores a shield and oxygen.
    mode = PLAY;
    reset();
    pad = 1;
    for (tick = 1; tick <= 73; tick++)
        step();
    assert(Vector2Distance(hull, goal()) <= 2);
    int before = fuel;
    taps = 2;
    pad = 0;
    step();
    assert(perfect && harvest == 1 && shield == 5 && fuel == before + 179);
    taps = 0;
    velocity = V(0, 0);
    int base = score;
    for (int i = 0; i < 3; i++) {
        hull = stream[i];
        step();
    }
    assert(treasures == 7 && turbo && boosts == 1 && score == base + 1000);
    step();
    assert(boosts == 1 && score == base + 1000);
    // Pulse pressed just before cooldown ends fires once upon recharge.
    pulse = 3;
    taps = 2;
    step();
    taps = 0;
    step();
    step();
    assert(!buffer && pulse == 66);
    FILE *trace = fopen(".work/crystal-input.txt", "w");
    assert(trace);
    for (difficulty = EASY; difficulty <= REMIX; difficulty++) {
        mode = PLAY;
        reset();
        assert(harvest == 0 && score == 0 && shield > 0 && fuel > 0);
        for (tick = 1; mode == PLAY && tick < 7200; tick++) {
            Vector2 diff = Vector2Subtract(goal(), hull);
            float turn = atan2f(diff.x, -diff.y) - yaw - .16f * steer;
            turn = atan2f(sinf(turn), cosf(turn));
            pad = turn < -.05f ? 1024 : turn > .05f ? 2048 : 0;
            if (fabsf(turn) < .38f)
                pad |= 1;
            taps = Vector2Length(diff) < 4.35f && !pulse ? 2 : 0;
            if (difficulty == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
        }
        assert(boosts > 0 && streak > 0);
        assert(mode == END && earned && harvest == COUNT && shield > 0 && fuel > 0);
    }
    fclose(trace);
}
