static void checkRun(int tier, FILE *trace, bool lift) {
    pad = taps = 0;
    mode = PLAY;
    difficulty = tier;
    medals = 0;
    tick = 0;
    reset();
    assert(stage == 0 && reactors == 3 && rounds == (tier == EASY ? 11 : tier == ARCADE ? 8 : 6));
    pad = 1;
    for (int i = 0; i < 400 && mode == PLAY; i++) {
        tick++;
        step();
    }
    assert(mode == END && !earned);
    mode = PLAY;
    tick = 0;
    reset();
    int used = 0, hold = 0, ammo = 0, before = 0;
    Vector3 predicted = {0};
    for (int i = 0; i < 5000 && mode == PLAY; i++) {
        pad = 0;
        if (lift && stage == used && stage < 3) {
            // Use a different cell at each plant. Extract it, sweep across
            // the wall and wait for the load to steady above the target.
            int source = (int[]){5, 2, 6}[stage];
            int target = (int[]){10, 11, 0}[stage];
            if (crane.flying) {
                assert(Vector3Distance(predicted, landingPoint()) < .001f);
            } else {
                int k = 0;
                while (k < blockCount && (slabs[k].column != (crane.carrying ? target : source) ||
                                          slabs[k].kind != (crane.carrying ? 2 : 3)))
                    k++;
                assert(k < blockCount);
                Vector3 goal = slabs[k].p;
                if (crane.carrying && stage == 1)
                    goal.y = 3.52f;
                float x = goal.x - aim.x, y = goal.y - aim.y;
                if (fabsf(x) > .13f)
                    pad |= x < 0 ? 1024 : 2048;
                if (fabsf(y) > .13f)
                    pad |= y < 0 ? 512 : 256;
                if (!crane.carrying && !pad) {
                    ammo = rounds;
                    before = reactors;
                    pad = 4;
                } else if (crane.carrying) {
                    if (fabsf(x) < .23f && fabsf(y) < .18f)
                        hold++;
                    if (hold < 26)
                        pad |= 4;
                    else
                        predicted = landingPoint();
                }
            }
        } else if (flight == 8)
            pad = 2;
        else if (!flight && !squeeze && reactors)
            for (int j = stage == 3 && reactors > 1; j < blockCount; j++)
                if (slabs[j].kind == 2) {
                    if (fabsf(slabs[j].v.y) > .01f)
                        break;
                    Vector3 point = slabs[j].p;
                    if (stage == 3) {
                        point = rotor(j, tick + 21);
                    }
                    float x = point.x - aim.x, y = point.y - aim.y;
                    if (fabsf(x) > .15f)
                        pad |= x < 0 ? 1024 : 2048;
                    if (fabsf(y) > .15f)
                        pad |= y < 0 ? 512 : 256;
                    if (!pad)
                        pad = 1;
                    break;
                }
        if (tier == ARCADE)
            fprintf(trace, "%d\n", pad | taps);
        tick++;
        step();
        if (lift && hold >= 26 && !crane.carrying) {
            assert(Vector3Distance(blast, predicted) < .001f);
            printf("Crane stage %d hit %d reactors at %d, shells %d\n", stage, before - reactors,
                   tick, rounds);
            assert(rounds >= ammo && before > reactors);
            used++;
            hold = 0;
        }
        if (stage == 3 && reactors > 1)
            assert(heart == 3);
    }
    if (lift) {
        assert(used == 3);
        printf("Hoist final %d at %d\n", score, tick);
    }
    assert(heart == 0);
    assert(mode == END && earned && stage == 3 && !reactors);
}

static void checkGame(void) {
    FILE *trace = fopen(".work/ironworks-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++)
        checkRun(i, trace, false);
    fclose(trace);
    trace = fopen(".work/ironworks-crane-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++)
        checkRun(i, trace, true);
    fclose(trace);
    // A swinging cell keeps moving after release. Holding fire during
    // the throw cannot spend ammo or cancel the charge.
    mode = PLAY;
    difficulty = ARCADE;
    pad = taps = tick = 0;
    reset();
    aim = P(-1.18f, 1.52f, .45f);
    int source = powderNear();
    assert(source >= 0);
    for (int i = 0; i < 37; i++) {
        pad = 5 | (i < 18 ? 0 : 2048);
        tick++;
        step();
        assert(!flight && rounds == 8 && crane.carrying);
    }
    assert(slabs[source].kind == 0 && slabs[source + 1].p.y < 1.53f);
    Vector3 lead = landingPoint();
    assert(lead.x > crane.p.x + 1);
    pad = 1;
    for (int i = 0; i <= THROW_TICKS; i++) {
        tick++;
        step();
    }
    assert(!crane.carrying && Vector3Distance(blast, lead) < .001f && rounds == 8);
    pad = 4;
    aim = P(5.9f, 1.52f, .45f);
    step();
    assert(crane.carrying);
    reset();
    assert(!crane.carrying && !crane.flying && !crane.lift);
    // The same shot between stacked reactors misses both with an ordinary shell.
    mode = PLAY;
    difficulty = ARCADE;
    pad = taps = tick = 0;
    reset();
    stage = 1;
    buildStacks();
    shell = P(-6.32f, 3.52f, 0);
    detonate();
    assert(reactors == 5 && !reward);
    buildStacks();
    int original = rounds;
    aim = shell;
    for (int i = 0; i < 33; i++) {
        pad = i == 0 ? 1 : i == 13 ? 2 : 0;
        tick++;
        step();
        if (i == 20)
            assert(squeeze && charged && rounds == original - 1);
    }
    assert(combo == 2 && reactors == 3 && reward && rounds == original);
    stage = 3;
    buildStacks();
    shell = slabs[0].p;
    detonate();
    assert(reactors == 6 && heart == 3);
    reset();
    assert(!reward && !squeeze && !magnet && !charged && !score);
}
