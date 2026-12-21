#pragma once
static void wireRun(int tier, bool badge, bool publish, FILE *trace, bool detour) {
    mode = PLAY;
    districtStart = 4;
    banked = 0;
    difficulty = tier;
    pad = taps = tick = 0;
    reset();
    if (detour) {
        // Leave Mica, drive up the block, then walk back to start her story.
        trace = fopen(".work/neon-tour-input.txt", "w");
        assert(trace);
        for (tick = 1; tick <= 96; tick++) {
            taps = tick == 2 || tick == 62 ? 16 : 0;
            pad = tick >= 3 && tick <= 34 ? 1 : tick >= 35 && tick < 49 ? 512 :
                  tick >= 64 && tick < 94 ? 1024 : 0;
            fprintf(trace, "%d\n", pad | taps);
            step();
            if (tick == 34)
                assert(roaming && !walking && motor > 9);
        }
        tick--;
        assert(walking && onWire() && !wire.age && parked.y < 55);
    }
    int prev = -1, hold = 0;
    bool decoy = false;
    while (tick < 4400 && mode == PLAY) {
        if (prev != wire.phase) {
            prev = wire.phase;
            hold = 0;
        }
        Vector2 dest = wire.separated ? wire.jun : target;
        Vector2 to = Vector2Subtract(dest, driver);
        float distance = Vector2Length(to);
        float angle = arc(atan2f(to.x, -to.y) - heading);
        taps = pad = 0;
        if (fabsf(angle) > .026f)
            pad = angle < 0 ? 1024 : 2048;
        if (distance > 2.32f && fabsf(angle) < .2f)
            pad |= (wire.phase == PRESS || distance < 5) ? 256 : 1;
        if (wire.phase == EXTRACTION && !decoy && distance < 47) {
            taps = 32;
            decoy = true;
        }
        if (wireNear(target) && fabsf(angle) < .22f) {
            hold++;
            if (hold >= 34) {
                if (wire.phase == SPLICE && !wire.insider) {
                    if (fabsf(.5f + .46f * sinf((wire.clock + 1) * (tier == EASY ? .038f : .055f)) -
                              pinCenter()) < pinSize() * .8f)
                        taps = 8;
                } else if (wire.phase == PRESS && Vector2Distance(wire.jun, broadcast) >= 5)
                    taps = 0;
                else
                    taps = ((!badge && wire.phase == TIPOFF) || (!publish && wire.phase == WITNESS))
                               ? 32
                               : 8;
            }
        }
        if (trace)
            fprintf(trace, "%d\n", pad | taps);
        tick++;
        step();
    }
    if (detour)
        fclose(trace);
    assert(mode == END && (banked & 16) && score >= 6500);
    assert(wire.insider == badge && wire.pins == (badge ? 1 : 3));
    if (publish)
        assert(wire.phase == PRESS && (!badge || wire.alert == 0));
    else
        assert(decoy && wire.phase == EXTRACTION && wire.charges == 2);
}
static void checkWire(void) {
    FILE *press = fopen(".work/neon-wire-input.txt", "w"),
         *fence = fopen(".work/neon-fence-input.txt", "w");
    assert(press && fence);
    for (int tier = EASY; tier <= REMIX; tier++) {
        wireRun(tier, true, true, tier == ARCADE ? press : NULL, false);
        wireRun(tier, false, false, tier == ARCADE ? fence : NULL, false);
    }
    wireRun(ARCADE, true, true, NULL, true);
    wireRun(ARCADE, false, true, NULL, false);
    wireRun(ARCADE, true, false, NULL, false);
    fclose(press);
    fclose(fence);
    mode = PLAY;
    pad = taps = 0;
    reset();
    assert(!wire.phase && !wire.alert && walking);
    wire.phase = SPLICE;
    target = relay;
    driver = relay;
    taps = 8;
    for (int i = 0; i < 4; i++)
        step();
    assert(wire.alert == 1 && wire.fee == 650 && !wire.pins);
    taps = 32;
    step();
    assert(wire.lure && wire.charges == 2);
    taps = 0;
    wire.lure = 0;
    wire.agents[0] = driver;
    for (int i = 0; i < 80 && mode == PLAY; i++)
        step();
    assert(mode == END && !strcmp(result, "EVIDENCE SEIZED"));
    mode = PLAY;
    reset();
    wire.phase = LOOKOUT;
    wire.age = 8500;
    step();
    assert(mode == END && !strcmp(result, "EVIDENCE ERASED"));
    districtStart = 0;
    mode = PLAY;
    banked = 16;
    reset();
    driver = traffic(9);
    alertCops(3);
    unseen = 10;
    taps = 16;
    step();
    assert(!walking && wanted == 1);
    banked = 0;
    taps = 0;
    reset();
}
