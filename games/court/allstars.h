// Local coordinates keep the squash, head tilt and weight transfer independent
// of the collision disc. Both teams face the net.
static void ear(Vector2 a, Vector2 b, Vector2 c, Color col) {
    DrawTriangle(a, b, c, col);
    DrawTriangle(c, b, a, col);
}
static int struckAt, hitter, drive;
static Vector2 strikePoint;
static const char *playCall;
static void returned(int id, Vector2 p, bool powered, float aim, bool tag) {
    struckAt = tick;
    hitter = id;
    strikePoint = p;
    drive = powered ? 32 : 0;
    playCall = tag         ? "TEAM SPIKE"
               : powered   ? "POWER SHOT"
               : aim < -.5 ? "LOB"
               : aim > .5  ? "DROP"
                           : "";
}
static void athlete(int id, Vector2 p, Vector2 velocity, Vector2 orb, bool flash, bool doubles,
                    Color col, bool portrait, float t) {
    int f = id % 2 ? -1 : 1;
    float s = doubles ? .92f : 1.f;
    float lift = portrait ? 0 : Clamp((358 - p.y) * .045f, 0, 1);
    float speed = Clamp(velocity.x * f * .19f, -1, 1);
    float step = sinf(.34f * t + id) * speed;
    float hit = !portrait && hitter == id ? Clamp(1 - (tick - struckAt) / 14.f, 0, 1) : 0;
    float stretch = Clamp(1 - Vector2Distance(p, orb) / 120, 0, 1);
    float bob = 1.14f * sinf(t * .104f + id) + fabsf(step) * 2.1f;
    Color dark = C(170e30), cream = C(fff0cb),
          fur = id == 0   ? C(ff8838)
                : id == 1 ? C(ff6486)
                : id == 2 ? C(f6e5cb)
                          : C(9387b9);
    Color shadow = id == 0 ? C(a8342e) : id == 1 ? C(d93557) : id == 2 ? C(cd827d) : C(483a78);
    Vector2 torso = V(p.x, p.y + bob);
#define T(a, b) V(torso.x + f * (a) * s, torso.y + (b) * s)
    if (!portrait)
        DrawEllipse(p.x, 385, 29 - 9 * lift, 4, Fade(BLACK, .78f));
    if (flash || hit > .35) {
        for (int i = 0; i < 3; i++)
            line(T(-7, -12 + 10 * i), T(-47 - i * 6, -8 + 9 * i), 3 - i * .7, Fade(col, .63f));
        DrawRing(p, 27, 30, t * 6, t * 6 + 178, 26, Fade(SUN, .88));
    }
    // The fox's white brush and raccoon's striped tail spring after a turn.
    Vector2 root = T(-8, 9);
    for (int j = 1; j <= 11; j++) {
        float u = j / 11.f;
        Vector2 q = T(-8 - (id == 2 ? 10 : 23) * u,
                      9 + 5 * sinf(u * PI) - u * u * (18 + 7 * sinf(.16 * t + id) + 8 * lift));
        float radius = id == 0 ? 4 + 5 * sinf(PI * u) : id == 1 ? 4 : 6;
        DrawCircleV(q, radius + 1.5, dark);
        Color brush = id == 3 ? (j % 5 < 2 ? shadow : cream) : j > 8 ? cream : fur;
        line(q, root, radius * 2, brush);
        DrawCircleV(root, radius, brush);
        root = q;
        if (id == 2 && j == 4)
            break;
    }
    for (int j = -1; j <= 1; j += 2) {
        float sx = j * (7 + lift * 6) + step * j * 8;
        float sy = 20 - fmaxf(0, step * j * 8) - lift * (j == 1 ? 2 : 10) - bob;
        line(T(j * 5, 7), T(sx, sy), 10, dark);
        line(T(j * 5, 7), T(sx, sy), 5, shadow);
        Vector2 shoe = T(sx + 2, sy);
        DrawEllipse(shoe.x, shoe.y, 10 * s, 6 * s, dark);
        DrawEllipse(shoe.x, shoe.y - 1, 8 * s, 4 * s, col);
        line(T(sx - 5, sy + 3), T(sx + 10, sy + 3), 2, cream);
    }
    Vector2 back = T(-19, 3 + step * 5 - lift * 8 - 7 * hit);
    line(T(-7, 0), back, 10, dark);
    line(T(-7, 0), back, 6, fur);
    DrawCircleV(back, 6, dark);
    DrawCircleV(back, 4, col);
    DrawEllipse(p.x, p.y + 5, 14 * s, 12 * s, dark);
    DrawEllipse(p.x, p.y + 5, 12 * s, 10 * s, col);
    line(T(-9, 10), T(11, 6), 3, cream);
    Vector2 head = T(speed * 3 + hit * 4, -10 - lift * 2);
#define H(a, b) V(head.x + f * (a) * s, head.y + (b) * s)
    for (int j = -1; j <= 1; j += 2) {
        float tip = j * (id == 0 ? 19 : id == 1 ? 15 : 10) - (id == 2 ? 9 : 2) * speed - 3 * lift;
        float high = (id == 2 ? 34 : id == 1 ? 24 : 21) + 1.6 * sinf(t * .19 + j);
        if (id == 3) {
            DrawCircleV(H(j * 12, -10), 8, dark);
            DrawCircleV(H(j * 12, -10), 5, shadow);
        } else if (id == 2) {
            line(H(j * 7, -7), H(tip, -high), 11, dark);
            line(H(j * 7, -7), H(tip, -high), 8, fur);
            line(H(j * 7, -7), H(tip, -high + 3), 4, ROSE);
            DrawCircleV(H(tip, -high), 4, fur);
        } else {
            ear(H(j * 21, 2), H(tip, -high - 2), H(j, -8), dark);
            ear(H(j * 18, -1), H(tip, -high + 2), H(j * 4, -8), fur);
            ear(H(j * 16, -5), H(tip, -high + 7), H(j * 9, -8), shadow);
        }
    }
    DrawEllipse(head.x, head.y, 19 * s, 15 * s, dark);
    DrawEllipse(head.x, head.y, 17 * s, 13 * s, fur);
    for (int j = -1; j <= 1; j += 2) {
        if (id < 2)
            ear(H(j * 11, -5), H(j * 22, 4), H(j * 6, 11), fur);
        Vector2 cheek = H(2 + j * 7, 6);
        DrawEllipse(cheek.x, cheek.y, 9 * s, 6 * s, cream);
        Vector2 eye = H(3 + j * 7, 0);
        if (id == 3)
            DrawEllipse(eye.x, eye.y, 8, 6, dark);
        DrawCircleV(eye, 4, dark);
        DrawCircleV(V(eye.x + Clamp((orb.x - eye.x) * .006, -1, 1), eye.y - 1.1), 1.64, WHITE);
        if (id == 1) {
            line(H(j * 15, 2), H(j * 12, 5), 2, shadow);
            line(H(j * 17, 1), H(j * 23, 0), 1.5, cream);
            line(H(j * 16, 4), H(j * 21, 6), 1.5, cream);
            ear(H(j * 13, -19), H(j * 18, -20), H(j * 17, -27), dark);
        }
    }
    DrawCircleV(H(4, 5), 2.44, dark);
    line(H(-15, -6), H(14, -8), 5, col);
    line(H(-14, -7), H(11, -9), 1.3, cream);
    if (id == 1 || id == 2)
        ear(H(-18, -8), H(-24, -14), H(-27, -4), col);
    Vector2 fist = T(18 + hit * 6 - stretch * 5, 4 - 8 * lift - 16 * stretch - 12 * hit - step * 4);
    line(T(8, 5), fist, 10, dark);
    line(T(8, 5), fist, 6, fur);
    DrawCircleV(fist, 7, dark);
    DrawCircleV(fist, 5, flash ? SUN : col);
    line(V(fist.x - 2, fist.y - 2), V(fist.x + 2, fist.y - 2), 1.7, WHITE);
    if (doubles) {
        pill(p.x - 10, p.y - 50, 20, 16, dark);
        text(TextFormat("%d", id + 1), p.x, p.y - 50, 14, col);
    }
#undef T
#undef H
}
static void courtPortrait(int i, float x, float y, float t) {
    athlete(i, V(x, y + (i == 2 ? 3 : 0)), V(0, 0), V(x + 158 * cosf(t * 1.88), y - 80), false,
            false, wcColor(i), true, t * 60);
}
static void champion(int id, Vector2 p, Vector2 velocity, Vector2 orb, bool flash, bool doubles,
                     Color col) {
    athlete(id, p, velocity, orb, flash, doubles, col, false, mode == TITLE ? age : tick);
}
static void courtFX(Vector2 ball, Vector2 velocity, int player, int pause, int contacts) {
    int life = tick - struckAt;
    if (life >= 0 && life < 22 && hitter >= 0) {
        Color c = matchMode ? wcColor(hitter) : hitter ? ROSE : SEA;
        float f = life / 22.f;
        float r = 16 + sqrtf(f) * (drive ? 67 : 38);
        DrawRing(strikePoint, r, r + 4 * (1 - f), 0, 360, 48, Fade(c, .82f * (1 - f)));
        for (int i = 0; i < 13; i++) {
            float a = i * 2.4 + tick * .01;
            Vector2 d = V(cosf(a), sinf(a));
            float radius = r * (1 + .32f * sinf(i * 31.f));
            line(Vector2Add(strikePoint, Vector2Scale(d, radius)),
                 Vector2Add(strikePoint, Vector2Scale(d, radius + 11 * (1 - f))), 2,
                 Fade(MILK, 1 - f));
        }
    }
    if (hideHud())
        return;
    if (life < 34 && life >= 0 && hitter >= 0 && playCall && playCall[0]) {
        pill(332, 51, 136, 24, Fade(INK, .85f));
        text(playCall, 400, 55, 15, SUN);
    }
    if (!pause && difficulty == EASY && velocity.y > 0) {
        // Follow the descending ball as far as the floor, unless the net
        // interrupts the path. Ignore any future player returns.
        Vector2 p = ball, v = velocity;
        float g = matchMode ? .227f + fminf(.19f, .013f * contacts) : gravity(contacts);
        float margin = matchMode ? 14 : 16;
        for (int j = 0; j < 65; j++) {
            v.y += g;
            p = Vector2Add(p, v);
            if (p.x < margin || p.x > 800 - margin) {
                p.x = Clamp(p.x, margin, 800 - margin);
                v.x = -v.x;
            }
            if (fabsf(p.x - 400) < 22 && p.y > 244)
                break;
            if (p.y >= (matchMode ? 371 : 370)) {
                DrawEllipse(p.x, 379, 26, 4, Fade(SUN, .69f));
                line(V(p.x - 7, 371), V(p.x, 376), 2, MILK);
                line(V(p.x + 7, 371), V(p.x, 376), 2, MILK);
                break;
            }
        }
    }
    if (pause) {
        float x = ball.x;
        float y = ball.y + 39;
        pill(x - 54, y - 3, 108, 24, Fade(INK, .91f));
        text("GET READY", x, y, 15, player ? ROSE : SEA);
    }
}
