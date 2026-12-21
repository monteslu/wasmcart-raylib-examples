#pragma once
static Vector2 parked, homeCar;
static bool hotCar(void);
static float parkedYaw, stride, jumpY, lift, pitchView;
static int doorHint, dents, lastDriven;
// Index by traffic identity. A parked getaway car is still missing from its lane.
typedef struct {
    Vector2 pos;
    float yaw;
    int damage;
    bool present;
} Getaway;
static Getaway getaway[28];
static bool nearGetaway(Vector2 p, float radius) {
    for (int i = 0; i < 28; i++)
        if (getaway[i].present && Vector2DistanceSqr(p, getaway[i].pos) < radius * radius)
            return true;
    return false;
}

// Street bikes are separate from a garage delivery. Leave one anywhere,
// walk back to the original coupe, then come back for the bike.
typedef struct {
    Vector2 pos;
    float yaw;
} StreetBike;
static StreetBike bikes[2];
static int mounted = -1;
static int wear[33];
static int vehicleId(void) { return mounted < 0 ? ride : 31 + mounted; }
static bool spareHome(void) { return mounted >= 0 || hotCar(); }
static void resetBikes(void) {
    mounted = -1;
    bikes[0] = (StreetBike){V(136, 31), .58f};
    bikes[1] = (StreetBike){V(182.5f, 61.f), 1.57f};
    for (int i = 0; i < 33; i++)
        wear[i] = 0;
}
static int nearbyRide(void) {
    float closest = Vector2Distance(parked, driver);
    int pick = closest <= 5.6f ? 0 : -1;
    for (int i = 0; i < 28; i++) {
        if (!getaway[i].present)
            continue;
        float d = Vector2Distance(driver, getaway[i].pos);
        if (d <= 5.6f && d < closest) {
            closest = d;
            pick = i + 1;
        }
    }
    if (districtStart == 4 || roaming)
        for (int k = 0; k < 2; k++) {
            float d = Vector2Distance(driver, bikes[k].pos);
            if (d < closest && d < 3.7f && k != mounted) {
                pick = 31 + k;
                closest = d;
            }
        }
    if (pick >= 0)
        return pick;
    for (int i = 0; i < 28; i++)
        if (Vector2Distance(traffic(i), driver) < 5.8f && !blocked(traffic(i)) &&
            Vector2Distance(traffic(i), parked) >= 4.65f && !nearGetaway(traffic(i), 4.65f))
            return i + 1;
    return -1;
}
static void changeRide(void) {
    if (doorHint)
        doorHint--;
    if (!pressed(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_E))
        return;
    if (walking) {
        int choice = nearbyRide();
        if (choice < 0) {
            doorHint = 90;
            return;
        }
        if (choice >= 31) {
            mounted = choice - 31;
            parked = bikes[mounted].pos;
            parkedYaw = bikes[mounted].yaw;
            ride = BIKE;
            dents = 0;
        } else if (choice) {
            ride = choice;
            int i = ride - 1;
            if (getaway[i].present) {
                parked = getaway[i].pos;
                parkedYaw = getaway[i].yaw;
                dents = getaway[i].damage;
                getaway[i].present = false;
            } else {
                parked = traffic(i);
                parkedYaw = (i < 14 ? 0 : PI * .5f) + (i % 2 ? PI : 0);
                taken |= 1u << i;
                dents = (wear[ride] + 19) / 20;
            }
        }
        driver = parked;
        heading = chase = course = parkedYaw;
        walking = false;
    } else {
        if (fabsf(motor) > 6) {
            doorHint = 90;
            return;
        }
        parked = driver;
        parkedYaw = heading;
        for (int i = 0; i < 4; i++) {
            float exitYaw = heading + PI * (i == 0 ? -.5f : i == 1 ? .5f : i == 2 ? 1 : 0);
            Vector2 p = Vector2Add(driver, Vector2Scale(facing(exitYaw), 3.35f));
            if (blocked(p) || nearGetaway(p, 2.25f) ||
                (spareHome() && Vector2Distance(p, homeCar) < 2.25f))
                continue;
            driver = p;
            walking = true;
            heading = course = chase = exitYaw + PI;
            pitchView = -.13f;
            break;
        }
    }
    motor = skid = steer = boostPower = lift = jumpY = stride = 0;
    doorHint = nitro = 0;
    ping(1);
}

static bool clearSidewalk(Vector2 p) {
    return !blocked(p) && Vector2Distance(p, parked) > 2.2f && !nearGetaway(p, 2.2f);
}
static void explore(float vertical) {
    float turn = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    float pitch = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y);
    pitchView = Clamp(pitchView - (fabsf(pitch) > .12f ? pitch * .035f : 0) +
                          .022f * (IsKeyDown(KEY_I) - IsKeyDown(KEY_K)),
                      -.75f, .98f);
    float strafe = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
    if (fabsf(strafe) < .16f)
        strafe = 0;
    heading +=
        (down(R, KEY_RIGHT) - down(L, KEY_LEFT)) * .042f + (fabsf(turn) > .12f ? turn * .045f : 0);
    course = chase = heading;
    bool run = down(A, KEY_SPACE);
    float v = fabsf(vertical) > .16f ? -vertical : run ? 1 : 0;
    motor = Lerp(motor, v * (run ? 10.5f : 5.5f), .22f);
    if (pressed(B, KEY_X) && jumpY <= 0)
        lift = .16f;
    jumpY = fmaxf(0, jumpY + lift);
    lift = jumpY > 0 ? lift - .009f : 0;
    if (jumpY == 0)
        stride += fabsf(motor) * .031f;
    Vector2 move = Vector2Scale(facing(heading), motor / 60);
    move =
        Vector2Add(move, Vector2Scale(facing(heading + PI * .5f), strafe * (run ? 8 : 5) / 60.f));
    if (Vector2Length(move) > .175f)
        move = Vector2Scale(Vector2Normalize(move), .175f);
    Vector2 p = V(driver.x + move.x, driver.y);
    if (clearSidewalk(p))
        driver = p;
    p = V(driver.x, driver.y + move.y);
    if (clearSidewalk(p))
        driver = p;
}
static void streetCamera(Camera3D *cam) {
    Vector2 dir = facing(heading);
    float eye = 1.62f + jumpY + .046f * sinf(stride);
    cam->position = P(driver.x, eye, driver.y);
    cam->target = P(driver.x + dir.x, eye + tanf(pitchView), driver.y + dir.y);
    cam->up = P(0, 1, 0);
    cam->fovy = 68 + fabsf(motor) * .65f;
}
