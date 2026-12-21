#pragma once
// Local space inside the gallery. Street coordinates and the parked car
// stay intact, even if you leave without touching a case.
static const Vector2 jewel = {0, -11}, ruby = {-5.6f, -4.5f};
typedef struct {
    Vector2 p;
    float yaw, tilt, height, vy, crouch;
    int clock, remaining, strikes, hit, notice;
    bool taken, extra;
} Gallery;
static Gallery hall;
static bool nearGallery(void) {
    return walking && quietCity() && !hotCar() && Vector2Distance(driver, galleryDoor) < 3.65f;
}
static float gapCenter(void) {
    return 3.95f * sinf(hall.clock * (difficulty == EASY     ? .017f
                                      : difficulty == EXPERT ? .033f
                                                             : .023f));
}
static int galleryValue(void) { return 3900 + (hall.extra ? 2800 : 0) + (hall.strikes ? 0 : 1600); }
static bool atExit(void) { return hall.p.y >= 10.25f && fabsf(hall.p.x) < 2.35f; }
static void leaveGallery(void) {
    insideGallery = false;
    heading = course = chase = PI * .5f;
    pitchView = -.05f;
    if (hall.taken) {
        banked |= 1 << 11;
        SaveFileData("vaults", &banked, sizeof banked);
        int take = galleryValue();
        score += take;
        streetWin(!hall.strikes ? "CLEAN GETAWAY" : "GALLERY HIT", take);
    }
}
static bool clearPlinth(Vector2 p, Vector2 center) { return Vector2Distance(p, center) > 1.23f; }
static void galleryStep(void) {
    Gallery *h = &hall;
    h->clock++;
    if (h->hit)
        h->hit--;
    if (h->notice)
        h->notice--;
    if (h->taken && --h->remaining <= 0) {
        finish("SHUTTERS LOCKED", false);
        return;
    }
    float look = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    float pitch = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y);
    h->yaw +=
        .042f * (down(R, KEY_RIGHT) - down(L, KEY_LEFT)) + (fabsf(look) > .12f ? .047f * look : 0);
    h->tilt = Clamp(h->tilt + .022f * (IsKeyDown(KEY_I) - IsKeyDown(KEY_K)) -
                        (fabsf(pitch) > .12f ? .036f * pitch : 0),
                    -.83f, .87f);
    bool duck = down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C);
    h->crouch = Lerp(h->crouch, duck ? 1 : 0, .35f);
    if (pressed(B, KEY_X) && h->height == 0 && !duck) {
        h->vy = .149f;
        ping(3);
    }
    h->height = fmaxf(0, h->height + h->vy);
    h->vy = h->height > 0 ? h->vy - .009f : 0;
    float strafe = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
    bool sprint = down(A, KEY_SPACE);
    Vector2 move =
        Vector2Add(Vector2Scale(facing(h->yaw), sprint && !axis(1) ? 1 : -axis(1)),
                   Vector2Scale(facing(h->yaw + PI * .5f), fabsf(strafe) > .16f ? strafe : 0));
    if (Vector2Length(move) > 1)
        move = Vector2Normalize(move);
    move = Vector2Scale(move, duck ? .066f : sprint ? .16f : .096f);
    Vector2 p = Vector2Add(h->p, move);
    p.x = Clamp(p.x, -7.42f, 7.42f);
    p.y = Clamp(p.y, -13.4f, 13.35f);
    if (clearPlinth(p, jewel) && clearPlinth(p, ruby))
        h->p = p;
    bool low = fabsf(h->p.y - 6) < .32f && h->height < .61f;
    bool high = fabsf(h->p.y - 1) < .32f && (h->crouch < .68f || h->height > .03f);
    bool gate = fabsf(h->p.y + 7) < .34f && fabsf(h->p.x - gapCenter()) > 1.31f;
    if (!h->hit && (low || high || gate)) {
        h->hit = 42;
        h->strikes++;
        ping(0);
        if (h->strikes >= 3) {
            finish("SECURITY LOCKDOWN", false);
            return;
        }
    }
    if (!pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F))
        return;
    if (atExit()) {
        leaveGallery();
        return;
    }
    if (!h->taken && Vector2Distance(h->p, jewel) < 3.35f) {
        h->taken = true;
        h->remaining = 60 * (difficulty == EASY ? 32 : difficulty == EXPERT ? 14 : 21);
        ping(11);
    } else if (h->taken && !h->extra && Vector2Distance(h->p, ruby) < 3.25f) {
        h->extra = true;
        ping(9);
    } else
        h->notice = 72;
}
static bool enterGallery(void) {
    if (!nearGallery() || press.open || !pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F))
        return false;
    hall = (Gallery){.p = V(0, 12), .tilt = -.068f};
    motor = jumpY = lift = 0;
    districtStart = 4;
    pin = -1;
    roaming = insideGallery = true;
    ping(6);
    return true;
}
