#pragma once
// The SDK pumps raylib's mixer on the game thread. Interpolate the physical
// controls per sample to keep the engine note smooth between physics ticks.
static AudioStream streets;
static Music fm[3];
static int station, tuning, gear;
static float revTarget, driveLevel, slipTarget, chaseTarget;
static const char *callsign[] = {"98.6   /   NIGHT DRIVE", "89.3   /   PALM FM",
                                 "104.5   /   BREAKS", "RADIO OFF"};

static void driveMix(void *buffer, unsigned frames) {
    static float rev = 28, air, scrub, pursuit, rpm, phase, squeal, alert, wobble, noise;
    static unsigned rng = 3329;
    float *out = buffer;
    for (unsigned i = 0; i < frames; i++) {
        air += .0015f * (driveLevel - air);
        scrub += .0018f * (slipTarget - scrub);
        pursuit += .0006f * (chaseTarget - pursuit);
        rev += .00068f * (revTarget - rev);
        rpm += rev * (2 * PI / 48000);
        if (rpm > 2 * PI)
            rpm -= 2 * PI;
        rng = rng * 1664525u + 1013904223u;
        float grit = (rng >> 8) / 8388608.f - 1;
        noise += .14f * (grit - noise);
        float pitch = rpm + .044f * sinf(3 * rpm);
        float engine = .031f * sinf(2 * pitch) + .014f * sinf(4 * pitch) + .009f * sinf(5 * pitch) +
                       .008f * sinf(8 * pitch) + .038f * noise;
        phase += .00029f;
        if (phase > 2 * PI)
            phase -= 2 * PI;
        wobble += .0014f;
        if (wobble > 2 * PI)
            wobble -= 2 * PI;
        squeal += .113f + .007f * sinf(wobble) + .021f * noise;
        if (squeal > 2 * PI)
            squeal -= 2 * PI;
        alert += .105f + .039f * sinf(phase);
        if (alert > 2 * PI)
            alert -= 2 * PI;
        float siren = .021f * pursuit * (sinf(alert) + .16f * sinf(2 * alert));
        float wheels = scrub * (.035f * sinf(squeal) + .031f * grit + .081f * noise);
        float chassis = air * engine + wheels;
        *out++ = chassis + siren;
        *out++ = chassis + siren * (.8f + .22f * sinf(phase));
    }
}
static void driveSound(float speed01, float drift01, float pursuit01) {
    float v = Clamp(speed01, 0, 1);
    // Hysteresis prevents shifting back and forth at a cruising speed.
    const float shift[] = {0, .25f, .46f, .7f, .9f, 1.22f};
    if (gear < 4 && v > shift[gear + 1])
        gear++;
    if (gear > 0 && v < shift[gear] - .055f)
        gear--;
    revTarget = 26 + 70 * v / shift[gear + 1];
    driveLevel = mode == PLAY ? .36f + .74f * v : 0;
    slipTarget = mode == PLAY ? Clamp(drift01, 0, 1) : 0;
    chaseTarget = mode == PLAY ? Clamp(pursuit01, 0, 1) : 0;
}
static void radioInit(void) {
    fm[0] = music;
    fm[1] = LoadMusicStream("palm.ogg");
    fm[2] = LoadMusicStream("breaks.ogg");
    streets = LoadAudioStream(48000, 32, 2);
    SetAudioStreamCallback(streets, driveMix);
    PlayAudioStream(streets);
}
static bool gloveAvailable(void);
static void radioTick(void) {
    if (tuning)
        tuning--;
    if ((mode == PAUSE || (mode==PLAY && !gloveAvailable() && !canShootPhoto())) && pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C)) {
        if (station < 3)
            StopMusicStream(fm[station]);
        station = (station + 1) % 4;
        if (station < 3)
            PlayMusicStream(fm[station]);
        tuning = 108;
    }
    if (station < 3)
        UpdateMusicStream(fm[station]);
}
static void radioDisplay(void) {
    if (mode == PAUSE) {
        pill(260, 55, 280, 32, Fade(INK, .93f));
        cartHint(400, 381, 24, WC_NORTH, "",
                 onWire()?"V   Talk      /      F   Alternate":walking ? "V   Fire    /    C   Counter    /    E   Mount" : "V   View      /      L1 or E   Get out");
        cartHint(400, 71, 22, WC_WEST, "", TextFormat("C   /   %s", callsign[station]));
    } else if (tuning) {
        pill(285, 55, 230, 27, Fade(INK, .9f));
        text(callsign[station], 400, 60, 16, C(85fffb));
    }
}
