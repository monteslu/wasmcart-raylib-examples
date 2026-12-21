#include "warden.h"
static void deckBox(float x, float y, float z, float w, float h, float d, Color c) {
    DrawCube(P(x, y, z), w, h, d, c);
}
#include "coilgun.h"
#include "conduits.h"
#include "induction.h"
static void gallery(float t) {
    gantries(t);
    induction(t);
    orbital(t);
    Color steel = C(59647a), bone = C(c3d1d6), black = C(16263a), ember = C(ff7531);
    deckBox(0, -.2, -22, 14, .4, 54, C(384453));
    deckBox(0, 6.4, -22, 14, .4, 54, black);
    deckBox(0, 3, 4.5, 14, 6.4, .3, steel);
    deckBox(0, 3, -47, 14, 6.4, .3, steel);
    for (int side = -1; side <= 1; side += 2) {
        deckBox(side * 7.2, 3, -22, .4, 6.4, 54, steel);
        for (int k = 0; k < 3; k++) {
            float z = -5 - 16 * k;
            if (fabsf(z - raid.p.z) > 24)
                continue;
            Color light = lit((side > 0) ^ (k == 1) ? ember : SEA);
            deckBox(side * 6.96, 2.8, z, .14, 3, 12, black);
            for (int j = 0; j < 3; j++) {
                float x = side * (5.33f + j * .46f), y = 5.73f - j * .23f;
                fuselage(P(x, y, z + 8), P(x, y, z - 8), .18, .18, j == k ? ember : steel);
            }
            deckBox(side * 4.5, 5.93, z, .41, .4, 13, bone);
            deckBox(side * 4.49, 5.7, z, .23, .082, 12, light);
            deckBox(side * 6.84, .53, z, .16, .09, 14, light);
            for (int j = 0; j < 5; j++) {
                float f = yardHash(91 * k + 18 * j + side + 3), b = z - 5 + j * 2.57f;
                float x = 6.76f * side;
                if (k == 0 && side > 0) {
                    deckBox(x, 2.73, b, .41, 3.52, 2.53, (Color){40, 88, 132, 104});
                    deckBox(x - side * .26, 2.73, b + 1.27, .19, 3.49, .11, bone);
                    deckBox(x - side * .25, 1.01, b, .23, .15, 2.63, bone);
                    deckBox(x - side * .25, 4.44, b, .23, .13, 2.63, black);
                } else if (k == 0) {
                    deckBox(x, 2.73, b, .41, 2.22, 1.94, steel);
                    deckBox(x - side * .23, 2.73, b, .14, 1.98, 1.69, black);
                    deckBox(x - side * .34, 3.47, b, .04, .08, .2 + f * 1.3, light);
                    for (int h = 0; h < 4; h++) {
                        float f2 = yardHash(j * 71 + side * 17 + h + 16);
                        deckBox(x - side * .34, 1.98 + .22 * h, b + f2 - .5, .05, .049,
                                .16 + .7 * f2, h == 2 ? light : bone);
                    }
                    if (j == 1 || j == 3)
                        deckBox(x - side * .48, .75, b, .79, 1.46, 1.96, steel);
                } else if (k == 1) {
                    fuselage(P(x, 0, b), P(x, 5, b), .61, .38, j == 2 ? ember : steel);
                    for (int s = 0; s < 4; s++) {
                        float y = s == 0 ? .3 : s == 1 ? 1 : s == 2 ? 3.8 : 4.5;
                        float r = .7 - .16 * y / 5;
                        fuselage(P(x, y, b), P(x, y + .17, b), r, r, black);
                    }
                    float head = 1.35 + 1.68 * f;
                    fuselage(P(x, 1.12, b), P(x, head, b), .62, .58, light);
                    fuselage(P(x, head, b), P(x, head + .18, b), .63, .62, black);
                    for (int h = 0; h < 4; h++) {
                        float a = .43f + h * PI * .5f + j * .4f;
                        float cx = x + .64 * cosf(a), cz = b + .64 * sinf(a);
                        fuselage(P(cx, .97, cz), P(cx, 3.99, cz), .054, .049, steel);
                    }
                    if (f > .51f)
                        deckBox(x - side * .55, 3.34, b, .22, .29, .58, ember);
                } else {
                    fuselage(P(x, 0, b), P(x - side * 1.79, 6, b - 2), .4, .25, bone);
                    fuselage(P(x - side * .4, 0, b), P(x - side * 2.19, 6, b - 2), .087, .092,
                             light);
                }
            }
        }
    }
    for (int k = 0; k < 2; k++) {
        float z = doors[k];
        bool locked = raid.deck <= k;
        bulkheadRim(k, z, locked);
        for (int side = -1; side <= 1; side += 2) {
            deckBox(side * 5, 3, z, 4.4, 6, .86, black);
            deckBox(side * 3.25, 2.4, z, .9, 5, 1.21, steel);
            deckBox(side * 2.79, 2.3, z, .12, 4.6, 1.29, lit(locked ? ROSE : SEA));
            if (locked || raid.opening[k]) {
                float shift = locked ? 0 : 3.14f * (1 - raid.opening[k] / 20.f);
                deckBox(side * (1.4 + shift), 2.3, z, 2.78, 4.6, .71, steel);
                deckBox(side * (1.4 + shift), 2.1, z, 2.76, .34, .8, ember);
                fuselage(P(side * (.24 + shift), k ? 4.25 : 2.86, z + .46),
                         P(side * (2.26 + shift), k ? 2.86 : 4.25, z + .46), .12, .12,
                         lit(locked ? ROSE : SEA));
            }
        }
        if (!k) {
            for (int j = 0; j < 3; j++) {
                deckBox(-4.31, 1.46 + j * .51, z + .59, 1.44, .31, .37, j == 1 ? ember : black);
                deckBox(4.82, .41 + j * .79, z + .59, 2.41, .29, .38, steel);
            }
        } else {
            for (int s = -1; s < 2; s += 2) {
                fuselage(P(s * 5.96, 0, z + .61), P(s * 4.76, 6, z + .61), .43, .29, ember);
                fuselage(P(s * 5.3, 0, z + .61), P(s * 4.1, 6, z + .61), .21, .14, bone);
            }
        }
        deckBox(0, 5.36, z, 8, 1.51, 1.4, steel);
        deckBox(0, 5.43, z + .76, 4.82, .38, .2, black);
        for (int j = 0; j <= k; j++)
            deckBox(j * .37 - .19 * k, 5.43, z + .881, .17, .28, .04, lit(MILK));
        deckBox(0, 4.8, z, 5.12, .13, 1.5, lit(locked ? ROSE : SEA));
    }
    Vector3 heart = emplacements[6];
    if (raid.p.z < -21)
        reactorField(heart, t);
    for (int j = 0; j < 8; j++) {
        float a = j * PI * .25 + t * .19;
        Vector3 p = add(heart, P(2.41 * cosf(a), 2.41 * sinf(a), -.3));
        Vector3 q = add(heart, P(2.41 * cosf(a + .63), 2.41 * sinf(a + .63), -.3));
        fuselage(p, q, .26, .26, black);
        fuselage(add(p, P(0, 0, .23)), add(q, P(0, 0, .23)), .052, .052,
                 lit(raid.deck == 3 ? ember : SEA));
    }
    for (int j = 0; j < 12; j++) {
        float a = j * PI / 6 + t * .36f;
        Vector3 p = add(heart, P(2.58 * cosf(a), 0, 2.58 * sinf(a)));
        fuselage(add(p, P(0, -1.6, 0)), add(p, P(0, -.96, 0)), .34, .23, steel);
        fuselage(add(p, P(0, 1.36, 0)), add(p, P(0, 4.7, 0)), .18, .34, bone);
        fuselage(add(p, P(0, 1.05, 0)), add(p, P(0, 1.65, 0)), .11, .18, lit(SEA));
    }
    fuselage(add(heart, P(0, -1.6, 0)), add(heart, P(0, 4.7, 0)), .58, .71, lit(MILK));
    DrawSphereEx(heart, 1.51 + raid.boom * .064f, 24, 32, (Color){255, 255, 255, 190});
    for (int i = 0; i < 6; i++)
        wardenModel(i, t);
}
static void vault(void) {
    Boarding *r = &raid;
    float t = r->clock / 60.f;
    float shake = .042f * r->flash / 18.f + .058f * Clamp((r->wound - 32) / 11.f, 0, 1);
    Vector3 eye = add(r->p, P(shake * cosf(47 * t),
                              .036 * sinf(r->walk) + .011 * cosf(t * 3) + shake * sinf(67 * t), 0));
    Camera3D cam = {eye, add(eye, r->forward), P(0, 1, 0), 69, CAMERA_PERSPECTIVE};
    static Shader sh;
    if (!sh.id)
        sh = LoadShader("alloy.vs", "deck.fs");
    Vector4 power = {t, r->fire * .13f, r->deck == 3, Clamp((r->boom - 42) * .03f, 0, 1)};
    SetShaderValue(sh, GetShaderLocation(sh, "gunSide"), &r->right, SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &eye, SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "power"), &power, SHADER_UNIFORM_VEC4);
    int index = 2 * (r->deck < 3 ? r->deck : 2);
    Vector3 qa = emplacements[index], qb = emplacements[index + 1];
    Vector3 lens[2];
    for (int k = 0; k < 2; k++) {
        Warden w = r->guardBot[index + k];
        Vector3 dir = unit(sub(r->p, w.p));
        float bob = .093f * sinf(t * 3 + index + k) - w.flash * .041f;
        lens[k] = add(add(w.p, P(0, bob, 0)), mul(dir, .63f));
    }
    SetShaderValue(sh, GetShaderLocation(sh, "irisA"), &lens[0], SHADER_UNIFORM_VEC3);
    SetShaderValue(sh, GetShaderLocation(sh, "irisB"), &lens[1], SHADER_UNIFORM_VEC3);
    Vector4 anchors = {qa.x, qa.z, qb.x, qb.z};
    Vector4 shock = {r->impact.x, r->impact.y, r->impact.z, fmaxf(r->fire / 6.f, r->flash / 10.f)};
    SetShaderValue(sh, GetShaderLocation(sh, "pulse"), &shock, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "legAnchors"), &anchors, SHADER_UNIFORM_VEC4);
    Vector4 beam = {r->strike.x, r->strike.z,
                    r->salvo ? .56f + .25f * sinf(t * 26) : r->blastAge / 12.f,
                    r->deck == 1 ? 1 : r->feedback / 32.f};
    SetShaderValue(sh, GetShaderLocation(sh, "beam"), &beam, SHADER_UNIFORM_VEC4);
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(sh);
    gallery(t);
    for (int j = 0; j < 32; j++) {
        Mote b = r->plasma[j];
        if (!b.life)
            continue;
        fuselage(b.p, sub(b.p, mul(b.v, 4)), .12, .02, lit(ROSE));
        DrawSphereEx(b.p, .109, 8, 12, lit(MILK));
    }
    for (int i = 0; i < 7; i++) {
        Warden w = r->guardBot[i];
        if (!w.blast)
            continue;
        float f = Clamp((53 - w.blast + r->boom) * .019f, 0, 1);
        if (f < 1)
            DrawSphereEx(w.p, .96 * sinf(f * PI), 12, 16, (Color){255, 97, 22, 169});
        for (int j = 0; j < 47; j++) {
            Vector3 d = P(yardHash(8 * j + i * 173) - .5, yardHash(41 * j + i * 73) - .29 - f * .46,
                          yardHash(7 * j + i * 51) - .5);
            Vector3 p = add(w.p, mul(d, f * 6));
            fuselage(p, add(p, mul(d, .59)), .048, .008, lit(j % 3 ? SUN : ROSE));
        }
    }
    if (r->flash && r->target >= 0)
        DrawSphereEx(r->impact, .88f * r->flash / 18.f, 12, 16, (Color){255, 97, 22, 169});
    coilgun(r, eye, t);
    if (r->fire && r->target >= 0) {
        Vector3 center =
            add(r->impact, mul(unit(sub(eye, r->impact)), r->target == 6 ? 1.55f : .92f));
        for (int i = 0; i < 21; i++) {
            float a = i * 2.39 + 4.1 * yardHash(r->clock / 7);
            float f = .66f + yardHash(i) * .66f;
            Vector3 v = add(mul(r->right, cosf(a) * f), P(0, sinf(a) * f, 0));
            Vector3 p = add(center, mul(v, (6 - r->fire) * .106));
            fuselage(p, add(p, mul(v, .24)), .018, .002, lit(i % 3 ? SUN : MILK));
        }
    }
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (r->fire)
        DrawCircleGradient(V(451, 277), 47, Fade(r->flash ? SUN : SEA, r->fire * .049f),
                           Fade(SEA, 0));
    if (r->guard) {
        DrawRectangleGradientH(0, 0, 104, 450, Fade(SEA, .27f), Fade(SEA, 0));
        DrawRectangleGradientH(696, 0, 104, 450, Fade(SEA, 0), Fade(SEA, .27f));
    }
    if (r->guard || r->wound > 30)
        DrawRectangleLinesEx((Rectangle){1, 1, 798, 448}, 6, r->guard ? SEA : ROSE);
    if (hideHud())
        return;
    // The next lock sits beyond the bulkhead. If facing away from it,
    // point back to the door first to avoid leading the player into a wall.
    if (!r->boom) {
        int lane = r->deck > 0 && r->p.z > doors[0] ? 0 : r->deck > 1 && r->p.z > doors[1] ? 1 : -1;
        int first = r->deck * 2;
        int last = first < 6 && lane < 0 ? first + 1 : first;
        for (int i = first; i <= last; i++) {
            if (!r->guardBot[i].hp && lane < 0)
                continue;
            Vector3 goal = lane >= 0 ? P(0, 1.6, doors[lane]) : r->guardBot[i].p;
            Vector3 d = unit(sub(goal, r->p));
            if (dot3(d, r->forward) > .66f)
                continue;
            float sign = dot3(d, r->right) < 0 ? -1 : 1;
            Vector2 p = V(400 + sign * 352, 213 + 24 * (i - first));
            Color marker = lane >= 0 ? SEA : ROSE;
            line(p, V(p.x - sign * 10, p.y - 7), 3, marker);
            line(p, V(p.x - sign * 10, p.y + 7), 3, marker);
        }
    }
    Color c = r->target >= 0 ? SUN : MILK;
    DrawRing(V(400, 225), 9, 11, 0, 360, 32, c);
    DrawCircle(400, 225, 2, c);
    pill(203, 12, 394, 37, Fade(INK, .86));
    text(r->boom        ? "CORE BREACHED"
         : r->deck == 3 ? "DESTROY THE CORE"
         : r->deck == 2 ? "ENGINE ROOM   /   BREAK SENTRIES"
         : r->deck == 1
             ? (r->guardBot[2].hp ? "REVERSE THE CURRENT   0 / 2" : "REVERSE THE CURRENT   1 / 2")
             : "AIRLOCK   /   BREAK SENTRIES",
         400, 22, 16, MILK);
    pill(12, 12, 166, 38, Fade(INK, .86));
    text("SUIT", 43, 22, 15, MILK);
    for (int i = 0; i < r->suit; i++)
        DrawRectangle(72 + i * 8, 24, 7, 13, i >= r->capacity - rescued() ? SUN : SEA);
    pill(40, 393, 720, 41, Fade(INK, .88));
    boardingPrompt();
    if (r->deck == 1) {
        cartHint(247, 414, 22, WC_NORTH, "", "Reverse / V");
        cartHint(545, 414, 22, WC_EAST, "", r->cell ? "Charging" : "Barrier");
        return;
    }
    wcHint(171, 414, 22, WC_SOUTH, "", "Rifle");
    wcHint(387, 414, 22, WC_EAST, "", r->cell ? "Charging" : "Barrier");
    wcHint(614, 414, 22, WC_WEST, "", r->bomb ? "Loading" : "Grenade");
    if (r->cell)
        DrawRectangle(331, 428, 111 * (180 - r->cell) / 180, 2, SEA);
    if (r->bomb)
        DrawRectangle(557, 428, 111 * (168 - r->bomb) / 168, 2, SUN);
    if (r->clock < 175)
        pill(97, 359, 606, 26, Fade(INK, .8));
    if (r->clock < 175)
        text("UP / DOWN   WALK        LEFT / RIGHT   TURN        SHOULDERS   STRAFE", 400, 365, 13,
             MILK);
    if (r->deck == 3)
        DrawRectangle(276, 51, r->guardBot[6].hp * 8, 5, ROSE);
}
