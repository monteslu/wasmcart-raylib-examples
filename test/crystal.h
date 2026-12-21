static void checkGame(void) {
    shield = 1;
    creatures[0].p = hull;
    step();
    assert(mode == END && !earned && !shield);
    mode = PLAY;
    reset();
    // Both northern passes must stop the delver until Starwell is aligned.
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
    assert(!unlocked() && powered() && coast(lake[7], true) < 0);
    hull = lake[0];
    int beforeTurn = vane[0], next = vane[1];
    taps = 32;
    turnVanes();
    assert(vane[0] == beforeTurn);
    hull = post(0);
    turnVanes();
    assert(vane[0] == (beforeTurn + 1) % 4 && vane[1] == (next + 3) % 4);
    for (int i = 0; i < 3 && !unlocked(); i++) {
        hull = post(i);
        taps = 32;
        for (int j = 0; j < 4 && vane[i] != courseFor(i); j++)
            turnVanes();
    }
    taps = 0;
    assert(unlocked());
    collect(5);
    collect(6);
    assert(armored() && shield == 10);
    taps = 8;
    step();
    taps = 0;
    assert(resonant() && range() > 7);
    hull = headPos(0);
    int life = heads[0];
    pad = 1;
    step();
    assert(fight && heads[0] == life);
    cooldown = pulse = 0;
    fight = 40;
    hull = headPos(0);
    step();
    assert(heads[0] == life - 1);
    // Stretch the beam across a gold head, and check both sides of the shield.
    pad = 0;
    fight = 43;
    Vector2 crown = headPos(0);
    hull = Vector2Add(crown, V(-4, 0));
    taps = 32;
    step();
    assert(thread.planted && !thread.hits);
    taps = 0;
    hull = Vector2Add(crown, V(4, 0));
    shots[0] = (Shard){Vector2Add(crown, V(1, .2f)), V(0, 0), 60};
    shots[1] = (Shard){Vector2Add(crown, V(1, 1)), V(0, 0), 60};
    int hp = remaining;
    step();
    assert(thread.hits == 1 && thread.recharge && remaining < hp);
    assert(!shots[0].ttl && shots[1].ttl && thread.deflected);
    assert(!splitCrown(crown));
    hull = Vector2Add(crown, V(10, 0));
    step();
    assert(!thread.planted);
    taps = 32;
    hull = lake[HYDRA];
    step();
    assert(thread.planted && thread.recharge);
    hull = lake[0];
    taps = 0;
    step();
    assert(!thread.planted);
    // A north seal needs the corresponding shrine even with the right attack.
    reset();
    pad = 1;
    hull = keySpot(1, 0);
    step();
    assert(!unsealed(1));
    collect(ECHO);
    cooldown = 0;
    step();
    assert(unsealed(1));
    reset();
    pad = 0;
    room = 3;
    hull = keySpot(3, 2);
    step();
    assert(!flower);
    room = 4;
    hull = keySpot(4, 0);
    turbo = 3;
    step();
    assert(gateMask == 1);
    gateTime = 1;
    turbo = 0;
    step();
    assert(!gateMask);
    reset();
    taps = 4;
    pad = 1;
    creatures[1].p = Vector2Add(hull, V(0, -4));
    creatures[1].kind = 1;
    creatures[1].life = 2;
    step();
    taps = pad = 0;
    for (int i = 0; i < 10; i++)
        step();
    assert(weapon == HARPOON && creatures[1].life == 0);
    rankKills = 4;
    taps = 4;
    pad = 1;
    cooldown = 0;
    step();
    assert(weapon == SAWS && orbitTime);
    shots[0] = (Shard){sawPos(0), V(0, 0), 12};
    step();
    assert(!shots[0].ttl);
    FILE *trace = fopen(".work/crystal-input.txt", "w");
    assert(trace);
    // Replay a full vault run in every tier plus the short eastern route.
    for (int run = EASY; run <= REMIX + 1; run++) {
        bool shortcut = run > REMIX;
        difficulty = shortcut ? ARCADE : run;
        mode = PLAY;
        reset();
        assert(!fight && !harvest && !score && shield > 0);
        int complete[] = {3, 5, 1, 0, 4, 6, 2, 7};
        int east[] = {4, 6, 2, 0, 2, 7};
        int *order = shortcut ? east : complete;
        int checkpoint = 0, used = 0;
        for (tick = 1; tick < 6000 && mode == PLAY; tick++) {
            int i = order[checkpoint];
            Vector2 target = lake[i];
            bool puzzleHere = i > 0 && i <= 4 && room == i && !unsealed(i);
            if (puzzleHere)
                target = keySpot(i, i == 3 ? flower : i == 4 && gateMask == 1 ? 1 : 0);
            if (i == 7 && fight && exposed() >= 0)
                target = headPos(exposed());
            bool useBeam = i == HYDRA && fight && !shortcut && exposed() >= 0 && !victory;
            if (useBeam && thread.planted && !thread.recharge) {
                Vector2 through = Vector2Normalize(Vector2Subtract(target, thread.origin));
                target = Vector2Add(target, Vector2Scale(through, 3.5f));
            }
            bool align = !i && powered() && !unlocked();
            if (align)
                target = post(beamEnd());
            Vector2 v = Vector2Subtract(target, hull);
            float d = Vector2Length(v);
            if (i != 7 && !align && d < 1.2f && (!i || has(i)))
                checkpoint++;
            int select = checkpoint <= 1                      ? HARPOON
                         : checkpoint == 4 || checkpoint == 5 ? SAWS
                                                              : SONAR;
            pad = 1;
            taps = 0;
            if (useBeam && (!thread.planted || thread.recharge == 1))
                taps |= 32;
            if (align && d < 2 && tick % 15 == 1)
                taps |= 32;
            if (tick % 3 == 2 && select != weapon && (select != SAWS || sawsUnlocked()))
                taps |= 4;
            if (checkpoint == 7 && armored())
                taps |= 8;
            if (d > (fight && !useBeam ? 3.9f : .6f)) {
                if (fabsf(v.x) > .4f)
                    pad |= v.x < 0 ? 1024 : 2048;
                if (fabsf(v.y) > .4f)
                    pad |= v.y < 0 ? 256 : 512;
            }
            if (!align && !boostWait && (puzzleHere ? ((i == 4 || i == 2) && d < 2.3f) : d > 7))
                taps |= 2;
            if (difficulty == ARCADE && !shortcut)
                fprintf(trace, "%d\n", pad | taps);
            step();
            used |= 1 << weapon;
        }
        printf("Run %d cuts %d interceptions %d health %d frames %d score %d\n", run,
               thread.hits, thread.deflected, shield, tick, score);
        assert(!thread.planted && !thread.arc);
        assert(shortcut ? !thread.hits : thread.hits > 0);
        assert(used == 7 && unlocked() && shore == (shortcut ? -1 : 1));
        if (shortcut) {
            assert(!has(ECHO) && has(SHELL) && !has(1));
            assert(mode == END && !earned && shield && harvest == 2 && !remaining && fight);
            continue;
        }
        assert(mode == END && earned && shield && harvest == 4 && !remaining && fight);
    }
    fclose(trace);
}
