#pragma once
static void stroke(Vector2 a, Vector2 b, float width, Color color) {
    line(a, b, width, color);
    DrawCircleV(a, width * .5f, color);
    DrawCircleV(b, width * .5f, color);
}
static void bead(Vector2 p, float r, Color shade) {
    DrawCircleV(p, r + 1.46f, C(071835));
    enamel(p.x, p.y, r, r, shade);
}
static void fluke(Vector2 a, Vector2 b, float w, Color shade) {
    Vector2 dir = Vector2Subtract(b, a);
    float angle = atan2f(dir.y, dir.x);
    Vector2 arc = V(-sinf(angle) * w, cosf(angle) * w);
    Vector2 c = Vector2Lerp(a, b, .4f), lo = Vector2Subtract(c, arc), hi = Vector2Add(c, arc);
    DrawTriangle(a, hi, b, shade);
    DrawTriangle(a, b, lo, ColorLerp(shade, SEA, .39f));
    line(a, b, 1.1f, Fade(MILK, .72f));
}
static void axolotl(float x, float y, float swim) {
    Color c = wcColor(0);
    for (int s = -1; s <= 1; s += 2) {
        for (int j = -1; j <= 1; j++) {
            Vector2 a = V(x + s * 13, y - 4 + 4 * j),
                    b = V(x + s * (26 - 3 * abs(j)), y - 6 + j * 12 + swim * s * 2);
            stroke(a, b, 5.8f, INK);
            stroke(a, b, 3.45f, C(ef6085));
            for (int k = 1; k <= 3; k++) {
                Vector2 tip = Vector2Lerp(a, b, k * .25f);
                stroke(tip, Vector2Add(tip, V(2 * s, -3 + j)), 1.67f, C(ff94a5));
            }
            DrawCircleV(b, 1.9f, MILK);
        }
        Vector2 foot = V(x + s * (11 + swim * 2), y + 17 + s * swim * 3);
        stroke(V(x + s * 4, y + 6), foot, 5, INK);
        bead(foot, 3.6f, c);
    }
    DrawEllipse(x, y + 8, 11, 10, INK);
    enamel(x, y + 8, 10, 9, c);
    DrawEllipse(x, y - 3, 19, 15, INK);
    enamel(x, y - 3, 17.5f, 13.5f, c);
    for (int i = 0; i < 5; i++)
        DrawCircle(x + i * 4 - 8, y - 12 + abs(2 - i), 1.3f, C(209c94));
}
static void crab(float x, float y, float swim) {
    Color c = wcColor(1);
    for (int s = -1; s <= 1; s += 2) {
        for (int j = 0; j < 3; j++) {
            Vector2 a = V(x + s * (20 - j * 3), y + 3 + j * 3 + s * swim * 2);
            stroke(V(x + s * 6, y + 3), a, 4.1f, C(c23960));
            stroke(a, Vector2Add(a, V(s * 2, 5 + j * 2)), 2.7f, c);
        }
        Vector2 claw = V(x + s * (23 + swim * 2), y - 8 + s * swim * 4);
        stroke(V(x + s * 12, y + 5), claw, 6, INK);
        stroke(V(x + s * 12, y + 5), claw, 4, c);
        bead(claw, 7, c);
        for (int j = -1; j <= 1; j++) {
            if (!j)
                continue;
            Vector2 base = Vector2Add(claw, V(j * 4, 0));
            Vector2 tip = Vector2Add(claw, V(j * (2 + swim) - s * 3, -10));
            stroke(base, tip, 3.67f, c);
            DrawCircleV(tip, 1.81f, MILK);
        }
        stroke(V(x + s * 8, y), V(x + s * 8, y - 11), 5.4f, C(b02d52));
    }
    DrawEllipse(x, y + 3, 17.7f, 14, INK);
    enamel(x, y + 3, 16, 12.41f, c);
    DrawEllipse(x, y + 9, 10, 4, C(ffbb84));
    for (int j = 0; j < 3; j++)
        DrawCircle(x + 4 * j - 4, y + 8, 1.13f, C(de675a));
}
static void puffer(float x, float y, float swim) {
    float r = 17 + swim * .7f;
    Color c = wcColor(2);
    for (int i = 0; i < 15; i++) {
        float a = 2 * i * PI / 15 + .11f * swim;
        fluke(V(x + 14 * cosf(a), y + 14 * sinf(a)),
              V(x + (r + 5) * cosf(a), y + (r + 5) * sinf(a)), 4.3f, C(f59341));
    }
    for (int s = -1; s <= 1; s += 2)
        fluke(V(x + s * 10, y + 1), V(x + s * 27, y + 5 + 6 * s * swim), 6, C(f57139));
    bead(V(x, y), r, c);
    DrawEllipse(x, y + 7, 13, 8, C(ffe3a7));
    for (int i = -2; i <= 2; i++)
        DrawCircle(x + i * 4.42f, y - 11 + abs(i), 1.22f, C(c55b37));
    DrawEllipse(x, y + 4, 5.5f, 3.5f, C(ff8461));
}
static void octopus(float x, float y, float t) {
    for (int j = 0; j < 8; j++) {
        float s = (j - 3.5f) / 3.5f;
        Vector2 prev = V(x + s * 10, y + 4);
        for (int k = 1; k <= 6; k++) {
            float f = k / 6.f;
            Vector2 p = V(prev.x + s * 1.91f + 1.65f * cosf(4 * f + t * 5 + j * .79f),
                          y + 4 + f * (16 - s * s * 9) + 4 * sinf(j + t * 6 + f * 5));
            stroke(prev, p, 8 - 4 * f, INK);
            stroke(prev, p, 6 - 4 * f, ColorLerp(C(6450cc), C(f588bb), f));
            if (k % 2)
                DrawCircleV(Vector2Add(p, V(0, 1)), 1, C(ffbcbc));
            prev = p;
        }
    }
    bead(V(x, y - 4), 16.5f, wcColor(3));
    DrawEllipse(x, y + 3, 15, 6, C(8982dc));
    for (int j = 0; j < 3; j++)
        DrawCircle(x + 7 + j * 2, y - 14 + j * 3, 1.13f, C(ddd9ff));
}
static void reefPortrait(int i, float x, float y, float t) {
    Diver d = divers[i];
    float swim = sinf(i + t * 8);
    if (!i)
        axolotl(x, y, swim);
    if (i == 1)
        crab(x, y, swim);
    if (i == 2)
        puffer(x, y, swim);
    if (i == 3)
        octopus(x, y, t);
    float eyeY = y - (i == 1 ? 10 : 3);
    for (int s = -1; s <= 1; s += 2) {
        Vector2 p = V(x + s * (i == 1 ? 8 : 7), eyeY);
        if (d.stun) {
            for (int k = -1; k <= 1; k += 2)
                stroke(Vector2Add(p, V(-3, 3 * k)), Vector2Add(p, V(3, -3 * k)), 2.4f, INK);
        } else if (fmodf(t + i * 1.37f, 3.69f) < .112f)
            stroke(Vector2Add(p, V(-3, 0)), Vector2Add(p, V(3, 0)), 2, INK);
        else {
            DrawCircleV(p, 5.32f, INK);
            DrawCircleV(p, 4.46f, MILK);
            p = Vector2Add(p, Vector2ClampValue(d.v, 0, 1.4f));
            DrawCircleV(p, 3.1f, C(172448));
            DrawCircleV(Vector2Add(p, V(-.8f, -1.3f)), 1.24f, WHITE);
        }
        DrawEllipse(x + s * 10, y + 3.1f, 2.6f, 1.39f, i == 1 ? C(ffbe70) : C(ff7e95));
    }
    if (i == 2)
        DrawEllipse(x, y + 4, 2.7f, 1.66f, INK);
    else {
        float m = y + (i == 1 ? 0 : 3);
        stroke(V(x - 3, m), V(x, m + 1.5f), 1.57f, INK);
        stroke(V(x, m + 1.5f), V(x + 3, m), 1.57f, INK);
    }
}
static void raider(int i, float t) {
    Diver d = divers[i];
    float x = d.p.x, y = d.p.y + 1.3f * sinf(i + t * 4);
    Color c = wcColor(i);
    glow(x, y, 43, c);
    if (d.dash > 69 || d.parry) {
        DrawCircleGradient(V(x, y), 31, BLANK, Fade(c, .34f));
        DrawRing(V(x, y), 29, 30, 0, 360, 38, d.parry ? SUN : MILK);
    }
    reefPortrait(i, x, y, t);
    if (hideHud())
        return;
    DrawCircle(x - 15, y + 15, 8.2f, INK);
    text(TextFormat("%d", i + 1), x - 15, y + 8, 13, c);
    if ((d.parry || d.raidTime) && carrier != i) {
        float h = y < 112 ? y + 35 : y - 49;
        pill(x - 31, h, 62, 17, INK);
        text(d.parry       ? "PARRY"
             : d.raidCount ? TextFormat("STOLE %d", d.raidCount)
                           : "CROWN",
             x, h + 1, 11, SUN);
    }
    if (d.cargo) {
        float h = y < 87 ? y + 28 : y - 25;
        pill(x - 4 * d.cargo - 2, h - 5, 8 * d.cargo + 4, 10, INK);
        for (int j = 0; j < d.cargo; j++)
            DrawCircle(x + 8 * j - (d.cargo - 1) * 4, h, 3.1f, j < d.stolen ? ROSE : SUN);
    }
}
