static int pilotInput(int id, bool squad, int *jumps) {
    Node n = nodes[id];
    int pad = bug.heat[id] < 95 ? 4 : 0;
    bool incoming = false;
    for (int j = 0; j < 96; j++) {
        Bolt b = bug.bolts[j];
        if (!b.age || b.owner >= 0 || !b.plasma)
            continue;
        float gap = Vector2Distance(n.p, b.p);
        if (gap < 122)
            incoming = true;
        if (gap < 79 && !n.dash && !airborne(n))
            pad |= 2;
    }
    if (!n.jump && !incoming)
        for (int j = 0; j < 2; j++) {
            float d = Vector2Distance(n.p, bug.impact[j]);
            if (bug.clock[j] && d < 257 && bug.clock[j] + 9 >= 72 + d / 4.25f &&
                bug.clock[j] < 72 + d / 4.25f) {
                pad |= 1;
                (*jumps)++;
                break;
            }
        }
    Vector2 goal = V(squad ? 166 + 156 * id : 400, 348);
    for (int k = 0; k < 3; k++)
        if ((bug.cells & (1 << k)) && (!squad || (k == 1 ? id == 3 : id == 0)))
            goal = cells[k];
    Vector2 delta = Vector2Subtract(goal, Vector2Add(n.p, Vector2Scale(n.v, 4)));
    if (fabsf(delta.y) > 7)
        pad |= delta.y > 0 ? 512 : 256;
    if (fabsf(delta.x) > 7)
        pad |= delta.x > 0 ? 2048 : 1024;
    if (pad & 2)
        pad &= 7;
    return pad;
}
static void mantisTests(void) {
    hunt = true;
    party.device[0] = 0;
    difficulty = ARCADE;
    reset();
    mode = PLAY;
    assert(nodes[0].life == 5 && !nodes[1].life);
    for (int i = 0; i < 3600 && mode == PLAY; i++)
        step();
    assert(mode == END && bug.hp && !nodes[0].life && !medals);
    // A teammate repairs a wreck once. No opponents or bots fill empty seats.
    party.device[1] = 1;
    mode = PLAY;
    reset();
    nodes[0].life = 0;
    nodes[0].p = nodes[1].p;
    step();
    assert(nodes[0].life == 2 && !bug.repairs[0] && nodes[0].inv);
    nodes[0].life = 0;
    step();
    assert(!nodes[0].life && mode == PLAY);
    nodes[1].life = 0;
    step();
    assert(mode == END && !medals);
    party.device[1] = WC_CPU;
    // Use only button input to win. The recorded trace also drives the packed game.
    FILE *log = fopen(".work/circuit-input.txt", "w");
    assert(log);
    for (int tier = EASY; tier <= REMIX; tier++) {
        difficulty = tier;
        mode = PLAY;
        reset();
        int jumps = 0;
        for (tick = 1; tick <= 3800 && mode == PLAY; tick++) {
            pad = pilotInput(0, false, &jumps);
            if (tier == ARCADE)
                fprintf(log, "%d\n", pad);
            step();
        }
        fprintf(stderr, "Mantis %d at %d, hp %d, lives %d, %d returns, %d jumps, score %d\n", tier,
                tick - 1, bug.hp, nodes[0].life, bug.returns, jumps, score);
        assert(mode == END && !bug.hp && bug.returns && jumps && medals & badgeFor(true));
    }
    fclose(log);
    // Four independent pads split the two shield cells between the outside pilots.
    log = fopen(".work/squad-input.txt", "w");
    assert(log);
    for (int i = 0; i < 4; i++)
        party.device[i] = i;
    difficulty = ARCADE;
    mode = PLAY;
    medals = 0;
    reset();
    int jumps = 0;
    for (tick = 1; tick <= 3800 && mode == PLAY; tick++) {
        for (int i = 0; i < 4; i++)
            wing[i] = pilotInput(i, true, &jumps);
        pad = wing[0];
        fprintf(log, "%d %d %d %d\n", pad, wing[1], wing[2], wing[3]);
        step();
    }
    fclose(log);
    fprintf(stderr, "Mantis co-op at %d, hp %d, %d returns, %d jumps, score %d\n", tick - 1, bug.hp,
            bug.returns, jumps, score);
    assert(mode == END && bug.stage == 2 && !bug.hp && medals == 512);
    memset(wing, 0, sizeof wing);
    pad = medals = best = 0;
    difficulty = ARCADE;
    wcPartyReset(&party, 4);
}
