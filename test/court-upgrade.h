static void checkRally(void) {
    difficulty = ARCADE;
    button = 0;
    tick = 0;
    reset();
    for (int i = 0; i < 98; i++) {
        tick++;
        step();
    }
    assert(rally == 1 && last == 0 && v.x > 0 && v.y < 0);
    serve(0);
    wait = 3;
    button = A;
    step();
    button = 0;
    step();
    step();
    step();
    assert(side[0].p.y < 358);
    serve(0);
    wait = 0;
    ball = V(side[0].p.x + 12, 318);
    button = B;
    step();
    assert(rally == 1 && side[0].cool == 38 && drive && v.x > 10);
    button = 0;
    serve(0);
    wait = 0;
    ball = V(side[0].p.x + 45, 358);
    v = V(0, 0);
    step();
    assert(!rally);
    ball = V(side[0].p.x, 330);
    last = 0;
    rally = 1;
    v = V(0, -5);
    step();
    assert(rally == 1 && v.y < 0);
    reset();
}

static void testStarfall(void) {
    mode = PLAY;
    difficulty = ARCADE;
    reset();
    wait = 0;
    ball = V(398, 126);
    v = V(8, -1);
    rally = 1;
    pad = 4;
    step();
    assert(!falling && requestDive && charge[0] == STARS);
    pad = 0;
    for (int i = 0; i < 4; i++)
        step();
    assert(falling && !charge[0] && v.y > 10 && v.x < 2);
    ball = V(side[1].p.x, 315);
    step();
    assert(!falling && last == 1 && v.y < 0);
    serve(0);
    assert(!charge[0] && !requestDive);
    reset();
    // Reverse a CPU dive with a four-frame dash. The two energy banks
    // are independent, even if the return immediately sets up another dive.
    wait = 0;
    charge[0] = 0;
    falling = 12;
    rally = last = 1;
    ball = V(side[0].p.x + 12, 308);
    v = V(0, 11);
    pad = 2;
    step();
    assert(!last && !falling && !strcmp(playCall, "REVERSAL") && charge[0] == STARS);
    assert(charge[1] == STARS);
    pad = 0;
    reset();
    for (int i = 0; i < 7; i++) {
        wait = 0;
        ball = V(140, 369);
        v = V(0, 1);
        step();
    }
    assert(mode == END && !earned && !strcmp(result, "CPU WINS") && !medals);
    mode = PLAY;
    reset();
    FILE *trace = fopen(".work/court-input.txt", "w");
    assert(trace);
    int dives = 0;
    for (tick = 1; tick <= 6500 && mode == PLAY; tick++) {
        pad = 0;
        if (!wait) {
            float target = ball.x > 422 ? 211 : ball.x + v.x * 6 - 13;
            target = Clamp(target, 34, 367);
            float dx = target - side[0].p.x;
            if (fabsf(dx) > 10)
                pad |= dx > 0 ? 2048 : 1024;
            if (ball.x < 410 && fabsf(ball.x - side[0].p.x) < 66 && ball.y > 164 && v.y > 1 &&
                side[0].p.y == 358)
                pad |= 1;
            if (ball.x < 400 && (side[0].points % 3) == 1)
                pad |= 256;
            if (overNet() && !last && charge[0] == STARS && ball.x < 480)
                pad |= 4;
        }
        fprintf(trace, "%d\n", pad);
        step();
        if (falling == 32 && !last) {
            dives++;
            fprintf(stderr, "Dive at %d\n", tick);
        }
    }
    fclose(trace);
    fprintf(stderr, "Court %d-%d in %d frames, score %d, dives %d\n", side[0].points,
            side[1].points, tick - 1, score, dives);
    assert(mode == END && earned && dives >= 2 && saved == score);
    pad = best = score = saved = medals = tick = 0;
    mode = PLAY;
    reset();
}
