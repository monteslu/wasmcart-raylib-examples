static void checkGame(void) {
    // The player is free to stop, explore and double back.
    for (tick = 1; tick < 100; tick++)
        step();
    assert(mode == PLAY && den.x == 0 && den.y == 6 && score == 0);
    hp = 1;
    wolves[0].p = den;
    step();
    assert(mode == END && !hp && !earned);
    reset();
    mode = PLAY;
    assert(!freeGround(rescue[0]));
    den = Vector2Add(rescue[0], V(0, 2.5f));
    taps = 2;
    for (int i = 0; i < FLOWERS; i++)
        picked[i] = true;
    step();
    assert(!saved && !freed[0] && echo);
    taps = 1;
    step();
    assert(height > 0);
    den = wisps[0];
    height = 1.8f;
    hp = 3;
    taps = 0;
    step();
    assert(caught[0] && hp == 5);
    step();
    assert(hp == 5);
    // A marked volley can be parried with a bark or ignored in Pip's ward.
    reset();
    pad = taps = 0;
    shots[2] = (Barb){den, {0, 0}, 10};
    int initialHP = hp;
    taps = 2;
    step();
    assert(!shots[2].life && hp == initialHP && score == 50);
    for (int i = 0; i < 4; i++) {
        freed[i] = true;
        order[i] = i;
    }
    saved = 4;
    captain = 0;
    shots[2] = (Barb){den, {0, 0}, 10};
    taps = 4;
    step();
    assert(battle && ward && rest[0] && hp == initialHP + 2);
    int life = binding;
    cutRoots(1);
    assert(armored() && binding == life);
    taps = 8;
    step();
    taps = 4;
    step();
    assert(captain == 1 && stagger && binding == life - 3);
    taps = 8;
    step();
    taps = 4;
    step();
    assert(captain == 2 && binding == life - 6);
    taps = 8;
    step();
    taps = 4;
    step();
    assert(captain == 3 && dash && den.y < 6);
    taps = 0;
    // Check the elder's two attack windows and their different counters.
    ward = dash = stagger = invul = 0;
    roundAge = 52;
    hp = 5;
    den = V(0, 0);
    step();
    assert(hp == 4);
    invul = 0;
    roundAge = 52;
    height = 1.6f;
    step();
    assert(hp == 4);
    height = 0;
    roundAge = 110;
    mark = den;
    step();
    assert(hp == 3);
    // The fox passes underneath. Pip can climb from a standing start.
    reset();
    den = canopy[0].p;
    taps = 1;
    pad = 0;
    for (int i = 0; i < 48; i++) {
        step();
        taps = 0;
    }
    assert(perch == -1 && !height && highest == -1);
    freed[0] = true;
    saved = 1;
    captain = order[0] = 0;
    pad = 16;
    for (int i = 0; i < 70; i++) {
        taps = i == 0 || i == 17 ? 1 : 0;
        step();
    }
    assert(perch == 0 && height == canopy[0].y && !hopped && highest == 0);
    pad = 16 | 2048;
    for (int i = 0; i < 50; i++)
        step();
    assert(perch == -1 && !height && nextPerch == 0);
    // Put Wisp in the lead on the last perch and glide beyond the nest.
    den = canopy[ROOST].p;
    height = canopy[ROOST].y;
    perch = ROOST;
    vy = 0;
    freed[2] = true;
    order[1] = 2;
    saved = 2;
    captain = 1;
    pad = 16 | 1 | 2048;
    taps = 1;
    for (int j = 0; j < 72; j++) {
        step();
        taps = 0;
    }
    assert(perch < 0 && gliding && height > 10 && !onBranch(ROOST, den));
    // Landing out of order cannot bypass the song. Ride long enough
    // for both horizontal and vertical movement, then walk off the petal.
    reset();
    pad = taps = 0;
    highest = ROOST;
    tick = 300;
    for (int i = 2; i >= 1; i--) {
        Perch landing = platform(ROOST + i, tick);
        den = landing.p;
        height = landing.y + .12f;
        vy = -.19f;
        perch = -1;
        step();
        assert(perch == ROOST + i && sung == 2 - i && score == (2 - i) * 350);
        tick++;
    }
    for (int j = 0; j < 155; j++, tick++) {
        step();
        Perch ride = platform(ROOST + 1, tick);
        assert(Vector2Distance(ride.p, den) < .001f && fabsf(height - ride.y) < .001f);
        assert(sung == 1 && score == 350);
    }
    pad = 512;
    for (int j = 0; j < 90; j++, tick++)
        step();
    assert(!height && perch == -1 && sung == 1 && !freed[1]);
    // A handoff preserves the jump. Once Pip has jumped twice, swapping
    // back in midair cannot buy another jump. Wisp can slow the descent.
    reset();
    pad = 16;
    taps = 1;
    step();
    assert(leader == -1 && height > 0);
    for (int i = 0; i < 4; i++) {
        freed[i] = true;
        order[i] = i;
    }
    saved = 4;
    captain = 0;
    step();
    assert(leader == 0 && hopped);
    pad = 0;
    taps = 0;
    step();
    assert(leader == -1 && hopped);
    pad = 16;
    taps = 1;
    float before = vy;
    step();
    assert(leader == 0 && vy < before);
    captain = 2;
    taps = 0;
    pad = 17;
    height = 2;
    vy = -.17f;
    step();
    assert(leader == 2 && height > 1.97f);
    captain = 1;
    pad = 16;
    taps = 1;
    wolves[0].p = Vector2Add(den, V(3, 0));
    step();
    assert(diving);
    taps = 0;
    for (int i = 0; i < 5; i++)
        step();
    assert(slam && !wolves[0].hp && !hopped && !height);
    captain = 3;
    pad = 16 | 2048;
    for (int i = 0; i < 9; i++)
        step();
    wolves[1].p = Vector2Add(den, V(1.3f, 0));
    int health = hp;
    step();
    assert(leader == 3 && !wolves[1].hp && hp == health);
    pad = 0;
    FILE *east = fopen(".work/wildwood-bloom-input.txt", "w");
    assert(east);
    FILE *high = fopen(".work/wildwood-canopy-input.txt", "w");
    assert(high);
    FILE *trace = fopen(".work/wildwood-input.txt", "w");
    assert(trace);
    // All four difficulties remain winnable with the fox in front or with handoffs.
    for (int run = 0; run < 10; run++) {
        bool bloom = run == 9, climb = run >= 8;
        int branch = -2, launch = 0;
        bool handoffs = run >= 4;
        difficulty = climb ? ARCADE : run % 4;
        int seen = 0;
        reset();
        mode = PLAY;
        assert(!saved && !score && !buds);
        int way = 0, used = 0;
        int route[] = {-1, 0, 1, 2, 3, -1};
        for (tick = 1; tick < 6000 && mode == PLAY; tick++) {
            int k = route[way];
            if (k >= 0 && (difficulty % 2) == 0)
                k = 3 - k;
            Vector2 dest = k < 0 ? shrine : rescue[k];
            bool ascending = climb && way == 2 && branch <= (bloom?LAST:ROOST);
            if (ascending)
                dest = branch == -2 ? V(-12, -12) : branch == -1 ? V(-15, -5) : platform(branch,tick+10).p;
            Vector2 diff = Vector2Subtract(dest, den);
            if (!ascending && way < 5 && Vector2Length(diff) < 1.24f && (k < 0 || freed[k]))
                way++;
            pad = 2;
            if (handoffs && saved && !battle && !arrival) {
                pad |= 16;
                if (order[captain] == 2 && height > 0)
                    pad |= 1;
            }
            taps = 0;
            if (fabsf(diff.x) > .31f)
                pad |= diff.x > 0 ? 2048 : 1024;
            if (fabsf(diff.y) > .31f)
                pad |= diff.y > 0 ? 512 : 256;
            if (tick % 186 == 57 || ((leader == 0 || leader == 1) && tick % 186 == 73))
                taps = 1;
            if (saved && !arrival && binding) {
                int selected = order[captain];
                if (!battle && !rest[selected] && tick % 67 == 1)
                    taps |= 4;
                if (battle && tick % 15 == 0) {
                    int desired = hp <= 3 && !rest[0] ? 0 : !rest[1] ? 1 : 2;
                    if (selected != desired)
                        taps |= 8;
                    else if (!rest[desired] && Vector2Distance(den, alder) < 8)
                        taps |= 4;
                }
            }
            if (ascending) {
                taps = 0;
                if (branch < 0 && Vector2Length(diff) < .58f) {
                    branch++;
                    launch = tick + 2;
                } else if (branch >= 0) {
                    if (tick == launch || tick == launch + 17)
                        taps = 1;
                    if (perch == branch) {
                        printf("Perch %d at frame %d, height %.2f\n", perch, tick, height);
                        branch++;
                        launch = tick + 4;
                    }
                }
            }
            if(bloom)
                fprintf(east,"%d\n",pad|taps);
            else if (climb)
                fprintf(high, "%d\n", pad | taps);
            else if (handoffs && difficulty == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
            if (leader >= 0)
                seen |= 1 << leader;
            if (cast)
                used |= 1 << spell;
        }
        if (climb) {
            printf("Canopy route %.2f %.2f stage %d way %d highest %d score %d tick %d\n", den.x,
                   den.y, branch, way, highest, score, tick);
            if (bloom)
                assert(sung == BLOOMS && freed[1]);
            assert(highest == ROOST && feather);
        }
        assert(seen == (handoffs ? 15 : 0));
        assert(used && battle && !binding);
        assert(freeGround(rescue[0]));
        assert(mode == END && earned == !handoffs && arrival && saved == 4 && defeated && hp);
    }
    hp = 1;
    invul = ward = dash = 0;
    assert(!hurt() && !feather && hp == 4 && invul);
    reset();
    assert(highest == -1 && !feather && !featherFlash);
    fclose(east);
    fclose(high);
    fclose(trace);
}
