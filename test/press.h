static FILE *film;
static void advanceFilm(int buttons, int frames) {
    for (int j = 0; j < frames; j++) {
        taps = buttons & ~pad;
        pad = buttons;
        fprintf(film, "%d\n", buttons);
        tick++;
        step();
        assert(!wanted && mode == PLAY && !job && raid < 0);
    }
}
static void pressRun(void) {
    districtStart = 4;
    mode = PLAY;
    banked = 17;
    wallet = tick = taps = pad = 0;
    reset();
    film = fopen(".work/neon-press-input.txt", "w");
    assert(film);
    advanceFilm(0, 15);
    advanceFilm(4, 1);
    assert(press.open);
    advanceFilm(0, 5);
    advanceFilm(32, 1);
    assert(!wallet);
    advanceFilm(0, 55);
    // A cheaper feature can be replaced without earning the fee twice.
    advanceFilm(512, 2);
    advanceFilm(32, 1);
    assert(press.grade == 2 && wallet == 750);
    advanceFilm(0, 20);
    for (int i = 0; i < 3; i++) {
        if (i)
            advanceFilm(8, 1);
        if (i == 1) {
            advanceFilm(16 | 256, 160);
            advanceFilm(0, 38);
        }
        if (i == 2) {
            advanceFilm(16 | 512, 207);
            advanceFilm(0, 30);
            advanceFilm(1, 1);
        }
        for (int j = 0; j < 400; j++) {
            Vector3 q = subject(i);
            float dx = arc(atan2f(q.x - flightX, press.coast - q.z) - press.yaw);
            float dy =
                atan2f(q.y - press.height, Vector2Distance(V(flightX, press.coast), V(q.x, q.z))) -
                press.pitch;
            int input = (fabsf(dx) > .0091f ? (dx < 0 ? 1024 : 2048) : 0) |
                        (fabsf(dy) > .0091f ? (dy > 0 ? 256 : 512) : 0);
            if (!input && ratePhoto(i) == 3)
                break;
            advanceFilm(input, 1);
        }
        advanceFilm(0, 6);
        advanceFilm(32, 1);
        printf("Coral Post plate %d at frame %d, $%d\n", i, tick, wallet);
        assert(press.grade == 3 && wallet == 1500 * (i + 1));
        advanceFilm(0, 66);
        advanceFilm(32, 1);
        assert(!press.paid && wallet == 1500 * (i + 1));
        advanceFilm(0, 28);
    }
    advanceFilm(2, 1);
    assert(!press.open && (banked & 31) == 17);
    fclose(film);
    reset();
    assert(starsFor(0) == 3 && starsFor(1) == 3 && starsFor(2) == 3);
    press.coast = 40;
    press.height = 23;
    press.zoom = true;
    Vector3 light = subject(LIGHT);
    press.yaw = atan2f(light.x - flightX, press.coast - light.z);
    press.pitch = atan2f(light.y - press.height,
                         Vector2Distance(V(flightX, press.coast), V(light.x, light.z)));
    float fill;
    assert(Vector2Distance(framing(LIGHT, &fill), V(400, 225)) < .1f && fill > .45f);
    assert(!ratePhoto(LIGHT));
    wanted = 1;
    assert(!canShootPhoto());
    banked = wallet = pad = taps = tick = 0;
    reset();
}
