#pragma once
// A courier drone patrols over the street grid. The wreck becomes a fourth
// vault wherever it falls, keeping the getaway open to any route or vehicle.
static int deflector;

static int rotors, falling, volley, salvo;
static float dronePath, flightYaw, altitude;
static Vector2 lockPoint;
static Vector3 sparkAt;
static void newFlight(void) {
    bikeFire = rotors = falling = volley = salvo = 0;
    deflector = 0;
    nitroReady = (banked & 8) != 0;
    if (districtStart != 3) {
        if (chooseBike && mode != TITLE && districtStart < 3)
            ride = BIKE;
        return;
    }
    ride = BIKE;
    walking = false;
    driver = parked = V(192, 174);
    target = vaults[3] = V(192, 141);
    dronePath = flightYaw = 0;
    altitude = 5;
    rotors = difficulty == EASY ? 4 : difficulty == EXPERT ? 8 : 6;
    volley = 82;
}
static bool lockedOn(void) {
    Vector2 v = Vector2Subtract(vaults[3], driver);
    return Vector2Length(v) < 52 &&
           Vector2DotProduct(Vector2Normalize(v), facing(heading)) > .894f &&
           sight(driver, vaults[3]);
}
static void interceptStep(void) {
    if (nitroReady && !atHandoff() && !walking && !rotors && !falling &&
        pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F)) {
        nitro = 45;
        nitroReady = false;
    }
    if (deflector)
        deflector--;
    if (bikeFire)
        bikeFire--;
    if (salvo)
        salvo--;
    if (falling) {
        altitude = .62f + 4.45f * falling * falling / 3600.f;
        if (!--falling) {
            raid = 3;
            flash = 12;
            ping(0);
        }
    }
    if (!rotors)
        return;
    dronePath += (difficulty == EASY ? 11 : difficulty == EXPERT ? 20 : 16) / 60.f;
    Vector2 path[] = {{192, 141}, {192, -128}, {-128, -128}, {-128, 192}, {192, 192}, {192, 141}};
    float s = fmodf(dronePath, 1280.f);
    for (int j = 0; j < 5; j++) {
        Vector2 v = Vector2Subtract(path[j + 1], path[j]);
        float span = Vector2Length(v);
        if (s < span) {
            flightYaw = atan2f(v.x, -v.y);
            target = vaults[3] = Vector2Lerp(path[j], path[j + 1], s / span);
            break;
        }
        s -= span;
    }
    altitude = 5.1f + .53f * sinf(elapsed * 3);
    bool inRange = Vector2Distance(driver, target) < 52 && sight(driver, target);
    if (--volley == 46) {
        lockPoint = Vector2Add(driver, Vector2Scale(facing(heading), Clamp(motor, -8, 22) * .64f));
    }
    if (volley <= 0) {
        if (inRange && Vector2Distance(driver, lockPoint) < 4 && !nitro) {
            hurt = 32;
            ping(0);
            if (!--armor) {
                finish("PULSE OVERLOAD", false);
                return;
            }
        }
        volley = difficulty == EXPERT ? 91 : 126;
        salvo = 14;
    }
    if ((ridingBike() || walking) && !bikeFire && down(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F)) {
        bikeFire = 12;
        Vector2 p = Vector2Add(driver, Vector2Scale(facing(heading), 49));
        sparkAt = P(p.x, altitude, p.y);
        ping(3);
        if (lockedOn() && !deflector) {
            sparkAt = P(target.x, altitude, target.y);
            score += 75;
            rotors--;
            if (rotors && rotors % 2 == 0) {
                deflector = difficulty == EASY ? 45 : 78;
                ping(6);
            }
            if (!rotors) {
                falling = 60;
                ping(11);
            }
        }
    }
}
