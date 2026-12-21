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
