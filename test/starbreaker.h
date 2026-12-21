static void checkRun(int tier, FILE *trace) {
    pad = taps = 0;
    mode = PLAY;
    difficulty = tier;
    medals = 0;
    tick = 0;
    reset();
    assert(shield == hullMax && wave == 1);
    for (int i = 0; i < 4000 && mode == PLAY; i++) {
        tick++;
        step();
    }
    assert(mode == END && !earned);
    mode = PLAY;
    tick = 0;
    reset();
    bool relay = false, boost = false, parry = false, rocket = false;
    int target = -1;
    bool baited = false;
    for (int i = 0; i < 5400 && mode == PLAY; i++) {
        if (retrieval.active) {
            int target = retrieval.rescued[0] ? retrieval.rescued[1] ? -1 : 1 : 0;
            Vector3 goal = target < 0 ? wreck() : retrieval.pod[target];
            Vector3 p = sub(goal, ship);
            float x = atan2f(p.x, -p.z) - yaw;
            x = atan2f(sinf(x), cosf(x));
            float y = atan2f(p.y, hypotf(p.x, p.z)) - pitch;
            pad = taps = 0;
            if (fabsf(x) > .065f)
                pad |= x < 0 ? 1024 : 2048;
            if (fabsf(y) > .055f)
                pad |= y < 0 ? 512 : 256;
            if (dot3(unit(p), sight) > .975f && Vector3Length(p) > 48)
                pad |= 32;
            if (retrieval.age > 22 &&
                ((target >= 0 && nearestPod() == target) || retrieval.tow >= 0))
                pad |= 4;
            if (target < 0 && canReach(goal, .966f))
                pad |= 1;
            if (tier == ARCADE)
                fprintf(trace, "%d\n", pad);
            tick++;
            step();
            if (raid.active)
                assert(rescued() == 2 && raid.suit == hullMax + 2);
            continue;
        }
        if (raid.active) {
            pad = taps = 0;
            int i = raid.deck * 2;
            if (i < 6 && !raid.guardBot[i].hp)
                i++;
            bool travel =
                raid.p.z > 3 + doors[raid.deck > 2 ? 2 : raid.deck] + (raid.deck < 3 ? 9 : 0);
            Vector3 d = travel ? P(0, 0, -1) : sub(raid.guardBot[i].p, raid.p);
            float a = atan2f(d.x, -d.z) - raid.heading;
            a = atan2f(sinf(a), cosf(a));
            if (fabsf(a) > .022f)
                pad |= a < 0 ? 1024 : 2048;
            if (travel && fabsf(a) < .024f)
                pad |= 256;
            if (!travel && fabsf(a) < .08f) {
                pad |= 1;
                if (!raid.bomb)
                    taps |= 4;
            }
            if (raid.deck == 1) {
                pad = taps = 0;
                if (raid.p.z > -16) {
                    if (fabsf(raid.heading) > .023f)
                        pad = raid.heading > 0 ? 1024 : 2048;
                    else
                        pad = 256;
                } else if (!raid.jam && fabsf(phaseError()) < .09f)
                    taps = 8;
            }
            if (raid.ambush)
                baited = true;
            if (raid.deck == 2 && raid.guardBot[4].hp && raid.p.z < -28 && !raid.salvo && !baited) {
                float a = atan2f(-4 - raid.p.x, raid.p.z + 36) - raid.heading;
                pad = fabsf(a) > .03f ? (a < 0 ? 1024 : 2048) : 0;
                if (fabsf(a) < .7f && Vector3Distance(raid.p, emplacements[4]) > 2.35f)
                    pad |= 256;
                taps = 0;
            }
            if (raid.salvo && trapped() == 4) {
                pad = 0;
                taps = 0;
            }
            if (raid.salvo && raid.salvo < 59 && Vector3Distance(raid.p, raid.strike) < 2.55f) {
                pad = raid.strike.x > 1 ? 16 : 32;
                taps = 0;
            }
            for (int j = 0; j < 32; j++)
                if (!raid.cell && raid.plasma[j].life &&
                    Vector3Distance(raid.p, raid.plasma[j].p) < 3)
                    taps |= 2;
            if (tier == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            tick++;
            step();
            continue;
        }
        if (target < 0 || target >= count() || !active(target)) {
            target = -1;
            float closest = -2;
            for (int j = 0; j < count(); j++)
                if (active(j)) {
                    float a = dot3(sight, unit(sub(bots[j].p, ship)));
                    if (a > closest) {
                        target = j;
                        closest = a;
                    }
                }
        }
        if (i % 4 == 0) {
            pad = 1;
            if (target >= 0) {
                Vector3 p = sub(bots[target].p, ship);
                float x = atan2f(p.x, -p.z) - yaw;
                x = atan2f(sinf(x), cosf(x));
                float y = atan2f(p.y, hypotf(p.x, p.z)) - pitch;
                if (fabsf(x) > .095f)
                    pad |= x < 0 ? 1024 : 2048;
                if (fabsf(y) > .08f)
                    pad |= y < 0 ? 512 : 256;
                if (i < 60 || (Vector3Length(p) > 40 && hypotf(ship.x, ship.z) < 29))
                    pad |= 32;
                if (i > 80)
                    pad |= 4;
            }
        }
        taps = 0;
        if (!charge)
            for (int j = 0; j < 64; j++)
                if (closeBolt(bolts[j]))
                    taps = 2;
        if (tier == ARCADE)
            fprintf(trace, "%d\n", pad | taps);
        tick++;
        step();
        if (guarded()) {
            relay = true;
            assert(bots[0].hp == bossMax);
        }
        if (overdrive)
            boost = true;
        if (counter)
            parry = true;
        if (missile.life)
            rocket = true;
    }
    if (!earned)
        fprintf(stderr, "lost tier %d tick %d deck %d suit %d z %f x %f\n", tier, tick, raid.deck,
                raid.suit, raid.p.z, raid.p.x);
    assert(baited);
    assert(raid.active && raid.boom == 94 && raid.suit > 0);
    assert(relay && boost && rocket);
    if (tier == ARCADE)
        assert(parry);
    assert(mode == END && earned && wave == 4 && shield > 0);
}

// Isolate timing boundaries in addition to the full input-only victories.
static void checkMachines(void) {
    mode = PLAY;
    difficulty = ARCADE;
    reset();
    board();
    raid.deck = 1;
    raid.p = P(0, 1.6, -17);
    raid.guardBot[0].hp = raid.guardBot[1].hp = 0;
    int initial = raid.guardBot[2].hp;
    raid.heading = atan2f(4.1f, 3);
    pad = 1;
    taps = 4;
    step();
    assert(raid.guardBot[2].hp == initial && !raid.fire && !raid.bomb);
    pad = 0;
    taps = 8;
    step();
    assert(raid.jam && raid.guardBot[2].hp == initial);
    raid.cycle = period() / 4;
    step();
    assert(raid.guardBot[2].hp == initial);
    raid.jam = 0;
    raid.p.x = 3.2f;
    step();
    assert(!onLine() && raid.guardBot[2].hp == initial);
    raid.p.x = 0;
    raid.cell = 95;
    step();
    assert(onLine() && !raid.guardBot[2].hp && !raid.cell && raid.feedback);
    for (int block = 0; block <= 1; block++) {
        board();
        raid.deck = 2;
        raid.p = P(0, 1.6, -32);
        int suit = raid.suit;
        taps = 0;
        step();
        assert(raid.salvo == warningTime());
        raid.salvo = 1;
        taps = block ? 2 : 0;
        step();
        assert(raid.suit == suit - 1 + block && raid.blastAge);
    }
    for (int fresh = 0; fresh <= 1; fresh++) {
        board();
        raid.deck = 3;
        raid.p = P(0, 1.6, -34);
        raid.guard = fresh ? 0 : 25;
        taps = fresh ? 2 : 0;
        // A spread touching the barrier can only counter once per volley.
        for (int j = 0; j < 3; j++)
            raid.plasma[j] = (Mote){raid.p, P(0, 0, 0), 8, ROSE};
        step();
        assert(raid.guardBot[6].hp == 31 - 6 * fresh && !!raid.reflected == fresh);
    }
    pad = taps = 0;
}

static void checkGrapple(void) {
    mode = PLAY;
    difficulty = ARCADE;
    reset();
    bots[0].p = P(0, 43, 0);
    ship = P(0, 43, 32);
    openBay();
    // Finishing a wave with the trigger held must never skip the choice.
    pad = 1;
    for (int i = 0; i < 70; i++)
        retrieve();
    assert(!raid.active && !retrieval.armed && !retrieval.latch);
    pad = 0;
    retrieve();
    yaw = PI;
    axes();
    pad = 2;
    for (int i = 0; i < 58; i++)
        retrieve();
    assert(canReach(wreck(), .938f));
    pad = 1;
    for (int i = 0; i < 15; i++)
        retrieve();
    assert(retrieval.latch == 15);
    pad = 0;
    retrieve();
    assert(!retrieval.latch && !raid.active);
    retrieval.fuel = 1;
    retrieve();
    assert(!retrieval.fuel && nearestPod() < 0);
    pad = 1;
    for (int i = 0; i < 64 && !raid.active; i++)
        retrieve();
    assert(raid.active && !retrieval.active && !rescued() && raid.suit == hullMax);
    reset();
    assert(!retrieval.active && !raid.active);
    pad = 0;
}
static void checkGame(void) {
    checkGrapple();
    checkMachines();
    FILE *trace = fopen(".work/starbreaker-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++)
        checkRun(i, trace);
    fclose(trace);
    mode = PLAY;
    pad = taps = 0;
    reset();
    assert(!raid.active);
    board();
    assert(!passable(P(0, 1.6, -13)) && !laneClear(raid.p, emplacements[2]));
    pad = 32;
    step();
    assert(raid.p.x > 0);
    pad = 0;
    taps = 2;
    step();
    assert(raid.guard && raid.cell);
    taps = 0;
    board();
    medals = 0;
    for (int i = 0; i < 1800 && mode == PLAY; i++) {
        tick++;
        step();
    }
    assert(mode == END && !raid.suit);
    mode = PLAY;
    reset();
    Vector3 start = ship;
    for (int i = 0; i < 120; i++) {
        pad = 2048;
        pilotInput();
    }
    assert(Vector3Distance(start, ship) < .01f && sight.x < -.8f);
    pad = 32;
    for (int i = 0; i < 20; i++)
        pilotInput();
    assert(ship.x < -5);
    reset();
    pad = 16;
    for (int i = 0; i < 10; i++)
        pilotInput();
    assert(ship.z > start.z);
    taps = 8;
    pad = 0;
    pilotInput();
    assert(!firstPerson);
    reset();
    assert(firstPerson);
    taps = 0;
    ship = repair;
    shield -= 2;
    pilotInput();
    assert(recovery > 0 && !repairLive && shield == hullMax - 1 && score == 450);
    reset();
    pad = 32;
    Tower b = towers[0];
    ship = add(b.center, P(0, 0, b.half.z + 1.23f));
    assert(covered(ship, sub(b.center, P(0, 0, b.half.z + 3))));
    pilotInput();
    assert(shield == hullMax - 1);
    reset();
    pad = 0;
    taps = 2;
    bolts[0] = (Mote){.p = add(ship, P(0, 0, -19)), .life = 30};
    step();
    assert(!bolts[0].life && score == 60 && charge == 181 && !counter && !overdrive);
    reset();
    bolts[0] = (Mote){.p = add(ship, P(0, 0, -5)), .life = 30};
    step();
    assert(!bolts[0].life && score == 560 && charge == 85 && counter && overdrive);
    reset();
    assert(!counter && !overdrive && !charge && !score && !guarded());
}
