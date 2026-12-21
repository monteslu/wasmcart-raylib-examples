#pragma once
// Starwell's first powered shore determines which way light crosses the wreck.
// Each brass vane drives the next through a reversing gear.
static const Vector2 beaconPost[] = {{-5, 4}, {-5, -3}, {4, -3}, {4, 4}};
static int vane[3], turnAge[3], shore, dawn;
static bool powered(void) { return harvest >= 2; }
static bool unlocked(void) { return dawn != 0; }
static Vector2 post(int i) {
    Vector2 p = beaconPost[i];
    p.x *= shore;
    return p;
}
static int courseFor(int i) { return i == 1 && shore < 0 ? 3 : i; }
static int beamEnd(void) {
    int i = 0;
    if (powered())
        while (i < 3 && vane[i] == courseFor(i))
            i++;
    return i;
}
static int nearbyVane(void) {
    if (powered() && !unlocked())
        for (int i = 0; i < 3; i++)
            if (Vector2Distance(hull, post(i)) < 2.55f)
                return i;
    return -1;
}
static void turnVanes(void) {
    if (dawn && dawn < 180)
        dawn++;
    for (int i = 0; i < 3; i++)
        if (turnAge[i])
            turnAge[i] += turnAge[i] > 0 ? -1 : 1;
    int k = nearbyVane();
    if (k < 0 || !pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F))
        return;
    vane[k] = (vane[k] + 1) % 4;
    turnAge[k] = 10;
    if (k < 2) {
        vane[k + 1] = (vane[k + 1] + 3) % 4;
        turnAge[k + 1] = -10;
    }
    ping(5 + beamEnd());
    if (beamEnd() == 3) {
        dawn = 1;
        score += 1500;
        announce("NORTH GATES OPEN");
        explosion(post(3));
        ping(11);
    }
}
