static void checkRescue(void) {
    FILE *trace = fopen(".work/sunskip-input.txt", "w");
    assert(trace);
    matchMode = false;
    rescueMode = true;
    for (int level = EASY; level <= REMIX; level++) {
        difficulty = level;
        pad = button = 0;
        mode = PLAY;
        reset();
        reserve = .01f;
        step();
        assert(mode == END && reserve <= 0);
        mode = PLAY;
        reset();
        assert(!safe && !damage && passenger < 0 && reserve > 0);
        // A brief button tap must retract the cable without picking up a
        // survivor. Flying into the same fire repeatedly destroys the engine.
        pad = 1;
        for (int i = 0; i < 20; i++)
            step();
        assert(rope > 2 && passenger < 0);
        pad = 0;
        for (int i = 0; i < 20; i++)
            step();
        assert(rope < .3f && !safe);
        for (int i = 0; i < 560 && mode == PLAY; i++) {
            heli = Vector3Add(fireSpot(0), P(4, 8, 0));
            step();
        }
        assert(mode == END && damage >= 3 && reserve > 0 && !safe);
        mode = PLAY;
        reset();
        for (tick = 1; tick < 5000 && mode == PLAY; tick++) {
            Vector3 destination = incidentPoint(closestLanding());
            Vector3 aim =
                Vector3Subtract(destination, Vector3Add(heli, Vector3Scale(speed3, .185f)));
            float distance = lateralGap(destination, heli);
            if (level == REMIX && safe == 1 && heli.x > -71 && heli.x < -31)
                aim.z = -44 - heli.z;
            pad = 0;
            if (distance < 4.1f) {
                pad = 2;
                if (passenger < 0 && safe < 4)
                    pad |= 1;
            }
            if (fabsf(aim.x) > .78f)
                pad |= aim.x > 0 ? 2048 : 1024;
            if (fabsf(aim.z) > .78f)
                pad |= aim.z > 0 ? 512 : 256;
            if (level == ARCADE)
                fprintf(trace, "%d\n", pad);
            step();
        }
        assert(mode == END && safe == 4 && score >= 5000 && reserve > 0);
    }
    pad = button = 0;
    fclose(trace);
}
