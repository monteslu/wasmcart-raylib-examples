#pragma once
static void drawIntercept(float t) {
    if (!rotors && !falling)
        return;
    Vector3 p = P(target.x, altitude, target.y);
    Vector2 dir = facing(flightYaw);
    Vector3 forward = P(dir.x, 0, dir.y), right = P(-dir.y, 0, dir.x);
    DrawCylinderEx(Vector3Subtract(p, forward), Vector3Add(p, forward), .78f, .51f, 8, C(593444));
    for (int i = -1; i <= 1; i += 2) {
        Vector3 a = Vector3Add(p, Vector3Scale(right, i * .75f));
        DrawCylinderEx(Vector3Subtract(a, forward), Vector3Add(a, forward), .34f, .16f, 7,
                       C(d8812c));
        for (int j = -1; j <= 1; j += 2) {
            Vector3 hub = Vector3Add(Vector3Add(p, Vector3Scale(right, 2.1f * i)),
                                     Vector3Scale(forward, j * 1.31f));
            hub.y += .35f;
            DrawCylinderEx(a, hub, .22, .13, 7, C(454568));
            DrawCylinderEx(hub, Vector3Add(hub, P(0, .19, 0)), .79, .88, 14, C(212532));
            DrawCircle3D(hub, .8, P(1, 0, 0), 90, lit(SEA));
            float angle = t * 34 * i * j;
            Vector3 blade = P(.84f * sinf(angle), 0, .84f * cosf(angle));
            hub.y += .23f;
            lamp(Vector3Subtract(hub, blade), Vector3Add(hub, blade), .04f, j > 0 ? SEA : ROSE);
            if (falling || (bikeFire > 5 && Vector3Distance(sparkAt, p) < 6)) {
                for (int n = 0; n < 7; n++) {
                    float f = fmodf(t * 2 + seed(n * 13 + 12), 1);
                    Vector3 q =
                        Vector3Add(hub, P(i * f * .92f, f * f * -2.7f, .1f + f * (3 + seed(n))));
                    lamp(q, Vector3Add(q, P(0, .07, -f * .66f)), .04f * (1 - f),
                         n % 2 ? SUN : ROSE);
                }
            }
        }
    }
    DrawCube(Vector3Add(p, P(0, -.6, 0)), 1.28, .68, 1.24, C(ce5d26));
    lamp(Vector3Subtract(p, forward), Vector3Subtract(p, Vector3Scale(forward, 1.18f)), .31, ROSE);
    if (deflector) {
        float r = 3.25f + .16f * sinf(t * 9);
        for (int i = 0; i < 4; i++) {
            float a = t * 2 + i * PI * .25f;
            DrawCircle3D(p, r, P(sinf(a), cosf(a), .4f), 90, lit(i % 2 ? ROSE : SUN));
        }
        for (int i = 0; i < 33; i++) {
            float a = seed(i + 64) * 2 * PI + t * 3, y = seed(i * 9) * 2 - 1;
            float h = r * sqrtf(1 - y * y);
            Vector3 q = Vector3Add(p, P(h * cosf(a), r * y, h * sinf(a)));
            lamp(q, Vector3Add(q, P(-.23f * sinf(a), 0, .23f * cosf(a))), .037f, ROSE);
        }
    }
    if (bikeFire > 7) {
        Vector2 f = facing(heading);
        Vector3 start =
            P(driver.x + f.x * 1.42f - f.y * .31f, 1.06f, driver.y + f.y * 1.42f + f.x * .31f);
        if (ridingBike())
            start = bikeMuzzle();
        for (int i = 0; i < 16; i++) {
            Vector3 q = Vector3Lerp(start, sparkAt, (i + 1) / 16.f);
            if (i < 15)
                q.y += .18f * sinf(i * 73 + tick);
            lamp(start, q, .024f + i * .002f, i % 4 ? SEA : WHITE);
            start = q;
        }
    }
    if ((volley <= 46 || salvo) && sight(driver, target)) {
        Vector3 q = P(lockPoint.x, .12f, lockPoint.y);
        DrawCircle3D(q, 4, P(1, 0, 0), 90, lit(ROSE));
        lamp(p, q, salvo ? .13f : .017f, ROSE);
        if (salvo)
            DrawSphereEx(q, salvo * .14f, 7, 11, lit(SUN));
    }
}
static void interceptHud(Camera3D cam) {
    pill(16, 15, 238, 54, INK);
    text("SKYJACK   /   EMP", 135, 21, 16, WHITE);
    for (int i = 0; i < rotors; i++)
        DrawRectangle(34 + i * 25, 47, 21, 6, SEA);
    bool lock = lockedOn() && !deflector;
    if (lock && rotors) {
        Vector2 p = GetWorldToScreenEx(P(target.x, altitude, target.y), cam, 800, 450);
        DrawRing(p, 22, 23.5f, 0, 360, 32, bikeFire > 7 ? WHITE : SUN);
    }
    pill(546, 15, 238, 54, INK);
    text(TextFormat("%03d M    /   %03d KM/H", (int)Vector2Distance(target, driver),
                    (int)(fabsf(motor) * 3.6f)),
         665, 21, 14, WHITE);
    for (int i = 0; i < armor; i++)
        DrawRectangle(570 + i * 20, 47, 17, 6, hurt ? ROSE : SEA);
    pill(16, 74, 238, 30, INK);
    text(falling                                               ? "DOWN   /   STOP AND EXIT"
         : volley < 46 && Vector2Distance(target, driver) < 52 ? "DODGE THE RED BEAM"
         : deflector                                           ? "SHIELD UP   /   HANG BACK"
         : !walking && !ridingBike()                           ? "EXIT TO USE EMP"
         : lock                                                ? "HOLD R / F   DISABLE DRONE"
                                                               : "CLOSE IN AND FACE DRONE",
         135, 81, 13, lock ? SUN : MILK);
}
