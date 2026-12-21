#pragma once
static const char *stops[] = {"PIER PAYROLL", "WEST EXCHANGE", "GLASS VAULT", "MICA", "COURIER", "QUINN", "ORCHID GALLERY"};
static const char *models[] = {"SUNSET GT", "KITE 900", "ORCHID V8"};
static const int prices[] = {0, 3500, 6000};
static Vector2 stopAt(int i) {
    return i < 3 ? vaults[i] : i == 3 ? mica : i == 4 ? route[0] : i == 5 ? yard : galleryDoor;
}
// Use the same street directions on both maps. Cut through open plazas
// when visible and keep the long legs of a detour on road centerlines.
static void drawDirections(Vector2 dest, Vector2 (*project)(Vector2), float width) {
    Vector2 start = crossing(driver), end = crossing(dest);
    Vector2 way[] = {driver, start, V(end.x, start.y), end, dest};
    for (int i = 0; i < 4;) {
        int j = 4;
        while (j > i + 1 && !sight(way[i], way[j]))
            j--;
        if (Vector2Distance(way[i], way[j]) > .1f)
            line(project(way[i]), project(way[j]), width, SUN);
        i = j;
    }
}
static bool quietCity(void) {
    return !job && raid < 0 && !wanted && !cash && districtStart != 3 && wire.phase == TIPOFF;
}
static bool routing(void) { return pin >= 0 && quietCity(); }
static void freeCity(void) {
    // Keep the physical city, vehicle, crowds, time, caches and traffic.
    // A new contract starts its own score and cannot bank the old loot again.
    districtStart = 4;
    roaming = true;
    startWire();
    score = job = cash = wanted = unseen = hurt = cooldown = reload = 0;
    danger = heat = jumpY = lift = motor = skid = steer = boostPower = 0;
    popup = flash = hit = nitro = saleTicks = ticket = 0;
    raid = aimAt = -1;
    clearCapacitor();
    clips = 10;
    armor = (difficulty == EASY ? 8 : difficulty == EXPERT ? 4 : 6) + (banked & 1);
    for (int i = 0; i < 5; i++)
        guards[i] = (Sentry){0};
    airTicks = gloveWait = arcLife = 0;
    illuminated = earned = canContinue = false;
    nitroReady = (banked & 8) != 0;
    pin = -1;
    target = hotCar() ? yard : route[0];
    mode = PAUSE;
}
static bool vehicleOwned(int model) {
    return model == 0 || (owned & (1 << (model - 1)));
}
static bool parkingSpace(Vector2 *spot) {
    for (int i = 0; i < 16; i++) {
        float yaw = heading + (i % 2 ? -1 : 1) * ((i + 1) / 2) * PI / 8;
        Vector2 p = Vector2Add(driver, Vector2Scale(facing(yaw), 4.9f));
        bool clear = sight(driver, p) && !nearGetaway(p, 5);
        Vector2 contacts[] = {mica, broadcast, kade, dealer, wire.jun, relay, yard};
        for (int k = 0; k < 7 && clear; k++)
            clear = Vector2Distance(p, contacts[k]) > 3.4f;
        for (int k = 0; k < residentCount && clear; k++)
            clear = Vector2Distance(p, citizens[k].pos) > 3.25f;
        for (int k = 0; k < 8 && clear; k++)
            clear = !blocked(Vector2Add(p, Vector2Scale(facing(k * PI / 4), 2.55f)));
        for (int k = 0; k < 28 && clear; k++)
            clear = Vector2Distance(p, traffic(k)) > 5;
        for (int k = 0; k < 2 && clear; k++)
            clear = Vector2Distance(p, bikes[k].pos) > 4;
        if (clear) {
            *spot = p;
            return true;
        }
    }
    return false;
}
static void dispatchCar(void) {
    Vector2 spot;
    if (!quietCity() || !walking || hotCar())
        message = "Go on foot with no heat or cargo";
    else if (!vehicleOwned(choice) && wallet < prices[choice])
        message = "Insufficient funds";
    else if (!parkingSpace(&spot))
        message = "Find an open stretch of road";
    else {
        if (!vehicleOwned(choice)) {
            owned |= 1 << (choice - 1);
            credit(-prices[choice]);
        }
        homeRide = ride = (int[]){0, BIKE, CUSTOM}[choice];
        wear[ride] = 0;
        homeCar = parked = spot;
        homeYaw = parkedYaw = roundf(heading / (PI * .5f)) * PI * .5f;
        message = "Delivered nearby   /   L1 or E to enter";
        doorHint = 0;
        ping(11);
        return;
    }
    ping(0);
}
static bool cityInput(void) {
    if (insideGallery)
        return false;
    bool open = pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V);
    if (!cityOpen) {
        if (!open || (mode != PAUSE && !(mode == END && canContinue && age > 28)))
            return false;
        if (mode == END)
            freeCity();
        cityOpen = true;
        tab = 0;
        choice = pin < 0 ? 0 : pin;
        message = NULL;
        ping(7);
        return true;
    }
    if (pressed(START, KEY_ENTER) || pressed(B, KEY_X) || open) {
        cityOpen = false;
        mode = PLAY;
        return true;
    }
    int move = pressed(D, KEY_DOWN) - pressed(U, KEY_UP);
    if (pressed(L, KEY_LEFT) || pressed(R, KEY_RIGHT)) {
        tab ^= 1;
        choice = tab || pin < 0 ? 0 : pin;
        message = NULL;
        ping(5);
    } else if (move) {
        int n = tab ? 3 : 7;
        choice = (choice + move + n) % n;
        message = NULL;
        ping(5);
    } else if (pressed(A, KEY_SPACE)) {
        if (tab)
            dispatchCar();
        else if (!quietCity()) {
            message = "Finish the current job or lose the heat";
            ping(0);
        } else if (hotCar() && choice != 5) {
            message = "Exit to park it, or sell to Quinn";
            ping(0);
        } else {
            pin = choice;
            districtStart = 4;
            roaming = true;
            target = hotCar() ? yard : route[0];
            cityOpen = false;
            mode = PLAY;
            ping(9);
        }
    }
    return true;
}
