static int steerTo(Vector2 dest) {
    Vector2 error = Vector2Subtract(dest, Vector2Add(silk.p, Vector2Scale(silk.v, 1.38f)));
    return (fabsf(error.x) < 4 ? 0
            : error.x < 0      ? 1024
                               : 2048) |
           (fabsf(error.y) < 4 ? 0
            : error.y < 0      ? 256
                               : 512);
}
static void checkSilk(void) {
    nightFlight = true;
    difficulty = ARCADE;
    mode = PLAY;
    reset();
    silk.time = 1;
    step();
    assert(mode == END && !medals);
    mode = PLAY;
    reset();
    silk.ward = 0;
    silk.p = spiderAt(0);
    pad = 1;
    step();
    assert(!silk.weaving && silk.waitRelease && silk.ward && silk.time == 3359);
    reset();
    pad = 2049;
    for (int i = 0; i < 90; i++)
        step();
    assert(!silk.weaving && silk.waitRelease && !silk.caught);
    pad = 0;
    step();
    assert(!silk.waitRelease);
    reset();
    Vector2 center = spiderAt(0);
    silk.count = 4;
    for (int i = 0; i < 4; i++)
        silk.trail[i] = Vector2Add(center, V(i == 0 || i == 3 ? -31 : 31, i < 2 ? -31 : 31));
    sealLoop();
    assert(silk.bonus && silk.webbed[0] && score == 60);
    step();
    pad = 1;
    step();
    assert(!silk.bonus && silk.extended && spool() == 1220);
    pad = 0;
    step();
    pad = 1;
    step();
    assert(!silk.extended && spool() == 610);
    pad = 0;
    FILE *log = fopen(".work/moth-input.txt", "w");
    assert(log);
    for (int tier = EASY; tier <= REMIX; tier++) {
        difficulty = tier;
        best = score = medals = 0;
        mode = PLAY;
        reset();
        int edge = 0, old = -1, combos = 0;
        for (tick = 1; tick < 18000 && mode == PLAY; tick++) {
            if (silk.transition) {
                edge = pad = 0;
            } else {
                int i = 0;
                while (i < totalBuds() && silk.opening[i])
                    i++;
                assert(i < totalBuds());
                if (stage != old) {
                    if (tier == ARCADE)
                        fprintf(stderr, "Pond %d start %d\n", stage, tick);
                    old = stage;
                }
                Vector2 a = lotus(i), b = a;
                if (!i && !poolIndex() && tier <= EXPERT)
                    b = lotus(1);
                float margin = 29;
                float x = a.x - margin, y = fminf(a.y, b.y) - margin;
                float end = b.x + margin, bottom = fminf(390, a.y + margin);
                Vector2 points[] = {{x, y}, {end, y}, {end, bottom}, {x, bottom}, {x, y}};
                if (edge && !silk.weaving)
                    edge = 0;
                int steer = steerTo(points[edge]);
                if (!steer && edge < 4) {
                    edge++;
                    steer = steerTo(points[edge]);
                }
                if (edge == 4 && !steer)
                    edge = 0;
                pad = steer | (edge ? 1 : 0);
                for (int j = 0; j < spiders(); j++)
                    if (!silk.ward && !silk.charge && Vector2Distance(spiderAt(j), silk.p) < 42)
                        pad |= 2;
            }
            if (tier == ARCADE)
                fprintf(log, "%d\n", pad);
            step();
            if (silk.flash == 26 && silk.combo > 1)
                combos++;
        }
        fprintf(stderr, "Flight tier %d at %d, score %d, combos %d, stage %d, caught %d\n", tier,
                tick - 1, score, combos, stage, silk.caught);
        assert(mode == END && medals == (1 << (8 + tier)) && score > 2600);
        if (tier == ARCADE)
            assert(combos);
    }
    fclose(log);
    pad = score = medals = best = 0;
    nightFlight = false;
    difficulty = ARCADE;
    mode = PLAY;
}
