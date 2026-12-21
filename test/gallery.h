static void heist(int buttons, int frames) {
    for (int i = 0; i < frames; i++) {
        taps = buttons & ~pad;
        pad = buttons;
        fprintf(film, "%d\n", pad);
        tick++;
        step();
    }
}
static void alignGate(void) {
    int frames = (int)roundf(fabsf(hall.p.y + 7) / .096f);
    int period = (int)roundf(PI / .023f);
    int wait = (period - (frames + hall.clock) % period) % period;
    heist(0, wait);
}
static void galleryRun(void) {
    mode = PLAY;
    banked = wallet = pad = taps = tick = 0;
    districtStart = 4;
    reset();
    film = fopen(".work/neon-gallery-input.txt", "w");
    assert(film);
    heist(2048, 72);
    heist(1, 154);
    heist(2048, 38);
    heist(0, 33);
    assert(nearGallery());
    heist(32, 1);
    assert(insideGallery);
    heist(0, 35);
    heist(256, 46);
    heist(258, 1);
    heist(256, 36);
    heist(260, 70);
    heist(256, 35);
    alignGate();
    heist(256, 64);
    heist(0, 19);
    heist(32, 1);
    assert(hall.taken);
    heist(1024, 75);
    alignGate();
    heist(256, 55);
    heist(2048, 37);
    heist(256, 42);
    heist(32, 1);
    assert(hall.extra);
    heist(0, 30);
    heist(512, 42);
    heist(1024, 37);
    heist(256, 34);
    heist(260, 72);
    heist(256, 8);
    heist(258, 1);
    heist(256, 78);
    heist(32, 1);
    fclose(film);
    assert(mode == END && !insideGallery && !hall.strikes && wallet == 8300);
    assert(banked == 2048 && canContinue);
    Vector2 street = driver;
    age = 39;
    taps = 8;
    assert(cityInput() && cityOpen && canContinue == false && Vector2Distance(street, driver) == 0);
    taps = 256;
    assert(cityInput() && choice == 6);
    taps = 1;
    assert(cityInput() && !cityOpen && routing() && pin == 6);
    taps = 32;
    step();
    assert(insideGallery);
    taps = pad = 0;
    hall.p = V(0, 6);
    for (int i = 0; i < 120 && mode == PLAY; i++)
        step();
    assert(mode == END && !strcmp(result, "SECURITY LOCKDOWN") && wallet == 8300 && !canContinue);
    mode = PLAY;
    reset();
    driver = galleryDoor;
    taps = 32;
    step();
    assert(insideGallery);
    hall.taken = true;
    hall.remaining = 1;
    taps = 0;
    step();
    assert(mode == END && !strcmp(result, "SHUTTERS LOCKED") && wallet == 8300);
    mode = PLAY;
    reset();
    driver = galleryDoor;
    taps = 32;
    step();
    assert(insideGallery);
    step();
    assert(!insideGallery && wallet == 8300 && mode == PLAY);
    pad = taps = tick = wallet = banked = medals = score = best = 0;
    mode = PLAY;
    reset();
}
