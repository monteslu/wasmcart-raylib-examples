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
    for (int i = 0; i < 5400 && mode == PLAY; i++) {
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
    assert(relay && boost && rocket);
    if (tier == ARCADE)
        assert(parry);
    assert(mode == END && earned && wave == 4 && shield > 0);
}

static void checkGame(void) {
    FILE *trace = fopen(".work/starbreaker-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++)
        checkRun(i, trace);
    fclose(trace);
    mode = PLAY;
    pad = taps = 0;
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
