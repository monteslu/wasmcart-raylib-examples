#define NAME "SUNSKIP"
#define RULE "Thread 36 rings. Chain hits to repair your glider."
#define KEYS "D-PAD   steer      A   boost      B   air brake"
#define PROMPT "A    LAUNCH"
#include "arcade.h"
#define P(x, y, z) ((Vector3){x, y, z})
static float path, x, y, roll, climb, fuel;
static int gate, combo, hull, flash, dash;
static Vector3 ring(int i) {
    return P(9 * sinf(i * .82f) + 4 * sinf(i * .31f), 6 + 3.4f * sinf(i * 1.37f), -34 - 26 * i);
}
static void reset(void) {
    path = x = roll = climb = 0;
    y = 6;
    fuel = 100;
    gate = combo = flash = dash = score = 0;
    hull = 5;
}
static void step(void) {
    if (flash)
        flash--;
    if (dash)
        dash--;
    if (!dash && pressed(A, KEY_SPACE) && fuel >= 24) {
        fuel -= 24;
        dash = 31;
        ping(5);
    }
    bool brake = down(B, KEY_X) && fuel > 0 && !dash;
    fuel = Clamp(fuel + (brake ? -.45f : .075f), 0, 100);
    float speed = (.28f + gate * .004f) * (dash ? 1.85f : brake ? .52f : 1);
    path += speed;
    roll = Lerp(roll, axis(0), .19f);
    climb = Lerp(climb, -axis(1), .2f);
    x = Clamp(x + .247f * roll, -16, 16);
    y = Clamp(y + .185f * climb, 1.25f, 12.8f);
    Vector3 r = ring(gate);
    if (path >= -r.z) {
        float d = hypotf(x - r.x, y - r.y);
        if (d <= 3.55f) {
            combo++;
            score += (d < 1 ? 180 : 100) * fminf(combo, 5) * (dash ? 2 : 1);
            if (combo % 5 == 0 && hull < 5)
                hull++;
            fuel = fminf(100, fuel + 15);
            flash = 28;
            ping(4 + combo % 8);
            spray(V(400, 255), SUN, 42);
        } else {
            hull--;
            combo = 0;
            flash = 32;
            ping(0);
            spray(V(400, 255), ROSE, 28);
            if (!hull) {
                finish("DITCHED");
                return;
            }
        }
        if (++gate == 36) {
            score += 500 * hull;
            finish("LANDFALL");
        }
    }
}
static void island(float cx, float z, float s, int i) {
    float h = (i % 5 + 1) * 1.2f;
    DrawCylinderEx(P(cx, -2, z), P(cx, h, z), s * .45f, s, 7, C(97516a));
    DrawCylinderEx(P(cx, h, z), P(cx, h + 1, z), s, s * .88f, 7, C(ffb55d));
    DrawCylinderEx(P(cx, h + 1, z), P(cx, h + 1.5f, z), s * .88f, s * .81f, 7, C(68c692));
    for (int j = 0; j < 3; j++) {
        float a = cx + s * .45f * cosf(j * 2), b = z + s * .45f * sinf(j * 2), top = h + 4 + j * 1.5f;
        DrawCylinderEx(P(a, h + 1, b), P(a, top, b), .3f, .16f, 5, C(5a4763));
        DrawCylinderEx(P(a, h + 2, b), P(a, top + 2, b), 1.6f, 0, 6, j == 0 ? C(1e737a) : C(329c83));
    }
}
static void render(void) {
    DrawRectangleGradientV(0, 0, 800, 250, C(504889), C(ffac85));
    DrawRectangle(0, 245, 800, 205, C(259fb2));
    glow(566, 123, 154, SUN);
    DrawCircle(566, 123, 53, C(fff2b0));
    for (int i = 0; i < 24; i++) {
        int cx = (i * 223) % 920 - 53, cy = 75 + i * 83 % 111;
        DrawEllipse(cx, cy, 25 + i % 7 * 11, 3 + i % 6, Fade(MILK, .45f));
    }
    Camera3D cam = {P(x, y + 2, 10 - path), P(x, y - .7f, -14 - path), P(0, 1, 0), dash ? 67 : 58,
                    CAMERA_PERSPECTIVE};
    BeginMode3D(cam);
    DrawPlane(P(0, 0, -path - 100), (Vector2){800, 300}, C(2da7b6));
    for (int j = 0; j < 120; j++) {
        int i = j + (int)(path / 3) * 3;
        DrawCube(P(i * 31 % 65 - 32, .01f, -(i / 3) * 3), 1 + i % 5, .02f, .18f,
                 i % 4 ? C(49bec2) : C(a3e1d2));
    }
    for (int j = 0; j < 25; j++) {
        int i = (int)(path / 14) + j;
        island((i % 2 ? 1 : -1) * (22 + i * 13 % 21), -14 * i, 4 + i % 5, i);
    }
    for (int i = gate; i < gate + 7 && i < 36; i++) {
        Vector3 r = ring(i);
        for (int j = 0; j < 24; j++) {
            float a = j * PI / 12, b = (j + 1) * PI / 12;
            Vector3 p = P(r.x + 3.65f * cosf(a), r.y + 3.65f * sinf(a), r.z);
            Vector3 q = P(r.x + 3.65f * cosf(b), r.y + 3.65f * sinf(b), r.z);
            DrawCylinderEx(p, q, .235f, .235f, 6, j % 6 < 2 ? MILK : i == gate ? C(ff6237) : C(364574));
        }
        DrawCube(P(r.x, .04f, r.z), 7, .08f, .4f, SUN);
    }
    Vector3 nose = P(x, y + .65f * climb, -path - 1.8f), tail = P(x, y, -path + .6f);
    for (int i = -1; i <= 1; i += 2) {
        Vector3 tip = P(x + i * 2.35f, y - .72f * i * roll, -path + .93f);
        Vector3 mid = Vector3Lerp(nose, tip, .7f);
        DrawTriangle3D(nose, mid, tail, MILK);
        DrawTriangle3D(nose, tail, mid, MILK);
        DrawTriangle3D(tail, mid, tip, ROSE);
        DrawTriangle3D(tail, tip, mid, ROSE);
        DrawCylinderEx(tip, P(tip.x - roll * .4f, tip.y, tip.z + (dash ? 4 : 1.2f)), .06f, .01f, 5,
                       dash ? SUN : MILK);
    }
    DrawCylinderEx(tail, nose, .32f, .05f, 7, C(ef4f34));
    DrawSphereEx(P(x, y + .17f, -path - .26f), .24f, 5, 8, INK);
    EndMode3D();
    Vector3 target = ring(gate);
    float dx = target.x - x, dy = target.y - y;
    Vector2 p = GetWorldToScreen(target, cam);
    if (gate < 36) {
        p.x = Clamp(p.x, 35, 765);
        p.y = Clamp(p.y, 70, 374);
        DrawCircleLinesV(p, 13, INK);
        DrawCircleLinesV(p, 12, MILK);
        DrawCircleV(p, 4, hypotf(dx, dy) < 3.55f ? SEA : ROSE);
    }
    pill(15, 13, 770, 42, Fade(INK, .87f));
    text(TextFormat("GATE  %02d/36", gate), 105, 22, 20, MILK);
    text(TextFormat("CHAIN  %02d", combo), 295, 22, 20, SUN);
    text(TextFormat("%07d", score), 510, 22, 20, SEA);
    for (int i = 0; i < 5; i++)
        star(651 + i * 25, 34, 9, i < hull ? ROSE : GRAY);
    pill(289, 406, 222, 24, INK);
    if (fuel > 1)
        pill(295, 412, 2.1f * fuel, 12, SUN);
    if (flash)
        text(combo ? "CLEAR" : "MISS", 400, 89, 31, INK);
}
