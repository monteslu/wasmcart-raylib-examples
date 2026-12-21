static void checkReef(void) {
    int original = difficulty;
    difficulty = ARCADE;
    reset();
    for (int i = 0; i < 4; i++)
        party.device[i] = i;
    for (int k = 0; k < 18; k++)
        respawn[k] = 120;
    divers[0].p = V(324, 219);
    divers[1].p = V(358, 219);
    divers[1].cargo = 4;
    button = B;
    step();
    assert(divers[1].cargo == 2 && divers[0].stolen == 2 && haul(divers) == 30);
    button = 0;
    divers[0].p = dock(0);
    step();
    assert(divers[0].bank == 30 && !divers[0].stolen && divers[0].bankTime > 0);
    divers[0].cargo = 6;
    step();
    assert(divers[0].bank == 120);
    divers[0].dash = 80;
    divers[0].cargo = 1;
    divers[1].p = divers[0].p;
    steal(1, 0);
    assert(!divers[0].charge && divers[0].parry && divers[0].cargo == 1);
    // At the outer edge only one pearl transfers. A full load still has
    // room for a crown, and losing it does not also cost cargo.
    divers[0].p = V(300, 257);
    divers[1].p = V(393, 257);
    divers[0].dash = 0;
    divers[0].cargo = 5;
    button = B;
    step();
    assert(divers[0].cargo == 6 && divers[0].stolen == 1 && divers[1].cargo == 1);
    assert(haul(divers) == 95);
    crownWait = 0;
    carrier = 1;
    divers[1].p = V(330, 257);
    steal(0, 1);
    assert(carrier == 0 && divers[1].cargo == 1 && haul(divers) == 145);
    difficulty = REMIX;
    assert(haul(divers) == 175);
    button = 0;
    divers[0].p = dock(0);
    step();
    assert(divers[0].bank == 295 && !divers[0].cargo && !divers[0].stolen && crownWait == 150);
    // Golden cargo and an unbanked crown do not break an end-of-round tie.
    divers[1].bank = 295;
    crownWait = 0;
    carrier = 1;
    timeLeft = 1;
    step();
    assert(mode == END && !strcmp(result, "TIED HAUL") && !earned);
    mode = PLAY;
    difficulty = original;
    reset();
}
