#pragma once
// The pilot number stays upright while the airframe banks into each turn.
static Vector2 hullPoint(Vector2 p, Vector2 nose, float x, float y) {
    return V(p.x + x * nose.y + y * nose.x, p.y - x * nose.x + y * nose.y);
}
static void plate(Vector2 a, Vector2 b, Vector2 c, Color tint) {
    DrawTriangle(a, b, c, tint);
    DrawTriangle(c, b, a, tint);
}
static void skimmer(int id, Node n, Color c, float t) {
    float z = altitude(n);
    Vector2 p = V(n.p.x, n.p.y - z);
    Vector2 nose = V(cosf(n.bearing), sinf(n.bearing));
    float speed = Vector2Length(n.v);
    bool rush = n.dash > 89;
    float flare = .5f + .5f * sinf(23 * t + id);
    DrawEllipse(n.p.x, n.p.y + 7, 21 - z * .16f, 12 - z * .12f, Fade(BLACK, .74f));
    if (z > 0) {
        DrawRing(n.p, 12, 13.4, 0, 360, 40, Fade(c, .72f));
        line(V(p.x, p.y + 8), n.p, 2, Fade(c, .45f));
    }
    if (n.wake) {
        float age = 1 - n.wake / 22.f;
        DrawRing(n.parry, 19 + age * 76, 21 + age * 76, 0, 360, 48, Fade(MILK, 1 - age));
        for (int j = 0; j < 13; j++) {
            float a = n.bearing + j * 2.4f;
            Vector2 dir = V(cosf(a), sinf(a));
            float d = (22 + age * (61 + 27 * sinf(8 * j)));
            line(Vector2Add(n.parry, Vector2Scale(dir, d)),
                 Vector2Add(n.parry, Vector2Scale(dir, d + 9)), 2, Fade(c, 1 - age));
        }
    }
    glow(p.x, p.y, 40, c);
    Color paint = ColorLerp(c, MILK, .28f), edge = ColorLerp(c, C(101327), .62f);
    Color steel = C(4c5578), carbon = C(090d20);
#define H(X, Y) hullPoint(p, nose, (X), (Y))
    for (int j = -1; j <= 1; j += 2) {
        float span = (float[]){18, 24, 22, 19}[id], sweep = (float[]){12, -14, -5, 16}[id];
        Vector2 jet = H(j * 13, -14),
                tail = H(j * 13, -22 - 1.3f * speed - 4 * flare - (rush ? 29 : 0));
        plate(H(j * 13 - 4, -12), tail, H(j * 13 + 4, -12), Fade(c, .77f));
        line(jet, Vector2Lerp(jet, tail, .69f), 2.7f, MILK);
        if (speed > 4)
            glow(tail.x, tail.y, 12, c);
        Vector2 wing = H(j * span, sweep);
        plate(H(0, 19), wing, H(0, -19), carbon);
        plate(H(j * 7, 13), wing, H(j * 6, -14), edge);
        plate(H(j * 6, 9), wing, H(j * 9, -5), c);
        line(H(j * 8, 12), wing, 1.5f, paint);
        if (id == 2 || id == 3) {
            Vector2 fin = H(j * (span + 1), -sweep - 3);
            plate(fin, H(j * 10, 10), H(j * 4, -14), steel);
            line(fin, H(j * 11, 1), 2, c);
        }
        line(H(j * 13, -14), H(j * 13, 7), 10, carbon);
        line(H(j * 13, -11), H(j * 13, 7), 6, steel);
        line(H(j * 13, -8), H(j * 13, 5), 3, c);
        line(H(j * 13, -4), H(j * 13, 6), 1.3f, WHITE);
        line(H(j * 10, -14), H(j * 16, -14), 2.1f, WHITE);
        plate(H(0, 23), H(j * 11, -15), H(0, -11), j > 0 ? paint : c);
        line(H(j * 9, 9), H(0, 21), 1.2f, WHITE);
        if (id == 1 || id == 3) {
            line(H(j * 13, 7), H(j * 12, 17), 3.5f, carbon);
            line(H(j * 12, 11), H(j * 12, 17), 1.8f, c);
        }
    }
    DrawCircleV(p, 13, carbon);
    DrawRing(p, 10.7f, 12.2f, 0, 360, 32, n.inv && tick % 14 < 7 ? WHITE : c);
    DrawRing(p, 8.3f, 9.2f, 205, 290, 12, Fade(paint, .58f));
    text(TextFormat("%d", id + 1), p.x, p.y - 10, 18, WHITE);
    if (n.inv > 66) {
        for (int i = 0; i < 3; i++)
            DrawRing(p, 28, 31, 120 * i + t * 100, 120 * i + 103 + t * 100, 21, SUN);
    } else if (rush || z > 0)
        DrawCircleLinesV(p, 26, MILK);
    if (n.inv > 38 && n.inv <= 66) {
        float k = (66 - n.inv) / 28.f;
        DrawRing(p, 23 + 33 * k, 27 + 33 * k, 0, 360, 48, Fade(c, 1 - k));
    }
    if (n.rebound) {
        int cy = p.y < 128 ? p.y + 45 : p.y - 46;
        pill(p.x - 41, cy - 11, 82, 22, INK);
        text("REVERSE", p.x, cy - 8, 14, c);
    }
#undef H
}
