#pragma once
// Each articulated section has a bright bevel, a folded face and a dark spine.
static void blade(Vector2 a, Vector2 b, float w, Color paint) {
    Vector2 dir = Vector2Normalize(Vector2Subtract(b, a));
    Vector2 normal = V(-dir.y * w, dir.x * w);
    Vector2 mid = Vector2Lerp(a, b, .38f);
    Vector2 left = Vector2Subtract(mid, normal), right = Vector2Add(mid, normal);
    Color shine = ColorLerp(paint, WHITE, .54f);
    plate(a, left, b, ColorLerp(paint, INK, normal.y > 0 ? .13f : .65f));
    plate(a, right, b, ColorLerp(paint, INK, normal.y > 0 ? .65f : .13f));
    line(left, b, 2, normal.y > 0 ? shine : INK);
    line(right, b, 2, normal.y > 0 ? INK : shine);
    line(a, b, 1.4f, ColorLerp(paint, WHITE, .32f));
}
static void socketAt(Vector2 p, float size, Color light) {
    DrawCircleV(p, size + 2, C(080d1b));
    enamel(p.x, p.y, size, size, C(587094));
    DrawCircleV(p, size * .72f, INK);
    DrawRing(p, size * .45f, size * .59f, 0, 360, 24, light);
    enamel(p.x, p.y, size * .29f, size * .29f, C(99aec8));
}
static void mantisBody(float t) {
    Vector2 eye = bug.eye;
    float shake = bug.stun ? 1.8f : bug.death ? 6 : 0;
    eye.x += shake * sinf(t * 94);
    Color light = bug.stun ? SEA : bug.stage == 2 ? ROSE : C(ff9439);
    Color shell = bug.flash ? C(fff5d7) : bug.stage == 2 ? C(f65364) : C(ffb337);
    Color cobalt = C(627aa7);
    float flare = 1 + .13f * sinf(t * 12);
    for (int j = 0; j < 2; j++) {
        float s = j ? 1 : -1;
#define M(X, Y) V(eye.x + s * (X), eye.y + (Y))
        // The vanes unfold as the outer armor burns away.
        float spread = bug.stage * 19 + 9 * sinf(t * 4 + .45f * j);
        Vector2 tip = M(170 + spread, -38 - spread * .48f);
        plate(M(36, -32), tip, M(77, 9), Fade(light, .21f));
        blade(M(38, -23), tip, 14, cobalt);
        blade(M(47, -6), M(135 + spread, 6), 10, shell);
        line(M(74, -21), tip, 1.5f, light);
        Vector2 vent = M(96 + spread * .35f, -31);
        blade(vent, Vector2Lerp(vent, tip, .78f), 6, C(12203d));
        line(vent, Vector2Lerp(vent, tip, .5f + .19f * sinf(t * 7)), 2.2f, light);
        glow(vent.x, vent.y, 15, light);
        if (bug.stage) {
            blade(M(27, -43), M(113 + spread, -82), 11, shell);
            line(M(57, -51), M(106 + spread, -76), 2, light);
        }
        Vector2 hub = M(51, 6);
        int k = bug.clock[j];
        float lift = Clamp(k / 43.f, 0, 1);
        float drop = Clamp((k - 56) / 16.f, 0, 1);
        float retreat = Clamp((k - 81) / 25.f, 0, 1);
        Vector2 idle = M(156 + 23 * sinf(t * 2 + j), 51 + 12 * cosf(t * 3 + j));
        Vector2 claw =
            Vector2Lerp(Vector2Lerp(idle, M(119, -32), lift), bug.impact[j], drop * drop);
        claw = Vector2Lerp(claw, idle, retreat);
        Vector2 joint = M(102 + 17 * cosf(t * 4 + j), -23);
        joint = Vector2Lerp(joint, Vector2Add(Vector2Lerp(hub, claw, .55f), V(57 * s, -48)),
                            drop * (1 - retreat));
        line(hub, joint, 22, INK);
        line(joint, claw, 15, INK);
        line(joint, claw, 7, C(97adbd));
        blade(hub, joint, 20, shell);
        blade(joint, Vector2Lerp(joint, claw, .8f), 17, cobalt);
        line(Vector2Lerp(joint, claw, .32f), claw, 3, k && k < 72 ? ROSE : light);
        socketAt(joint, 12, light);
        socketAt(hub, 20, light);
        Vector2 hook = Vector2Add(claw, V(-s * 28, 34));
        Vector2 point = Vector2Add(claw, V(-s * 66, 38 - 26 * lift * (1 - retreat)));
        blade(Vector2Add(claw, V(15 * s, -19)), hook, 18, shell);
        blade(Vector2Lerp(claw, hook, .6f), point, 11, C(c5eafa));
        line(hook, point, 2, WHITE);
        socketAt(claw, 11, k ? ROSE : light);
        if (k && k < 72) {
            glow(claw.x, claw.y, 38, ROSE);
            line(claw, bug.impact[j], 1.4f, Fade(ROSE, .55f));
        }
        blade(M(26, -27), M(57, -75 + 5 * sinf(t * 4)), 9, cobalt);
        blade(M(41, 9), M(16, 65 - 5 * flare), 12, shell);
#undef M
    }
    DrawPoly(eye, 6, 55, 30, C(080d19));
    DrawPolyLinesEx(eye, 6, 53, 30, 3, cobalt);
    for (int s = -1; s <= 1; s += 2) {
        Vector2 ridge = Vector2Add(eye, V(s * 62, -39));
        blade(Vector2Add(eye, V(0, -23)), ridge, 21, shell);
        blade(ridge, Vector2Add(eye, V(s * 27, 40)), 16, shell);
        line(Vector2Add(eye, V(24 * s, -19)), Vector2Add(eye, V(46 * s, -29)), 4, WHITE);
    }
    DrawCircleV(eye, 34, INK);
    for (int j = 0; j < 3; j++)
        DrawRing(eye, 28, 32, 120 * j + t * 94, 120 * j + 101 + t * 94, 22, light);
    glow(eye.x, eye.y, 73 * flare, light);
    enamel(eye.x, eye.y, 23, 23, light);
    DrawCircleV(eye, 15, C(410f24));
    DrawEllipse(eye.x, eye.y, 5 * flare, 14, WHITE);
    if (bug.hp && !bug.death && bug.nextShot <= 38) {
        float q = 1 - bug.nextShot / 38.f;
        DrawRing(eye, 36 + 19 * (1 - q), 38 + 19 * (1 - q), -90, 360 * q - 90, 40, SUN);
        glow(eye.x, eye.y, 30 * q, SUN);
    }
    line(V(eye.x - 53, eye.y), V(eye.x + 53, eye.y), 2, Fade(WHITE, .54f));
}
static void mantisView(void) {
    float t = elapsed / 60.f;
    accelerator(21, 46, 758, 361, t);
    for (int j = 0; j < 2; j++) {
        int k = bug.clock[j];
        if (!k)
            continue;
        Vector2 p = bug.impact[j];
        if (k < 72) {
            DrawCircleV(p, 38, Fade(ROSE, .24f));
            DrawRing(p, 35, 38, -90, k * 5 - 90, 52, ROSE);
            DrawCircleLinesV(p, 80 - k * .59f, MILK);
            line(V(p.x - 9, p.y), V(p.x + 9, p.y), 2, WHITE);
            line(V(p.x, p.y - 9), V(p.x, p.y + 9), 2, WHITE);
        } else {
            float r = (k - 72) * 4.25f;
            DrawRing(p, fmaxf(0, r - 15), r + 9, 0, 360, 96, Fade(ROSE, .28f));
            DrawRing(p, fmaxf(0, r - 6), r + 3, 0, 360, 96, ROSE);
            DrawRing(p, fmaxf(0, r - 2), r + 1, 0, 360, 96, WHITE);
        }
    }
    if (bug.hp || bug.death > 53)
        mantisBody(t);
    if (bug.death) {
        float q = 1 - bug.death / 90.f;
        glow(bug.eye.x, bug.eye.y, 40 + 190 * sinf(q * PI), SUN);
        if (bug.death <= 53) {
            float r = (53 - bug.death) * 6;
            DrawRing(bug.eye, r, r + 8, 0, 360, 96, Fade(MILK, bug.death / 53.f));
            for (int j = 0; j < 25; j++) {
                float a = j * 2.4f + q;
                Vector2 dir = V(cosf(a), sinf(a));
                Vector2 p =
                    Vector2Add(bug.eye, Vector2Scale(dir, r * (.39f + .55f * sinf(j * 47))));
                blade(p, Vector2Add(p, Vector2Scale(dir, 27)), 7, j % 3 ? SUN : SEA);
            }
        }
    }
    if (bug.cells) {
        DrawRing(bug.eye, 55, 59, 0, 360, 60, SEA);
        for (int k = 0; k < 3; k++) {
            if (!(bug.cells & (1 << k)))
                continue;
            Vector2 p = cells[k];
            line(bug.eye, p, 2, Fade(SEA, .44f));
            glow(p.x, p.y, 61, SEA);
            DrawRing(p, 32, 34, 0, 360, 36, SEA);
            DrawPoly(p, 6, 23, t * 78, SEA);
            DrawPoly(p, 6, 19, t * 78, INK);
            blade(Vector2Add(p, V(4, -15)), Vector2Add(p, V(-4, 15)), 11, MILK);
            pill(p.x - 37, p.y - 54, 74, 21, INK);
            text("BREAK", p.x, p.y - 52, 15, SEA);
        }
    }
    for (int j = 0; j < 96 && bug.hp; j++) {
        Bolt b = bug.bolts[j];
        if (!b.age)
            continue;
        bool friendly = b.owner >= 0;
        Color c = friendly ? wcColor(b.owner) : b.plasma ? SUN : ROSE;
        Vector2 v = Vector2Normalize(b.v);
        float radius = b.plasma ? 13 : friendly ? 3 : 6;
        Vector2 tail = Vector2Subtract(b.p, Vector2Scale(v, 4 * radius + 6));
        line(tail, b.p, radius * 1.45f, Fade(c, .36f));
        line(Vector2Lerp(tail, b.p, .34f), b.p, radius * .59f, c);
        glow(b.p.x, b.p.y, radius * 3.2f, c);
        DrawCircleV(b.p, radius, c);
        DrawCircleV(b.p, radius * .57f, WHITE);
        if (b.plasma)
            for (int m = 0; m < 2; m++)
                DrawRing(b.p, 16, 18, t * 420 + m * 180, t * 420 + 132 + m * 180, 16, c);
    }
    for (int i = 0; i < 4; i++) {
        Node n = nodes[i];
        Color c = wcColor(i);
        int x = n.p.x, y = n.p.y;
        if (!n.life) {
            if (bug.repairs[i]) {
                DrawRing(n.p, 39, 42, 0, 360, 48, c);
                text("+", x, y - 26, 30, SEA);
                text("REPAIR", x, y + 3, 13, WHITE);
            }
            continue;
        }
        skimmer(i, n, c, t);
        if (hideHud())
            continue;
        int dy = y > 365 ? -37 : 30;
        pill(x - 28, y + dy - 3, 56, 18, INK);
        for (int k = 0; k < n.life; k++)
            DrawCircle(x + (2 * k + 1 - n.life) * 4, y + dy + 2, 3, c);
        if (bug.heat[i])
            pill(x - 23, y + dy + 8, 46 * bug.heat[i] / 100, 3, bug.jam[i] ? ROSE : SUN);
        if (!n.dash)
            DrawRing(n.p, 26, 28, 43, 137, 18, SEA);
    }
    if (hideHud() || mode == END)
        return;
    pill(22, 6, 756, 34, INK);
    text("MANTIS", 87, 12, 20, SUN);
    pill(150, 17, 411, 12, C(322c43));
    if (bug.hp)
        pill(150, 17, 411 * bug.hp / bug.hull, 12, bug.stun ? SEA : ROSE);
    for (int j = 1; j < 3; j++)
        DrawRectangle(149 + j * 137, 15, 3, 16, INK);
    text(bug.cells  ? "SHIELD"
         : bug.stun ? "STUN"
                    : TextFormat("PHASE %d", bug.stage + 1),
         633, 13, 17, bug.stun ? SEA : MILK);
    text(TextFormat("%02d", (3659 - elapsed) / 60), 735, 10, 23, SUN);
    pill(54, 410, 692, 35, INK);
    if (bug.cells) {
        wcHint(400, 428, 22, WC_DPAD, "", "Drive through the mint cells to break the shield");
        return;
    }
    if (wcSeat(&party, WC_KEYBOARD) >= 0) {
        wcHint(157, 428, 23, WC_KEY, "C", "Fire (hold)");
        wcHint(389, 428, 23, WC_KEY, "X", "Return gold");
        wcHint(630, 428, 23, WC_KEY, "Space", "Jump red");
        return;
    }
    wcHint(157, 428, 23, WC_WEST, "", "Fire (hold)");
    wcHint(389, 428, 23, WC_EAST, "", "Return gold");
    wcHint(630, 428, 23, WC_SOUTH, "", "Jump red");
}

