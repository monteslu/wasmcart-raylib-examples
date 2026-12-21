static void checkGame(void) {
    shield = 1;
    creatures[0].p = hull;
    step();
    assert(mode == END && !earned && !shield);
    mode = PLAY;
    reset();
    // Both northern passes must stop the skiff before the third pearl.
    for (int i = 8; i < 10; i++) {
        Vector2 middle = Vector2Lerp(lake[routes[i][0]], lake[HYDRA], .47f);
        assert(coast(middle, false) > 0 && coast(middle, true) < 0);
    }
    // A dash passes through a hunter. A pulse clears an incoming shot.
    int before = shield;
    creatures[0].p = hull;
    taps = 2;
    step();
    assert(turbo && shield == before);
    taps = 0;
    pad = 1;
    shots[0] = (Shard){Vector2Add(hull, V(2, 0)), V(0, 0), 60};
    step();
    assert(!shots[0].ttl && pulse > 0 && !creatures[0].life);
    reset();
    pad = 0;
    assert(coast(lake[7], false) > 0);
    for (int i = 1; i <= 4; i++)
        if (i != 2)
            collect(i);
    assert(unlocked() && coast(lake[7], true) < 0);
    collect(5);
    collect(6);
    assert(range() > 7 && shield == 10);
    hull = headPos(0);
    int life = heads[0];
    pad = 1;
    step();
    assert(fight && heads[0] == life);
    pulse = 0;
    fight = 40;
    hull = headPos(0);
    step();
    assert(heads[0] == life - 1);
    FILE *trace = fopen(".work/crystal-input.txt", "w");
    assert(trace);
    for (difficulty = EASY; difficulty <= REMIX; difficulty++) {
        mode = PLAY;
        reset();
        assert(!fight && !harvest && !score && shield > 0);
        int order[] = {3, 5, 1, 0, 4, 6, 2, 7};
        int checkpoint = 0;
        for (tick = 1; tick < 5000 && mode == PLAY; tick++) {
            int i = order[checkpoint];
            Vector2 target = lake[i];
            if (i == 7 && fight) {
                if (exposed() >= 0)
                    target = headPos(exposed());
            }
            float d = Vector2Distance(hull, target);
            if (i != 7 && d < 1.2f && (!i || (treasures & (1 << i))))
                checkpoint++;
            Vector2 v = Vector2Subtract(target, hull);
            pad = 1;
            if (d > (fight ? 3.9f : .6f)) {
                if (fabsf(v.x) > .4f)
                    pad |= v.x < 0 ? 1024 : 2048;
                if (fabsf(v.y) > .4f)
                    pad |= v.y < 0 ? 256 : 512;
            }
            taps = d > 7 && !boostWait ? 2 : 0;
            if (difficulty == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
        }
        assert(mode == END && earned && shield && harvest == 4 && !remaining && fight);
    }
    fclose(trace);
}
