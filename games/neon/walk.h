#pragma once
static Vector2 parked;
static float parkedYaw, stride, jumpY, lift, pitchView;
static int doorHint;

static void changeRide(void) {
    if (doorHint)
        doorHint--;
    if (!pressed(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_E))
        return;
    if (walking) {
        if (Vector2Distance(parked, driver) > 5.6f) {
            doorHint = 90;
            return;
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
            if (blocked(p))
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

static void explore(float vertical) {
    float turn = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    float pitch = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y);
    pitchView = Clamp(pitchView - (fabsf(pitch) > .12f ? pitch * .035f : 0) +
                          .022f * (IsKeyDown(KEY_I) - IsKeyDown(KEY_K)),
                      -.75f, .98f);
    heading += axis(0) * .042f + (fabsf(turn) > .12f ? turn * .045f : 0);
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
    Vector2 p = V(driver.x + move.x, driver.y);
    if (!blocked(p) && Vector2Distance(p, parked) > 2.2f)
        driver = p;
    p = V(driver.x, driver.y + move.y);
    if (!blocked(p) && Vector2Distance(p, parked) > 2.2f)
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