static void circuitLobby(float t) {
    // Keep the preview separate from the player seats until Start.
    bug.eye = V(578, 137 + 6 * sinf(t * 2.3f));
    bug.stage = 1;
    accelerator(0, 0, 800, 450, t);
    if (hunt)
        mantisBody(t);
    else {
        Vector2 p = V(557, 126);
        float y = p.y + 24 * sinf(t * 3);
        glow(p.x, y, 120, ROSE);
        line(V(375, y), V(734, y), 16, Fade(ROSE, .6f));
        line(V(375, y), V(734, y), 5, ROSE);
        line(V(375, y), V(734, y), 2, WHITE);
        carriage(V(375, y), V(0, 1), ROSE, t, -1);
        carriage(V(734, y), V(0, 1), ROSE, t, 1);
        circuitPortrait(0, 504, y - 18, t);
        circuitPortrait(1, 624, y + 24, t);
    }
    DrawRectangleGradientH(0, 0, 448, 235, INK, Fade(INK, 0));
    text("CIRCUIT", 178, 15, 65, SEA);
    text("PANIC", 178, 70, 72, ROSE);
    pill(23, 155, 320, 45, INK);
    wcGlyph(WC_HORIZONTAL, 51, 178, 26, "");
    text(hunt ? "MANTIS   /   CO-OP" : "LIVE RAILS   /   VS", 197, 165, 22, SUN);
    pill(39, 212, 722, 45, INK);
    if (hunt) {
        wcHint(215, 223, 18, WC_WEST, "", "Hold to fire");
        label("or hold C      /      1 to 4 pilots      /      Dash into gold", 489, 215, 399, 16,
              WHITE);
    } else
        label(RULE, 400, 214, 687, 17, WHITE);
    difficultyBar(235, true);
    for (int i = 0; i < 4; i++) {
        int x = 131 + 179 * i, d = device(i);
        Color c = wcColor(i);
        panel(x - 84, 265, 168, 73, c);
        circuitPortrait(i, x - 50, 301 + 4 * sinf(2 * t + i), t);
        text(d == WC_KEYBOARD ? "KEYS"
             : d == WC_CPU    ? (hunt ? "JOIN" : "CPU")
                              : TextFormat("PAD %d", d + 1),
             x + 25, 277, 19, c);
        text(human(i) ? "READY" : "OPEN", x + 25, 304, 14, MILK);
    }
    pill(47, 346, 705, 90, INK);
    wcHint(174, 369, 25, WC_SOUTH, "", "Join");
    wcHint(388, 369, 25, WC_EAST, "", "Leave");
    wcHint(612, 369, 25, WC_START, "", "Play");
    wcHint(174, 411, 22, WC_KEY, "Space", "Join");
    wcHint(388, 411, 22, WC_KEY, "X", "Leave");
    wcHint(612, 411, 22, WC_KEY, "Enter", "Play");
}
