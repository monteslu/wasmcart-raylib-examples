#pragma once
// Render-time damage only. The vehicle just drawn supplies the body class,
// paint, roll and (for the motorcycle) tilt. Both camera passes use the same
// simulation tick, never a draw-time random stream.
typedef struct {
    Vector2 pos;
    float c, s;
} CrashFrame;

static Vector3 crashPoint(CrashFrame f, float x, float y, float z) {
    return P(f.pos.x + x * f.c - z * f.s, y, f.pos.y + x * f.s + z * f.c);
}
static void gouge(Vector3 a, Vector3 b, float w, Color color) {
    DrawCylinderEx(a, b, w, .002f, 5, color);
}

// Trace a split across the individual glass stations. A van has two panes
// on a flat tailgate, the other two cars have different fastback profiles.
static Vector3 rearWindow(float u, float v) {
    if (lastBodyClass == 1)
        return local(u, 1.2f + .59f * v, 2.243f);
    float z = lastBodyClass == 2 ? 1.34f - .626f * v : 1.398f - .884f * v;
    float y;
    if (lastBodyClass == 2)
        y = .893f + .51f * Clamp((1.36f - z) * 1.85f, 0, 1);
    else {
        static const float pane[][2] = {{.45f, 1.294f},  {.65f, 1.243f}, {.87f, 1.152f},
                                        {1.02f, 1.072f}, {1.16f, 1.01f}, {1.3f, .962f},
                                        {1.46f, .919f}};
        int j = 1;
        while (j < 6 && z > pane[j][0])
            j++;
        y = Lerp(pane[j - 1][1], pane[j][1], (z - pane[j - 1][0]) / (pane[j][0] - pane[j - 1][0]));
    }
    return local(u, y + .057f - .02f * fabsf(u), z);
}
static void splinteredPane(float stress) {
    Vector3 last = {0};
    for (int i = 0; i < 8; i++) {
        float a = i * .7854f + .33f * seed(i + 270), dx = cosf(a), dy = sinf(a);
        Vector3 hub = rearWindow(-.384f, .488f);
        Vector3 k = rearWindow(-.384f + .07f * dx, .488f + .12f * dy);
        Vector3 bend = rearWindow(-.384f + .146f * dx, .488f + .225f * dy);
        float size = (.76f + .5f * seed(i + 94)) * (.65f + .35f * stress);
        Vector3 tip = rearWindow(-.384f + .222f * dx * size, .488f + .384f * dy * size);
        gouge(hub, k, .012f, Fade(C(abcde8), .68f));
        gouge(k, bend, .009f, Fade(C(a7c8e7), .57f));
        gouge(bend, tip, .007f, Fade(C(8eaacb), .5f));
        if (i && seed(i + 121) > .41f)
            gouge(k, last, .005f, Fade(C(aac3d5), .66f));
        last = k;
    }
}
static void buckleBody(int damage) {
    float bend = damage * .01f;
    Color alloy = finishCoat(C(908e84), 252), gasket = finishCoat(C(171624), 251);
    Color primer = finishCoat(C(544b50), 254);
    // Short and long drag scars, concentrated around one corner.
    for (int j = 0; j < 2 + damage / 19; j++) {
        float h = .306f + .36f * seed(138 + j), edge = .52f + .32f * seed(72 + j);
        float len = .13f + .27f * seed(135 + j) * bend;
        gouge(local(-edge, h, 2.244f), local(len - edge, h + .039f, 2.244f), .022f, gasket);
        gouge(local(-edge, h + .013f, 2.252f), local(len - edge, h + .055f, 2.252f), .008f, alloy);
        float s = j % 3 == 1 ? 1 : -1, z = -.76f + seed(91 + j) * .74f;
        gouge(local(s * 1.013f, h, z), local(s * 1.035f, h - .109f, z + len * 2), .014f, alloy);
    }
    // The folds lift off the intact rear valance. The loose end drops as
    // fasteners tear away. Keep the working exhaust clear under the crease.
    float droop = .247f * bend;
    Vector3 a = local(-.99f, .63f, 2.137f), b = local(-.83f, .56f, 2.26f + .17f * bend);
    Vector3 c = local(-.54f, .458f, 2.279f), d = local(-.23f, .421f, 2.226f);
    Vector3 e = local(-1.021f, .38f - droop, 2.32f + .21f * bend);
    Vector3 g = local(-.554f, .323f - .08f * bend, 2.356f);
    quad(a, b, g, e, bodyPaint);
    quad(b, c, d, g, primer);
    gouge(e, b, .043f, gasket);
    gouge(a, b, .018f, alloy);
    gouge(g, e, .023f, alloy);
    DrawCylinderEx(d, g, .025f, .038f, 6, alloy);
    if (damage < 19)
        return;
    // A broken lamp, a surviving strip and exposed wiring.
    quad(local(-.947f, .749f, 2.271f), local(-.535f, .751f, 2.27f), local(-.616f, .516f, 2.281f),
         local(-.958f, .563f, 2.269f), gasket);
    if ((tick / 4) % 43 > 3 && (damage < 71 || tick % 13 < 3))
        lamp(local(-.907f, .691f, 2.292f), local(-.724f, .718f, 2.285f), .022f, C(ff311e));
    gouge(local(-.918f, .735f, 2.275f), local(-.821f, .594f, 2.293f), .015f, alloy);
    gouge(local(-.653f, .712f, 2.28f), local(-.674f, .567f, 2.299f), .013f, alloy);
    float off = .054f * sinf(.134f * tick);
    Vector3 loose = local(-1.01f + off, .163f, 2.384f + .11f * bend);
    DrawCylinderEx(b, loose, .009f, .009f, 5, C(ae2c15));
    DrawCylinderEx(loose, g, .01f, .01f, 5, gasket);
    if (damage > 28)
        splinteredPane(bend);
    if (damage < 37)
        return;
    // Hood hinge pushed up over the intake. The crown differs by model.
    float y = lastBodyClass ? .95f : .784f;
    Vector3 peak = local(.443f, y + .31f * bend, -1.765f);
    Vector3 l = local(-.088f, y, -1.201f), r = local(.807f, y, -1.263f);
    Vector3 nose = local(.719f, y - .14f, -2.239f), corner = local(-.381f, y - .18f, -2.232f);
    quad(l, peak, nose, corner, bodyPaint);
    quad(peak, r, nose, corner, bodyPaint);
    gouge(peak, nose, .022f, alloy);
    gouge(peak, l, .033f, gasket);
    if (damage < 56)
        return;
    // Torn right rocker and quarter panel. Bare metal catches the street lights.
    Vector3 p = local(1.001f, .57f, .341f), q = local(1.177f, .68f, .54f);
    Vector3 m = local(1.066f, .675f, 1.051f), n = local(1.113f, .21f, .809f);
    quad(p, q, m, n, bodyPaint);
    gouge(q, m, .021f, alloy);
    gouge(q, n, .027f, primer);
    DrawCylinderEx(local(1.04f, .18f, -.582f), local(1.134f, .091f, .838f), .031f, .063f, 7,
                   gasket);
    if (damage >= 83) {
        Vector3 tip = local(.384f, .132f, 2.485f);
        DrawCylinderEx(local(.863f, .298f, 2.247f), tip, .057f, .041f, 8, alloy);
        gouge(tip, local(.214f, .042f, 2.528f), .043f, gasket);
    }
}
static void buckleBike(int damage) {
    Vector3 a = cyclePoint(.129f, .94f, .733f), b = cyclePoint(.25f, .788f, 1.087f);
    Vector3 c = cyclePoint(-.063f, .902f, 1.081f), d = cyclePoint(.189f, .911f, 1.014f);
    quad(a, b, c, d, bikeEnamel);
    gouge(a, b, .011f, bikeSteel);
    gouge(c, d, .017f, bikeRubber);
    for (int i = 0; i < 2 + damage / 31; i++) {
        float x = .249f + .029f * seed(i + 29);
        gouge(cyclePoint(x, .646f + i * .043f, .894f),
              cyclePoint(x + .057f, .591f + i * .043f, .669f), .015f, bikeSteel);
    }
    if (damage < 29)
        return;
    Vector3 tip = cyclePoint(-.347f, .302f + .027f * sinf(tick * .18f), 1.151f);
    DrawCylinderEx(cyclePoint(-.233f, .588f, .791f), tip, .081f, .069f, 9, bikeSuit);
    DrawCylinderEx(tip, cyclePoint(-.37f, .262f, 1.194f), .064f, .054f, 9, bikeSteel);
    DrawCylinderEx(tip, cyclePoint(-.174f, .698f, .743f), .014f, .014f, 6, bikeRubber);
    if (damage >= 58)
        quad(cyclePoint(-.219f, .875f, -.891f), cyclePoint(-.424f, .665f, -.721f),
             cyclePoint(-.318f, .609f, -.585f), cyclePoint(-.262f, .766f, -.412f), bikePearl);
}
// Translucent, soft-edged strips. Fade both the perimeter and the ends so
// the stream of smoke remains readable against lit shop windows.
static void plumeVertex(Vector3 p, Color shade, float opacity) {
    shade = Fade(shade, Clamp(opacity, 0, .88f));
    rlColor4ub(shade.r, shade.g, shade.b, shade.a);
    rlVertex3f(p.x, p.y, p.z);
}
static void vaporRibbon(CrashFrame f, float x, float y, float z, float height, float drift,
                        float width, float phase, float opacity, bool fire) {
    Vector3 prev = {0}, span = {0};
    float last = 0;
    Color old = BLACK;
    rlBegin(RL_TRIANGLES);
    for (int j = 0; j <= 10; j++) {
        float u = j * .1f;
        float wave = phase - u * 5.4f;
        float wind = .31f * sinf(wave) + .23f * sinf(wave * 1.87f);
        float w = width * (fire ? (1 - u * u) : (.26f + u)) * (1 + .18f * cosf(wave * 1.7f));
        Vector3 p = crashPoint(f, x + u * width * (.45f + wind), y + height * u,
                               z + drift * u * (.38f + .62f * u) + u * width * .32f * cosf(wave));
        Vector3 offset =
            Vector3Subtract(crashPoint(f, w * cosf(phase * .29f), 0, w * sinf(phase * .29f)),
                            P(f.pos.x, 0, f.pos.y));
        Color hue = fire ? (j < 3   ? C(ffda4d)
                            : j < 7 ? C(ff5613)
                                    : C(b82509))
                         : (j < 4 ? C(30283b) : C(515060));
        float alpha = opacity * Clamp(u * 6, 0, 1) * (1 - u * u) * (.75f + .2f * sinf(wave * 3));
        if (j) {
            for (int side = -1; side <= 1; side += 2) {
                Vector3 edge = Vector3Add(prev, Vector3Scale(span, side));
                Vector3 end = Vector3Add(p, Vector3Scale(offset, side));
                for (int face = 0; face < 2; face++) {
                    plumeVertex(prev, old, last);
                    plumeVertex(face ? p : edge, face ? hue : old, face ? alpha : 0);
                    plumeVertex(face ? edge : p, face ? old : hue, face ? 0 : alpha);
                    plumeVertex(p, hue, alpha);
                    plumeVertex(face ? end : edge, face ? hue : old, 0);
                    plumeVertex(face ? edge : end, face ? old : hue, 0);
                }
            }
        }
        prev = p;
        span = offset;
        last = alpha;
        old = hue;
    }
    rlEnd();
}
static void drawWreck(Vector2 pos, float yaw, int damage, bool bike) {
    if (damage <= 0 || Vector2DistanceSqr(driver, pos) > 42 * 42)
        return;
    if (bike)
        buckleBike(damage);
    else
        buckleBody(damage);
    if (damage < 40)
        return;
    CrashFrame f = {pos, cosf(yaw), sinf(yaw)};
    float d = Clamp((damage - 35) / 65.f, 0, 1);
    float airflow =
        Vector2DistanceSqr(driver, pos) < 1 && !walking ? Clamp(motor * .12f, -1.4f, 3.8f) : 0;
    float t = tick / 60.f;
    Vector3 origin =
        bike ? cyclePoint(-.282f, .48f, .945f) : local(.561f, lastBodyClass ? .97f : .85f, -1.602f);
    f.pos = V(origin.x, origin.z);
    float size = bike ? .59f : 1;
    for (int i = 0; i < 4; i++) {
        float h = size * (1.15f + 1.44f * d + .73f * seed(512 + i));
        vaporRibbon(f, .16f * sinf(i * 2.7f), origin.y - .04f, .21f * cosf(3.9f * i), h,
                    airflow + .32f + .15f * i, size * (.49f + .24f * d),
                    (2.3f + i * .23f) * t + 17.47f * i, .18f + .34f * d, false);
    }
    if (damage < 78)
        return;
    for (int i = 0; i < 9; i++) {
        float p = 2.41f * i;
        float a = .41f + .15f * sinf(14 * t + p) + .57f * seed(i + 1213);
        vaporRibbon(f, size * .29f * cosf(p), origin.y - .065f, size * .24f * sinf(p), size * a,
                    airflow * .25f + .06f, size * .199f, t * (9 + .31f * i) + p, .77f, true);
    }
    for (int i = 0; i < 11; i++) {
        float u = fmodf(t * (1.2f + seed(i + 673)) + seed(i + 29), 1);
        float dx = size * .45f * sinf(i * 9.45f + u);
        Vector3 pt = crashPoint(f, dx, origin.y + u * 1.29f * size, u * u * airflow * .56f);
        DrawCylinderEx(pt, Vector3Add(pt, P(.013f, .077f, .017f)), .014f * (1 - u), .002f, 4,
                       lit(C(ff9123)));
    }
}
static void drawImpact(Vector2 pos, float yaw, int ticks, float strength) {
    if (ticks <= 0 || strength <= 0)
        return;
    CrashFrame f = {pos, cosf(yaw), sinf(yaw)};
    float age = Clamp((45 - ticks) / 45.f, 0, 1);
    float power = Clamp(strength, .05f, 1);
    // Pitch-black contact marks taper out towards the start of braking.
    for (int s = -1; s <= 1; s += 2) {
        float a = .835f * s, b = a + power * s * .207f;
        float length = 1.1f + 3.32f * power;
        quad(crashPoint(f, a - .102f, .023f, 0), crashPoint(f, a + .102f, .023f, 0),
             crashPoint(f, b + .056f, .023f, length), crashPoint(f, b - .071f, .023f, length),
             Fade(C(050716), .64f * (1 - age * age)));
    }
    // Conserve each fragment's launch direction and spin between passes.
    // Chips bounce once and come to rest, while hot fragments burn out.
    for (int i = 0; i < 24 + (int)(66 * power); i++) {
        int k = i * 211 + 915;
        float u = age * (1 + .86f * seed(k));
        bool chip = i % 4 == 0;
        if (!chip && u > .81f)
            continue;
        float a = seed(k + 13) * 2 * PI, speed = (2.1f + 4.3f * seed(k + 7)) * (.4f + power);
        float vx = speed * cosf(a), vz = speed * sinf(a) + 1.76f * power;
        float vy = (1.8f + 6.1f * seed(k + 1)) * power;
        float x = (seed(k + 2) - .5f) * 1.35f;
        float life = chip ? fminf(.95f, u) : u;
        float h = .36f + vy * life - 11.5f * life * life;
        float y = h >= 0 ? h : fmaxf(.032f, -h * .24f - h * h * .089f);
        float travel = life * (1 - .42f * life);
        Vector3 p = crashPoint(f, x + vx * travel, y, vz * travel);
        if (chip) {
            float spin = life * 21 + seed(k + 36) * PI;
            float r = (.047f + .12f * seed(k + 95)) * power * (1 - powf(age, 8));
            Vector3 tip = Vector3Add(p, P(r * cosf(spin), r * sinf(spin) * fminf(1, y * 8), .066f));
            Vector3 q = Vector3Add(p, P(-.43f * r, .53f * r, -.49f * r));
            Color c = finishCoat(i % 12 ? C(889fb0) : C(2b1c3a), i % 12 ? 252 : 251);
            DrawTriangle3D(p, tip, q, c);
            DrawTriangle3D(p, q, tip, c);
        } else {
            float len = .015f + .057f * (1 - u);
            Vector3 tail = crashPoint(f, x + vx * (travel - len),
                                      fmaxf(.03f, y - len * (vy - 23 * u)), vz * (travel - len));
            float w = (.022f + .018f * power) * (.85f - u);
            DrawCylinderEx(tail, p, .002f, w, 5, lit(u < .3f ? C(ffbe38) : C(ff4816)));
            if (u < .38f)
                DrawCylinderEx(Vector3Lerp(tail, p, .61f), p, .003f, w + .004f, 5, lit(C(fffada)));
        }
    }
    if (age < .22f) {
        float q = power * (1 - age / .22f);
        for (int j = 0; j < 3; j++)
            DrawSphereEx(crashPoint(f, .33f * sinf(j * 2.34f), .496f, .14f * j),
                         (.13f + .37f * j) * q, 7, 10, j ? Fade(C(ff8523), .36f / j) : lit(MILK));
    }
}
// Edge impacts on the inside of the windshield or helmet visor. All branches
// grow from fixed strike points. Keep the road and aiming reticle clear.
static void windshieldDamage(int damage, bool bike) {
    if (damage < 11)
        return;
    int clusters = damage < 48 ? 1 : damage < 78 ? 2 : 3;
    for (int k = 0; k < clusters; k++) {
        Vector2 hub = k == 0 ? V(716, bike ? 178 : 121) : k == 1 ? V(104, 220) : V(573, 49);
        float reach = (bike ? .81f : 1) * Clamp(.38f + damage * .009f, .42f, 1.21f);
        Vector2 prev = hub;
        for (int i = 0; i < 10; i++) {
            int n = 63 * k + 13 * i + 31;
            float a = 2 * PI * (i + .55f * seed(n)) / 10;
            float r = reach * (45 + 78 * seed(n + 9));
            Vector2 p = hub;
            for (int j = 1; j <= 4; j++) {
                float b = a + (seed(n + 4 * j) - .5f) * .31f;
                Vector2 q = Vector2Add(hub, Vector2Scale(V(cosf(b), sinf(b)), r * j * .25f));
                line(p, q, 2.6f - j * .42f, Fade(C(10192c), .44f));
                line(Vector2Add(p, V(1, 1)), Vector2Add(q, V(1, 1)), 1.38f - j * .16f,
                     Fade(C(c8efff), .68f - j * .083f));
                if (j == 1) {
                    if (i && seed(n + 9) > .21f)
                        line(prev, q, .79f, Fade(C(a6d6e8), .42f));
                    prev = q;
                }
                if (j == 2 && i % 2) {
                    Vector2 fork =
                        Vector2Add(q, Vector2Scale(V(cosf(b + .7f), sinf(b + .7f)), .31f * r));
                    line(q, fork, .89f, Fade(C(e8f4ff), .53f));
                }
                p = q;
            }
        }
    }
}
