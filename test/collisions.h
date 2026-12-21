static void checkCrashes(void) {
    mode = PLAY;
    reset();
    Citizen *p = &citizens[residentCount - 5];
    Vector2 from = Vector2Add(p->pos, V(0, 2.6f));
    Vector2 to = Vector2Add(p->pos, V(0, 2.1f));
    assert(!hitPedestrians(from, to, 2, false));
    assert(!hitPedestrians(from, to, 30, true));
    assert(hitPedestrians(from, to, 30, false));
    assert(p->fall && p->air > 30 && !hitPedestrians(from, to, 30, false));
    for (int i = 0; i < 600; i++)
        stepCrowds();
    assert(!p->fall && !p->returning);

    reset();
    pad = 512;
    for (int i = 0; i < 31; i++)
        step();
    pad = 0;
    for (int i = 0; i < 5; i++)
        step();
    taps = 16;
    step();
    assert(ridingBike() && mounted == 1);
    taps = 0;
    pad = 1;
    for (int i = 0; i < 110 && !wear[32]; i++)
        step();
    assert(wear[32] && collision.life && motor < 0);
    wear[32] = 100;
    step();
    assert(!motor && !nitro);
    pad = 0;
    taps = 16;
    step();
    assert(walking && mounted == -1 && !wear[0]);
    driver = bikes[1].pos;
    step();
    assert(ridingBike() && wear[vehicleId()] == 100);
    taps = 0;

    reset();
    walking = false;
    roaming = true;
    driver = Vector2Add(traffic(4), V(0, 4.5f));
    motor = 34;
    heading = course = 0;
    nitro = 18;
    carContact(4, traffic(4), laneYaw(4), false);
    assert(motor < 34 && !nitro && wear[0] && wear[5]);
    assert(drivers[4].stun && Vector2Length(drivers[4].kick) > 0);
    // A sideswipe in cross traffic transfers momentum to both cars.
    reset();
    driver = V(0, 0);
    drivers[4].offset = Vector2Subtract(V(0, 3), traffic(4));
    drivers[14].offset = Vector2Subtract(V(0, 0), traffic(14));
    junctions();
    assert(drivers[4].stun && drivers[14].stun && wear[5] && wear[15]);

    // A parked car can lose resale value. A garage delivery only repairs
    // the personal vehicle, leaving the other wreck where it was.
    reset();
    walking = false;
    driver = V(0, 4);
    taken = (1u << 28) - 1;
    getaway[0] = (Getaway){.pos = {0, 0}, .present = true};
    heading = course = 0;
    motor = 31;
    driveStep();
    assert(wear[0] && wear[1] && getaway[0].damage == 1 && motor < 0);
    walking = true;
    choice = 0;
    dispatchCar();
    assert(!wear[0] && wear[1] && getaway[0].present);
    reset();
}
