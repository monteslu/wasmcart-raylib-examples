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
    FILE *trace = fopen(".work/wildwood-input.txt", "w");
    assert(trace);
    for (difficulty = EASY; difficulty <= REMIX; difficulty++) {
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
            Vector2 diff = Vector2Subtract(dest, den);
            if (way < 5 && Vector2Length(diff) < 1.24f && (k < 0 || freed[k]))
                way++;
            pad = 2;
            taps = 0;
            if (fabsf(diff.x) > .31f)
                pad |= diff.x > 0 ? 2048 : 1024;
            if (fabsf(diff.y) > .31f)
                pad |= diff.y > 0 ? 512 : 256;
            if (tick % 186 == 57)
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
            if (difficulty == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
            step();
            if (cast)
                used |= 1 << spell;
        }
        assert(used && battle && !binding);
        assert(freeGround(rescue[0]));
        assert(mode == END && earned && arrival && saved == 4 && defeated && hp);
    }
    fclose(trace);
}
