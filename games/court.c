#define NAME "COMET COURT"
#define RULE "Drop the comet on their half. First to seven."
#define KEYS "LEFT / RIGHT   run       A   jump       B   power dash"
#define PROMPT "A    VS CPU          START    TWO PLAYERS"
#include "arcade.h"
typedef struct {
    Vector2 p, v;
    int points, cool;
} Runner;
static Runner side[2];
static Vector2 ball, v, trail[18];
static int last, wait, rally;
static bool duo;
static void serve(int i) {
    for (int j = 0; j < 2; j++) {
        side[j].p = V(183 + 434 * j, 358);
        side[j].v = V(0, 0);
        side[j].cool = 0;
    }
    ball = V(side[i].p.x, 119);
    for (int k = 0; k < 18; k++)
        trail[k] = ball;
    v = V(i ? -1 : 1, 0);
    last = i;
    rally = 0;
    wait = 49;
}
static void reset(void) {
    duo = pressed(START, KEY_ENTER);
    score = 0;
    side[0].points = side[1].points = 0;
    serve(0);
}
static void run(int i) {
    Runner *r = side + i;
    bool jump, dash;
    float dir;
    if (!i) {
        dir = axis(0);
        jump = pressed(A, KEY_SPACE);
        dash = pressed(B, KEY_X);
    } else if (duo) {
        dir = (IsGamepadButtonDown(1, R) || IsKeyDown(KEY_D)) -
              (IsGamepadButtonDown(1, L) || IsKeyDown(KEY_A));
        if (!dir)
            dir = GetGamepadAxisMovement(1, 0);
        jump = IsGamepadButtonPressed(1, A) || IsKeyPressed(KEY_W);
        dash = IsGamepadButtonPressed(1, B) || IsKeyPressed(KEY_S);
    } else {
        float target = ball.x > 392 ? ball.x + v.x * 6 + 14 : 590;
        dir = Clamp((target - r->p.x) * .09f, -1, 1);
        jump = ball.x > 410 && fabsf(ball.x - r->p.x) < 70 && ball.y > 168 && v.y > 1;
        dash = ball.x > 485 && fabsf(target - r->p.x) > 105 && ball.y > 190;
    }
    if (r->cool)
        r->cool--;
    if (jump && r->p.y >= 358) {
        r->v.y = -11;
        ping(2);
    }
    if (dash && !r->cool) {
        r->v.x = (dir ? copysignf(1, dir) : i ? -1 : 1) * 12;
        r->cool = 72;
        spray(r->p, i ? ROSE : SEA, 15);
        ping(6);
    }
    if (r->cool < 62)
        r->v.x = Lerp(r->v.x, dir * 5, .33f);
    r->v.y += .42f;
    r->p = Vector2Add(r->p, r->v);
    r->p.x = Clamp(r->p.x, i ? 433 : 29, i ? 771 : 367);
    if (r->p.y >= 358) {
        r->p.y = 358;
        r->v.y = 0;
    }
}
static void step(void) {
    if (wait) {
        wait--;
        return;
    }
    run(0);
    run(1);
    for (int i = 17; i > 0; i--)
        trail[i] = trail[i - 1];
    trail[0] = ball;
    v.y += .219f;
    ball = Vector2Add(ball, v);
    if (ball.x < 16 || ball.x > 784) {
        ball.x = Clamp(ball.x, 16, 784);
        v.x = -v.x;
        ping(1);
    }
    if (ball.y < 59) {
        v.y = fabsf(v.y);
        ball.y = 59;
    }
    // Resolve the rounded top separately so a glancing hit can cross the net.
    Vector2 gap = Vector2Subtract(ball, V(400, 266));
    if (Vector2Length(gap) < 22) {
        Vector2 n = Vector2Normalize(gap);
        ball = Vector2Add(V(400, 266), Vector2Scale(n, 22));
        if (Vector2DotProduct(v, n) < 0)
            v = Vector2Reflect(v, n);
        if (fabsf(v.x) < 1)
            v.x = last ? -2 : 2;
    } else if (ball.y > 266 && fabsf(gap.x) < 22) {
        ball.x = gap.x < 0 ? 378 : 422;
        v.x = gap.x < 0 ? -fabsf(v.x) : fabsf(v.x);
        ping(1);
    }
    for (int i = 0; i < 2; i++) {
        Runner r = side[i];
        if (Vector2Distance(ball, r.p) > 43)
            continue;
        bool smash = r.cool >= 62;
        float offset = (ball.x - r.p.x) / 43;
        ball.y = r.p.y - 44;
        v.x = Clamp(offset * 5.4f + r.v.x * .38f + (i ? -3.1f : 3.1f), -10, 10);
        v.y = smash ? -6.8f : -9.45f + .08f * r.v.y;
        if (fabsf(v.x) < 2)
            v.x = i ? -3 : 3;
        last = i;
        rally++;
        ping(4 + rally % 8);
        spray(ball, i ? ROSE : SEA, 22);
    }
    if (ball.y > 369) {
        int goal = ball.x < 400;
        side[goal].points++;
        if (!goal)
            score += 100 + rally * 10;
        spray(ball, SUN, 53);
        ping(11);
        if (side[goal].points == 7)
            finish(goal ? (duo ? "PINK WINS" : "CPU WINS") : "MINT WINS");
        else
            serve(goal);
    }
}
static void render(void) {
    DrawRectangleGradientV(0, 0, 800, 450, C(111033), C(862378));
    float t = GetTime();
    for (int i = 0; i < 135; i++)
        DrawCircle(i * 97 % 800, i * 1559 % 375, 1 + .7f * sinf(t * 3 + i), Fade(MILK, .6f));
    glow(420, 184, 192, ROSE);
    for (int i = 0; i < 17; i++) {
        float y = i * 10 - 80, w = sqrtf(88 * 88 - y * y);
        DrawRectangle(420 - w, 185 + y, 2 * w, 10 - i * .38f, ColorLerp(SUN, ROSE, i / 16.f));
    }
    for (int i = 0; i < 42; i++) {
        int h = 41 + (i * 139) % 109;
        DrawRectangle(i * 20, 385 - h, 19, h, C(241947));
        for (int j = 0; j < h - 10; j += 10)
            DrawRectangle(i * 20 + 4, 393 - h + j, 11, 3, (i + j) % 3 ? C(513170) : C(b0398c));
    }
    DrawRectangle(0, 385, 800, 65, INK);
    for (int i = 0; i <= 20; i++)
        line(V(i * 40, 385), V(i * 60 - 200, 450), 1, C(613971));
    for (int i = 0; i < 4; i++)
        DrawRectangle(0, 385 + i * i * 7, 800, 1, C(613971));
    pill(394, 265, 12, 124, MILK);
    glow(400, 265, 25, MILK);
    for (int i = 0; i < 2; i++) {
        Runner r = side[i];
        Color c = i ? ROSE : SEA;
        int f = i ? -1 : 1;
        int x = r.p.x, y = r.p.y;
        DrawRectangle(i * 400, 382, 400, 5, c);
        DrawEllipse(x, 388, 32, 5, Fade(BLACK, .5f));
        for (int j = -1; j <= 1; j += 2) {
            DrawEllipse(x + j * 14, y + 19 + j * 3 * sinf(tick * .35f) * r.v.x * .14f, 11, 7, c);
            DrawCircle(x + j * 26, y + 3, 8, MILK);
        }
        glow(x, y, 56, c);
        DrawCircle(x, y, 27, INK);
        DrawCircle(x, y, 24, c);
        pill(x - 18 + 4 * f, y - 13, 36, 23, INK);
        for (int j = -1; j <= 1; j += 2)
            pill(x + 6 * f + j * 8 - 2, y - 8, 5, 12, MILK);
        if (r.cool >= 62)
            DrawCircleLines(x, y, 35, SUN);
        pill(100 + 400 * i, 413, 200, 10, INK);
        if (r.cool < 72)
            pill(100 + 400 * i, 413, 200 * (72 - r.cool) / 72, 10, c);
        text(TextFormat("%s     %02d", i ? (duo ? "PINK" : "CPU") : "MINT", r.points), 146 + 508 * i,
             15, 25, c);
    }
    for (int i = 17; i >= 0; i--)
        DrawCircleV(trail[i], 15 - i * .82f, Fade(last ? ROSE : SEA, 1 - i / 18.f));
    glow(ball.x, ball.y, 43, SUN);
    DrawCircleV(ball, 16, SUN);
    DrawCircleV(ball, 12, MILK);
    text(wait ? "SERVE" : TextFormat("RALLY   %02d", rally), 400, 16, 21, MILK);
}
