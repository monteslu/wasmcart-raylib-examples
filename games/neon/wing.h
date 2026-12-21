#pragma once
// Each sentry turns its lens toward the street and banks its fans through turns.
static void sentryBody(Sentry g, int id, float t) {
    Vector3 p = P(g.pos.x, g.y, g.pos.y);
    float yaw = atan2f(driver.x - p.x, driver.y - p.z);
    float bank = .26f * sinf(2.4f * t + id * 3);
    Vector3 f = P(sinf(yaw), 0, cosf(yaw));
    Vector3 right = P(cosf(yaw) * cosf(bank), sinf(bank), -sinf(yaw) * cosf(bank));
    Vector3 top = Vector3CrossProduct(f, right);
    float focus = 1 - Clamp(g.charge / 35.f, 0, 1);
    int model = id % 4;
    Color shell = finishCoat(((Color[]){C(125979), C(922f45), C(d69935), C(a6bdcf)})[model], 254);
    Color carbon = finishCoat(C(111828), 251), rim = finishCoat(C(d6ccb7), 252);
    Color eye = focus > 0 ? SUN : ROSE;
#define DPT(x, y, z)                                                                               \
    Vector3Add(p, Vector3Add(Vector3Scale(right, (x)),                                             \
                             Vector3Add(Vector3Scale(top, (y)), Vector3Scale(f, (z)))))
    DrawCylinderEx(DPT(0, 0, -.59f), DPT(0, 0, .21f), .24f, .43f, 12, shell);
    DrawCylinderEx(DPT(0, 0, .21f), DPT(0, 0, .33f), .435f, .33f, 12, carbon);
    DrawCylinderEx(DPT(0, 0, .33f), DPT(0, 0, .37f), .32f, .29f, 18, rim);
    DrawSphereEx(DPT(0, 0, .34f), .24f, 9, 18, finishCoat(C(08182d), 253));
    DrawSphereEx(DPT(0, 0, .53f), .115f + focus * .115f, 8, 14, lit(eye));
    DrawSphereEx(DPT(-.046f, .038f, .628f + focus * .11f), .052f, 6, 8, lit(WHITE));
    for (int j = 0; j < 6; j++) {
        float a = j * PI / 3 + t * (1 + focus * 6);
        float r = .318f + .12f * focus;
        lamp(DPT(r * cosf(a), r * sinf(a), .38f), DPT(r * cosf(a + .68f), r * sinf(a + .68f), .38f),
             .019f, eye);
    }
    for (int side = -1; side <= 1; side += 2) {
        float x = side * (model == 3 ? 1.16f : .86f);
        float y = ((float[]){.14f, .49f, -.22f, .03f})[model] + .06f * sinf(6 * t + id);
        Vector3 root = DPT(.28f * side, 0, -.18f), hub = DPT(x, y, -.12f);
        DrawCylinderEx(root, hub, .144f, .076f, 9, shell);
        DrawCylinderEx(DPT(.28f * side, .03f, .14f), hub, .058f, .035f, 7, rim);
        quad(root, hub, DPT(x * .81f, y, -.48f), DPT(.21f * side, 0, -.65f), shell);
        float fin = model == 1 ? -.55f : model == 2 ? .83f : .34f;
        quad(DPT(.26f * side, 0, -.23f), DPT(.38f * side, fin * .6f, -.29f),
             DPT(.51f * side, fin, -.89f), DPT(.33f * side, .09f, -.64f), shell);
        lamp(DPT(.38f * side, fin * .6f, -.29f), DPT(.51f * side, fin, -.89f), .019f, eye);
        DrawCylinderEx(DPT(x, y - .15f, -.12f), DPT(x, y + .077f, -.12f), .091f, .14f, 9, carbon);
        for (int j = 0; j < 16; j++) {
            float a = j * PI / 8, b = a + PI / 8;
            Vector3 u = DPT(x + .405f * cosf(a), y, .405f * sinf(a) - .12f);
            Vector3 v = DPT(x + .405f * cosf(b), y, .405f * sinf(b) - .12f);
            DrawCylinderEx(u, v, .054f, .054f, 6, shell);
            if (j < 7)
                lamp(Vector3Add(u, Vector3Scale(top, .055f)),
                     Vector3Add(v, Vector3Scale(top, .055f)), .016f, focus ? eye : SEA);
        }
        for (int j = 0; j < 3; j++) {
            float a = j * PI * 2 / 3 + side * t * 43;
            DrawCylinderEx(hub, DPT(x + .363f * cosf(a), y, .363f * sinf(a) - .12f), .052f, .019f,
                           5, rim);
        }
        if (model == 3 || model == 1) {
            Vector3 claw = DPT(.62f * side, -.48f, .18f);
            DrawCylinderEx(root, claw, .076f, .048f, 8, carbon);
            DrawCylinderEx(claw, DPT(.48f * side, -.3f, .45f), .081f, .02f, 6, shell);
        }
    }
#undef DPT
}
static void drawDischarge(void) {
    if (!capacitor.life)
        return;
    float fade = capacitor.life / 19.f;
    for (int j = 0; j < capacitor.targets; j++) {
        Vector3 tip = j ? capacitor.b : capacitor.a;
        DrawSphereEx(tip, .13f + fade * .21f, 7, 9, lit(WHITE));
        for (int k = 0; k < 14; k++) {
            int key = 27 * k + 181 * j;
            Vector3 away =
                Vector3Scale(P(seed(key) - .5f, seed(key + 9) - .5f, seed(key + 31) - .5f), 3.8f);
            Vector3 point = Vector3Add(tip, Vector3Scale(away, 1 - fade));
            lamp(point, Vector3Add(point, Vector3Scale(away, .22f * fade)), .021f * fade, SEA);
        }
    }
    if (capacitor.targets < 2)
        return;
    for (int n = 0; n < 3; n++) {
        Vector3 prev = capacitor.a;
        for (int i = 1; i <= 23; i++) {
            int k = 143 * i + 119 * n + capacitor.life / 3;
            float u = i / 23.f;
            Vector3 q = Vector3Lerp(capacitor.a, capacitor.b, u);
            float r = sinf(u * PI);
            q.y += r * (.48f * n + .42f * (seed(k) - .5f) - .2f);
            q.x += r * .32f * (seed(k + 8) - .5f);
            q.z += r * .32f * (seed(k + 4) - .5f);
            lamp(prev, q, (n ? .016f : .045f) * fade, n ? SEA : WHITE);
            prev = q;
        }
    }
}
static void packHud(void) {
    if (!walking || raid < 0 || (!remaining() && !capacitor.life))
        return;
    if (capacitor.life || capacitor.primed) {
        pill(310, 65, 180, 30, Fade(INK, .86f));
        text(capacitor.primed         ? "ARC READY"
             : capacitor.targets == 2 ? "CHAIN   +225"
                                      : "ARC HIT   +75",
             400, 72, 15, SEA);
    } else if (reload) {
        int total = reloadTicks(), half = difficulty == EASY ? 8 : 6;
        float x = 152.f / total;
        pill(310, 65, 180, 44, Fade(INK, .91f));
        cartHint(400, 80, 20, WC_NORTH, "",
                 capacitor.attempted ? "Reloading"
                 : catchPack()       ? "Pulse now"
                                     : "Time reload");
        DrawRectangle(324, 95, 152, 6, C(46516d));
        if (!capacitor.attempted)
            DrawRectangle(324 + (total - total / 2 - half) * x, 95, (2 * half + 1) * x, 6, SEA);
        DrawRectangle(323 + (total - reload) * x, 92, 3, 12, WHITE);
    }
}
