#define TIP matchMode ? "Set up a teammate for a smash." : "Starfall drops your shot across the net. Recharge in three hits."
#define PARTY
#define MODE_PICKER
#define SOLO_LABEL "SINGLES"
#define MATCH_LABEL "DOUBLES"
#define MATCH_RULE "P1 + P3 play P2 + P4. Set for a teammate, then smash. First to seven."
#define STYLE 3
#define COURT_GAME
#define NAME "COMET COURT"
#define RULE "First to seven. Up lobs, Down drops. Use Starfall over their half."
#define MOVE "Run"
#define PRIMARY "Jump"
#define SECONDARY (matchMode ? "Smash" : "Power dash")
#define PROMPT "Play CPU"
static void courtPortrait(int i, float x, float y, float t);
#include "arcade.h"
#include "skyline.h"

// Negative input lobs over the defense. A drop falls just beyond the net.
// Low contacts retain a high enough arc to clear it.
static Vector2 shot(Vector2 normal, float aim, int side, Vector2 at) {
    int sign = side ? -1 : 1;
    if (aim < -.5f)
        return V(sign * 4.45f, -11.9f);
    if (aim > .5f) {
        float dist = fabsf(at.x - 400);
        return V(sign * Clamp((dist + 80) / 58, 2.4f, 8), at.y < 230 ? -3.2f : -8.1f);
    }
    return normal;
}
static float gravity(int contacts) {
    if (difficulty == REMIX)
        return .18f + .048f * (contacts % 4);
    return .219f + fminf(.065f, contacts * .004f);
}
#include "court/allstars.h"
#include "court/doubles.h"
typedef struct {
    Vector2 p, v;
    int points, cool, jumpBuffer, dashBuffer;
    float aim;
} Runner;
static Runner side[2];
static Vector2 ball, v, trail[18];
static int last, wait, rally;
static bool duo;
#include "court/starfall.h"
static void serve(int i) {
    requestDive = falling = 0;
    hitter = -1;
    drive = 0;
    for (int j = 0; j < 2; j++) {
        side[j].p = V(183 + 434 * j, 358);
        side[j].v = V(0, 0);
        side[j].cool = side[j].jumpBuffer = side[j].dashBuffer = 0;
        side[j].aim = 0;
    }
    ball = V(side[i].p.x, 119);
    // A stationary beginner gets a legal return on the opening drop.
    float opening = difficulty == EASY ? .54f : difficulty == ARCADE ? .68f : 1;
    // Alternate short and deep serves. Preserve the forgiving first drop.
    int point = side[0].points + side[1].points;
    if (point) {
        float phase = point * 2.4f + i * .87f;
        ball.y += 27 * sinf(phase);
        opening *= 1 + (difficulty == EASY ? .21f : .58f) * cosf(phase);
    }
    v = V(i ? -opening : opening, 0);
    for (int k = 0; k < 18; k++)
        trail[k] = ball;
    last = i;
    rally = 0;
    wait = 49;
}
static void reset(void) {
    if (matchMode) {
        doubles_reset();
        return;
    }
    if (mode != PLAY)
        duo = false;
    else if (!replaying)
        duo = pressed(START, KEY_ENTER);
    score = 0;
    side[0].points = side[1].points = 0;
    charge[0] = charge[1] = STARS;
    serve(0);
}
static void run(int i) {
    Runner *r = side + i;
    bool jump, dash;
    float dir;
    if (!i) {
        r->aim = axis(1);
        dir = axis(0);
        jump = pressed(A, KEY_SPACE);
        dash = pressed(B, KEY_X);
    } else if (duo) {
        r->aim = IsGamepadButtonDown(1, D)   ? 1
                 : IsGamepadButtonDown(1, U) ? -1
                                             : GetGamepadAxisMovement(1, 1);
        dir = (IsGamepadButtonDown(1, R) || IsKeyDown(KEY_D)) -
              (IsGamepadButtonDown(1, L) || IsKeyDown(KEY_A));
        if (!dir)
            dir = GetGamepadAxisMovement(1, 0);
        jump = IsGamepadButtonPressed(1, A) || IsKeyPressed(KEY_W);
        dash = IsGamepadButtonPressed(1, B) || IsKeyPressed(KEY_S);
    } else {
        float lead = difficulty == EXPERT ? 10 : 6;
        float target = ball.x > 392 ? ball.x + v.x * lead + 14 : 590;
        if (difficulty == EXPERT && !last && charge[0] == STARS && ball.x > 320)
            target = Clamp(ball.x + v.x * 2, 443, 762);
        if (difficulty == EASY)
            target += 42 * sinf(tick * .044f);
        r->aim = difficulty == EXPERT ? (side[0].p.x < 125 ? 1 : side[0].p.x > 285 ? -1 : 0) : 0;
        dir = Clamp((target - r->p.x) * .09f, -1, 1);
        jump = ball.x > 410 && fabsf(ball.x - r->p.x) < 70 && ball.y > 168 && v.y > 1;
        dash = difficulty != EASY && ball.x > 485 && fabsf(target - r->p.x) > 105 && ball.y > 190;
    }
    if (i && !duo)
        dir *= difficulty == EASY ? .61f : difficulty == EXPERT ? 1.17f : 1;
    if (!i || duo) {
        if (jump)
            r->jumpBuffer = 7;
        if (dash)
            r->dashBuffer = 6;
        jump = r->jumpBuffer > 0;
        dash = r->dashBuffer > 0;
        if (jump)
            r->jumpBuffer--;
        if (dash)
            r->dashBuffer--;
    }
    if (r->cool)
        r->cool--;
    if (jump && r->p.y >= 358) {
        r->v.y = -11;
        r->jumpBuffer = 0;
        ping(2);
    }
    if (dash && !r->cool) {
        r->v.x = (dir ? copysignf(1, dir) : i ? -1 : 1) * 12;
        r->cool = 72;
        r->dashBuffer = 0;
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
    if (matchMode) {
        doubles_step();
        return;
    }
    if (wait) {
        if (wait <= 8) {
            if (pressed(A, KEY_SPACE))
                side[0].jumpBuffer = 1;
            if (pressed(B, KEY_X))
                side[0].dashBuffer = 1;
            if (duo) {
                if (IsGamepadButtonPressed(1, A) || IsKeyPressed(KEY_W))
                    side[1].jumpBuffer = 1;
                if (IsGamepadButtonPressed(1, B) || IsKeyPressed(KEY_S))
                    side[1].dashBuffer = 1;
            }
        }
        wait--;
        return;
    }
    if (drive)
        drive--;
    run(0);
    run(1);
    starfall();
    for (int i = 17; i > 0; i--)
        trail[i] = trail[i - 1];
    trail[0] = ball;
    v.y += gravity(rally);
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
        // A rising jumper must not collect a second hit from the same swing.
        if ((rally && last == i && v.y < -1) || Vector2Distance(ball, r.p) > 43)
            continue;
        bool smash = r.cool >= 62;
        float offset = (ball.x - r.p.x) / 43;
        ball.y = r.p.y - 44;
        v.x = Clamp(offset * 5.4f + r.v.x * .38f + (i ? -3.1f : 3.1f), -10, 10);
        v.y = smash ? -6.8f : -9.45f + .08f * r.v.y;
        if (fabsf(v.x) < 2)
            v.x = i ? -3 : 3;
        if (!smash)
            v = shot(v, r.aim, i, ball);
        // Timing a dash at the moment of impact preserves a second
        // defensive option. A downward jumping strike clears the tape.
        bool perfect = smash && r.cool >= 69;
        if (perfect) {
            side[i].cool = 38;
            v.x = (i ? -1 : 1) * 10.45f;
            v.y = r.aim > .5f && ball.y < 224
                      ? Clamp((238 - ball.y) * 9 / fmaxf(36, fabsf(ball.x - 400)) -
                                  .01f * fabsf(ball.x - 400),
                              -4, 1.8f)
                      : -7.66f;
        }
        bool counter = falling && perfect;
        falling = requestDive = 0;
        if (counter)
            charge[i] = STARS;
        if (charge[i] < STARS)
            charge[i]++;
        last = i;
        rally++;
        returned(i, ball, smash, r.aim, false);
        if (perfect)
            playCall = counter ? "REVERSAL" : "QUICK STRIKE";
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
            finish(goal ? (duo ? "PINK WINS" : "CPU WINS") : "MINT WINS", duo || !goal);
        else
            serve(goal);
    }
}
static void render(void) {
    if (matchMode) {
        doubles_render();
        return;
    }
    emitter(0, ball, drive ? 1 : 0, 0, SUN);
    skyline(ball, v, rally, wait, drive, side[0].points, side[1].points, last);
    for (int i = 0; i < 2; i++) {
        Runner r = side[i];
        Color c = i ? ROSE : SEA;
        DrawRectangle(i * 400, 382, 400, 5, c);
        champion(i, r.p, r.v, ball, r.cool >= 62, false, c);
        pill(100 + 400 * i, 397, 200, 7, INK);
        if (r.cool < 72)
            pill(100 + 400 * i, 397, 200 * (72 - r.cool) / 72, 7, c);
        stars(i);
        text(TextFormat("%s     %02d", i ? (duo ? "PINK" : "CPU") : "MINT", r.points),
             146 + 508 * i, 15, 25, c);
    }
    plunge();
    cometTrail(trail, 18, falling ? SUN : last ? ROSE : SEA);
    comet(ball, v, 16, drive > 0);
    courtFX(ball, v, last, wait, rally);
    text(wait ? "SERVE" : TextFormat("RALLY   %02d", rally), 400, 16, 21, MILK);
}
