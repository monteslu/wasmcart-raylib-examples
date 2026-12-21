#pragma once
// The paper pays for improvements to each plate. Two bits per subject in
// the existing vault ledger preserve the first five campaign flags.
enum { WHEEL, LIGHT, SAIL };
static const char *subjects[] = {"PIER WHEEL", "NORTH LIGHT", "SOUTH SAILS"};
typedef struct {
    bool open, zoom;
    int focus, shutter, paid, grade;
    float pitch, coast, drift, yaw, height;
    int launch;
} PressCamera;
static PressCamera press;
static bool canShootPhoto(void) {
    return walking && driver.x >= 175 && quietCity() && !hotCar() && jumpY <= 0;
}
static const float flightX = 216;
static Vector3 subject(int i) {
    return i == WHEEL ? P(244, 26, -11)
           : i == LIGHT
               ? P(231, 18, -86)
               : P(242, 11 + .22f * sinf(elapsed * 1.65f), 127 + 11 * sinf(elapsed * .139f));
}
static int starsFor(int i) { return (banked >> (5 + 2 * i)) & 3; }
static float lens(void) { return press.zoom ? 32 : 58; }
static Vector2 framing(int i, float *fill) {
    // Project the subject's centre into the same 800x450 layout as the HUD.
    Vector3 q = subject(i);
    Vector2 diff = V(q.x - flightX, q.z - press.coast);
    float height = q.y - press.height, along = Vector2DotProduct(diff, facing(press.yaw));
    float depth = along * cosf(press.pitch) + height * sinf(press.pitch);
    float scale = 225 / tanf(lens() * DEG2RAD * .5f) / fmaxf(.1f, depth);
    *fill = scale * (i == WHEEL ? 46 : i == LIGHT ? 39 : 23) * cosf(press.pitch) / 450;
    if (depth <= 1)
        return V(-900, -900);
    return V(400 + scale * Vector2DotProduct(diff, facing(press.yaw + PI * .5f)),
             225 - scale * (height * cosf(press.pitch) - along * sinf(press.pitch)));
}
static int ratePhoto(int i) {
    float fill;
    Vector2 point = framing(i, &fill);
    float miss = Vector2Distance(point, V(400, 225));
    if (press.launch || miss > 94 || fill < .22f || fill > 1.06f)
        return 0;
    // The wheel and its pier cut across the long sightline between bays.
    // Photograph each end of the harbour from its side of the pier.
    if ((i == LIGHT && press.coast > -13) || (i == SAIL && press.coast < -9))
        return 0;
    // Negative space around the entire silhouette matters for a cover.
    if (miss > 46 || fill < .39f || fabsf(point.y - 225) + fill * 225 > 224)
        return 1;
    return miss <= 18 && fill >= .49f && fill <= .83f ? 3 : 2;
}
static bool pressStep(void) {
    bool toggle = pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C);
    if (!press.open) {
        if (!toggle || !canShootPhoto())
            return false;
        press.open = true;
        press.coast = Clamp(driver.y, -150, 174);
        press.drift = press.pitch = 0;
        press.launch = 52;
        press.height = 4;
        press.yaw = atan2f(244 - flightX, press.coast + 11);
        motor = stride = 0;
        ping(5);
    } else if (toggle || pressed(B, KEY_X)) {
        press.open = false;
        press.shutter = 0;
        press.zoom = false;
        press.focus = 0;
        return true;
    }
    float pan = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    float tilt = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y);
    float speed = press.zoom ? .009f : .018f;
    bool fly = down(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_E);
    press.yaw += speed * (fabsf(pan) > .15f ? pan : axis(0));
    press.pitch = Clamp(press.pitch - speed * (fabsf(tilt) > .15f ? tilt
                                               : fly              ? 0
                                                                  : axis(1)),
                        -.75f, .98f);
    press.drift = Lerp(press.drift, fly ? axis(1) * .49f : 0, .11f);
    press.coast = Clamp(press.coast + press.drift, -150, 174);
    if (press.launch)
        press.launch--;
    float lift = 1 - press.launch / 52.f;
    press.height = 4 + 19 * lift * lift * (3 - 2 * lift);
    if (press.shutter)
        press.shutter--;
    if (pressed(A, KEY_SPACE))
        press.zoom = !press.zoom;
    if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V)) {
        press.focus = (press.focus + 1) % 3;
        press.shutter = 0;
        ping(3);
    }
    if (pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F) && press.shutter < 38) {
        int i = press.focus, old = starsFor(i);
        press.grade = ratePhoto(i);
        press.shutter = 55;
        press.paid = 0;
        if (press.grade > old) {
            int fees[] = {0, 300, 750, 1500};
            press.paid = fees[press.grade] - fees[old];
            banked += (press.grade - old) << (5 + 2 * i);
            SaveFileData("vaults", &banked, sizeof banked);
            credit(press.paid);
        }
        ping(press.paid ? 10 : 1);
    }
    return true;
}
static void viewfinder(void) {
    int i = press.focus, grade = ratePhoto(i);
    float fill;
    Vector2 p = framing(i, &fill);
    Color focus = grade == 3 ? SEA : grade ? SUN : WHITE;
    for (int j = 1; j <= 2; j++) {
        DrawLine(800 * j / 3, 48, 800 * j / 3, 396, Fade(WHITE, .23f));
        DrawLine(38, 150 * j, 762, 150 * j, Fade(WHITE, .23f));
    }
    for (int x = -1; x <= 1; x += 2)
        for (int y = -1; y <= 1; y += 2) {
            Vector2 a = V(400 + x * 43, 225 + y * 31);
            line(a, V(a.x - x * 14, a.y), 2, focus);
            line(a, V(a.x, a.y - y * 11), 2, focus);
        }
    DrawCircle(400, 225, 2, focus);
    Vector3 q = subject(i);
    float dx = arc(atan2f(q.x - flightX, press.coast - q.z) - press.yaw);
    if (p.x > 45 && p.x < 755 && p.y > 52 && p.y < 390)
        DrawRing(p, 6, 8, 0, 360, 24, focus);
    else {
        float x = dx < 0 ? 53 : 747;
        line(V(x, 225), V(x - 12 * copysignf(1, dx), 214), 3, SUN);
        line(V(x, 225), V(x - 12 * copysignf(1, dx), 236), 3, SUN);
    }
    DrawRectangle(0, 0, 800, 45, Fade(INK, .91f));
    text("CORAL POST", 86, 13, 17, WHITE);
    cartHint(350, 22, 23, WC_NORTH, "", subjects[i]);
    for (int j = 0; j < 3; j++)
        DrawCircle(451 + j * 15, 22, 5, starsFor(i) > j ? SUN : C(52627e));
    text(press.zoom ? "70 MM" : "35 MM", 595, 14, 15, MILK);
    text(TextFormat("$%d", wallet), 714, 13, 17, SEA);
    const char *note = press.launch                      ? "Launching drone"
                       : i == LIGHT && press.coast > -13 ? "Fly north past the wheel"
                       : i == SAIL && press.coast < -9   ? "Fly south past the wheel"
                       : grade                           ? (grade == 3   ? "Cover shot"
                                                            : grade == 2 ? "Feature"
                                                                         : "Snapshot")
                       : fabsf(dx) > .23f                ? (dx < 0 ? "Pan left" : "Pan right")
                       : fabsf(p.y - 225) > 50           ? (p.y < 225 ? "Tilt up" : "Tilt down")
                       : fill > 1                        ? "Zoom out or fly away"
                                                         : "Zoom in or fly closer";
    if (press.shutter)
        note = press.paid    ? TextFormat("Published    +$%d", press.paid)
               : press.grade ? "Already on file"
                             : "Out of frame";
    pill(518, 354, 266, 33, Fade(INK, .88f));
    text(note, 651, 362, 15, focus);
    DrawRectangle(0, 397, 800, 53, Fade(INK, .91f));
    cartHint(74, 423, 22, WC_DPAD, "", "Aim");
    text("Fly   L1 / E + Up / Down", 231, 415, 15, MILK);
    DrawRectangle(31, 76, 3, 276, Fade(WHITE, .57f));
    for (int j = 0; j < 3; j++) {
        float y = 76 + (subject(j).z + 150) * 276 / 324;
        DrawCircle(32, y, 5, j == i ? SUN : WHITE);
    }
    DrawRing(V(32, 76 + (press.coast + 150) * 276 / 324), 8, 11, 0, 360, 24, SEA);
    cartHint(413, 423, 24, WC_SOUTH, "", "Zoom");
    text("R / F   Shutter", 560, 414, 17, WHITE);
    cartHint(712, 423, 24, WC_EAST, "", "Close");
    if (press.shutter > 48)
        DrawRectangle(0, 0, 800, 450, Fade(WHITE, (press.shutter - 48) * .11f));
}
