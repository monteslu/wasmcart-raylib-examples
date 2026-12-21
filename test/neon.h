static void checkGame(void) {
    FILE *trace = fopen(".work/neon-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++) {
        difficulty = i;
        mode = PLAY;
        reset();
        pad = taps = 0;
        for (tick = 1; tick < 240; tick++)
            step();
        assert(mode == PLAY && !job && deadline == 0);
        taps=16;
        step();
        assert(walking && Vector2Distance(parked,driver)>2);
        taps=2;
        step();
        assert(jumpY>0);
        taps=16;
        step();
        assert(!walking && Vector2Distance(parked,driver)==0);
        taps=0;
        pad = 512;
        for (int j = 0; j < 70; j++)
            step();
        assert(motor < 0 && driver.y > 128);
        reset();
        pad = 0;
        driver = tokens[0];
        step();
        assert(scenic == 1 && score == 300);
        reset();
        driver = target;
        step();
        assert(job == 1 && deadline > 0);
        for (tick = 1; tick < 1000 && mode == PLAY; tick++)
            step();
        assert(mode == END && !earned && danger >= 1);
        mode = PLAY;
        reset();
        assert(!danger && !job && !score);
        deadline = .001f;
        job = 1;
        step();
        assert(mode == END && !earned && deadline <= 0);
        mode = PLAY;
        reset();
        const Vector2 stops[] = {{192, 64},    {192, -64},  {64, -64}, {-128, -64},
                                 {-128, -128}, {-128, 128}, {128, 128}};
        int order = 0;
        for (tick = 1; tick < 7000 && mode == PLAY; tick++) {
            Vector2 destination = stops[order];
            if (i == REMIX && order >= 2)
                destination.x = -destination.x;
            Vector2 to = Vector2Subtract(destination, driver);
            if ((order == 0 && job == 1) || (order == 2 && job == 2) || (order == 4 && job == 3) ||
                (order == 5 && job == 4) || ((order == 1 || order == 3) && Vector2Length(to) < 9)) {
                order++;
                destination = stops[order];
                if (i == REMIX && order >= 2)
                    destination.x = -destination.x;
                to = Vector2Subtract(destination, driver);
            }
            float angle = arc(atan2f(to.x, -to.y) - heading - .116f * steer);
            pad = 1;
            if (fabsf(angle) > .09f)
                pad |= angle > 0 ? 2048 : 1024;
            if (fabsf(angle) > .31f)
                pad |= 2;
            if (i == ARCADE)
                fprintf(trace, "%d\n", pad);
            step();
        }
        assert(mode == END && earned && job == 4 && score >= 4500);
    }
    fclose(trace);
}
