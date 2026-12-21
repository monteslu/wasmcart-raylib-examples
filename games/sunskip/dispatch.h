#pragma once
#include "airframe.h"
#include "cannon.h"
static void sailor(Vector3 p, float t, bool riding) {
    Color jacket = C(ff8520);
    Vector3 chest = Vector3Add(p, P(0, 1, 0));
    tube3(Vector3Add(p, P(0, .65f, 0)), Vector3Add(p, P(0, 1.25f, 0)), .273f, jacket);
    tube3(chest, Vector3Add(chest, P(0, .09f, 0)), .288f, MILK);
    DrawSphereEx(Vector3Add(chest, P(0, .46f, 0)), .2f, 5, 8, C(b26848));
    DrawSphereEx(Vector3Add(chest, P(0, .62f, 0)), .222f, 5, 8, SUN);
    for (int s = -1; s <= 1; s += 2) {
        tube3(Vector3Add(p, P(.124f * s, .78f, 0)), Vector3Add(p, P(.172f * s, .1f, 0)), .098f,
              INK);
        Vector3 elbow = Vector3Add(chest, P(s * .43f, riding ? 0 : .49f, 0));
        tube3(chest, elbow, .09f, jacket);
        Vector3 hand = Vector3Add(elbow, P(s * .21f * sinf(7 * t + s), riding ? -.22f : .33f, 0));
        tube3(elbow, hand, .072f, INK);
        DrawSphereEx(hand, .083f, 4, 5, MILK);
    }
}
static void cable(float t) {
    if (rope < .49f)
        return;
    Vector3 hook = Vector3Add(basket, P(0, .87f, 0));
    Vector3 socket = body3(0, -1.05f, 0);
    tube3(socket, hook, .074f, INK);
    tube3(hook, Vector3Lerp(hook, socket, .24f), .084f, lamp3(SUN));
    float r = .72f;
    for (int i = 0; i < 10; i++) {
        float a = 2 * PI * i / 10, b = 2 * PI * (i + 1) / 10;
        Vector3 p = Vector3Add(basket, P(cosf(a) * r, 0, sinf(a) * r));
        tube3(p, Vector3Add(basket, P(cosf(b) * r, 0, sinf(b) * r)), .076f, lamp3(SUN));
        if (i % 2 == 0)
            tube3(p, hook, .031f, C(658097));
    }
    tube3(Vector3Add(basket, P(0, -.11f, 0)), basket, .63f, INK);
    if (passenger >= 0)
        sailor(basket, t, true);
}
static void inferno(int i, Vector3 p, float t) {
    float strength = Clamp(1 - rescueAge[i] / 4, 0, 1);
    strength *= 1 - (float)soaked[i] / SOAK;
    if (steam[i] || spraying == i) {
        float age = steam[i] ? 1 - steam[i] / 110.f : 0;
        for (int j = 0; j < 22; j++) {
            float f = fmodf(coastalNoise(19 * j + i) + t * .67f, 1);
            float a = 6.28f * coastalNoise(23 * j + i);
            Vector3 q = Vector3Add(p, P(2.7f * cosf(a) + wind * f, 5 * f + age * 6, 2 * sinf(a)));
            DrawSphereEx(q, .67f + f * 1.9f, 5, 7, Fade(C(c4efff), .44f * (1 - f) * (1 - age)));
        }
    }
    if (strength <= 0)
        return;
    for (int k = 0; k < 19; k++) {
        int key = i * 177 + k * 17;
        float r = .79f + 1.43f * coastalNoise(key);
        Vector3 v = Vector3Add(
            p, P((coastalNoise(key + 1) - .5f) * 5, 0, (coastalNoise(key + 9) - .5f) * 5));
        float h = strength * (1.34f + r * 2.6f + .96f * sinf(11 * t + k));
        DrawCylinderEx(v, Vector3Add(v, P(wind * .53f + sinf(k + 6 * t), h, .52f)), r * strength,
                       .034f, 6, C(00ff00));
    }
    for (int k = 0; k < 64; k++) {
        float f = fmodf(coastalNoise(91 * k) + t * (.22f + .28f * coastalNoise(k + 43)), 1);
        Vector3 a = Vector3Add(
            p, P(5 * (coastalNoise(k + 1) - .5f) + wind * f, f * 11, 6 * coastalNoise(k) - 3));
        tube3(a, Vector3Add(a, P(.13f, .42f, 0)), .046f * strength, lamp3(SUN));
    }
    for (int k = 0; k < 23; k++) {
        float a = fmodf(.135f * t + coastalNoise(k * 513 + 1), 1.f);
        Vector3 q = Vector3Add(p, P((wind + 2) * a * 3 + 5 * coastalNoise(k * 5) - 2, 3 + 24 * a,
                                    4 * coastalNoise(k * 11) - 2));
        DrawSphereEx(q, 1.31f + a * 4.52f, 5, 7, Fade(C(32273c), .78f * strength * (1 - a)));
    }
}
static void vessel(Vector3 p, bool hospital) {
    float x = p.x, y = p.y, z = p.z;
    Color coat = hospital ? MILK : C(dc3d19);
    box3(P(x - 3, y - 2, z), 23, 3.62f, 10, coat);
    box3(P(x - 3, y - .19f, z), 23.4f, .36f, 10.26f, C(315165));
    for (int s = -1; s <= 1; s += 2) {
        float u = x - 3 + s * 11.5f;
        // Sweep from the gunwale to the prow, tapering below the waterline.
        Vector3 lastTop = P(u, y - .04f, z + 5), lastBase = P(u, y - 4, z + 4.64f);
        for (int j = 1; j <= 14; j++) {
            float a = PI * j / 14;
            Vector3 top = P(u + s * 4.8f * sinf(a), y - .04f + .38f * sinf(a), z + 5 * cosf(a));
            Vector3 base = P(u + s * 2.7f * sinf(a), y - 4, z + 4.64f * cosf(a));
            sheet3(lastTop, top, base, lastBase, coat);
            face3(lastTop, top, P(u, y - .04f, z), C(315165));
            tube3(lastTop, top, .11f, MILK);
            lastTop = top;
            lastBase = base;
        }
        float w = z + s * 4.91f;
        for (int j = -6; j <= 6; j++)
            tube3(P(x - 3 + 1.92f * j, y, w), P(x - 3 + 1.92f * j, y + .77f, w), .039f, MILK);
        tube3(P(x - 14.53f, y + .77f, w), P(x + 8.53f, y + .77f, w), .043f, C(658097));
        for (int j = 0; j < 8; j++)
            DrawSphereEx(P(x - 12 + 2.83f * j, y - 1.1f, z + s * 5.06f), .34f, 4, 7, INK);
    }
    box3(P(x - 8, y + 1.23f, z), 6, 2.56f, 7.5f, coat);
    box3(P(x - 8, y + 3, z), 6.56f, 1.31f, 8.1f, finish3(C(385062), 249));
    box3(P(x - 8, y + 3.86f, z), 6.88f, .37f, 8.41f, MILK);
    tube3(P(x - 8, y + 4, z), P(x - 8, y + 9, z), .12f, INK);
    tube3(P(x - 10, y + 8, z), P(x - 6, y + 8, z), .14f, MILK);
    DrawSphereEx(P(x - 8, y + 9, z), .22f, 4, 7, lamp3(ROSE));
    if (lateralGap(heli, p) < 88) {
        // Radar sweep and navigation lights on the bridge wings.
        float yaw = phase * 2.1f;
        Vector3 hub = P(x - 8, y + 6.7f, z);
        Vector3 arm = P(1.48f * cosf(yaw), 0, 1.48f * sinf(yaw));
        tube3(Vector3Subtract(hub, arm), Vector3Add(hub, arm), .16f, MILK);
        for (int s = -1; s <= 1; s += 2) {
            float w = z + s * 4.09f;
            box3(P(x - 8, y + 2.44f, w), 6.68f, .14f, .19f, INK);
            for (int j = -2; j <= 2; j++)
                box3(P(x - 8 + 1.47f * j, y + 3.1f, w), .11f, 1.26f, .1f, MILK);
            box3(P(x - 5, y + 4.15f, w), .51f, .24f, .27f, lamp3(s > 0 ? SEA : ROSE));
            box3(P(x + 2, y + .033f, z + s * 3.5f), 12, .04f, .114f, SUN);
            // Lifebuoys hang outboard of the rails.
            for (int j = 0; j < 12; j++) {
                float a = j * PI / 6, b = a + PI / 6;
                tube3(P(x - 4 + .42f * cosf(a), y + .46f + .42f * sinf(a), z + s * 5.08f),
                      P(x - 4 + .42f * cosf(b), y + .46f + .42f * sinf(b), z + s * 5.08f),
                      .105f, j % 3 ? C(f24413) : MILK);
            }
        }
        if (!hospital) {
            // Deck crane, slung hook and two last pallets on the bow.
            Color ochre = C(e9971a);
            Vector3 base = P(x + 8.1f, y + 1.32f, z - 2.34f);
            Vector3 end = P(x + 11.5f, y + 3.82f, z + .68f);
            tube3(P(base.x, y, base.z), base, .67f, INK);
            tube3(base, end, .21f, ochre);
            tube3(Vector3Add(base, P(0, 1, 0)), end, .061f, INK);
            tube3(base, Vector3Add(base, P(0, 1.1f, 0)), .14f, ochre);
            Vector3 hook = Vector3Add(end, P(.18f * sinf(phase * 2), -2, 0));
            tube3(end, hook, .037f, INK);
            DrawSphereEx(hook, .21f, 5, 6, ochre);
            for (int i = 0; i < 2; i++) {
                float u = x + 5.54f + 2.48f * i, v = z + 1.85f - i * .58f;
                float h = i ? .85f : 1.57f;
                box3(P(u, y + h / 2, v), 2.26f, h, 1.89f, i ? C(8b4630) : C(246374));
                for (int side = -1; side <= 1; side += 2)
                    box3(P(u + side * .66f, y + h / 2, v), .09f, h + .04f, 1.95f, SUN);
            }
        }
    }
    if (hospital) {
        for (int s = -1; s <= 1; s += 2) {
            box3(P(x + 1.62f * s, y + .07f, z), .68f, .1f, 5.5f, WHITE);
            box3(P(x - 8, y + 1.34f, z + s * 3.81f), .64f, 2.2f, .12f, RED);
            box3(P(x - 8, y + 1.34f, z + s * 3.81f), 2.2f, .64f, .12f, RED);
        }
        box3(P(x, y + .08f, z), 3.3f, .1f, .68f, WHITE);
    }
}
static void platform3(int i, Vector3 p) {
    float x = p.x, y = p.y, z = p.z;
    Color rust = C(963b25);
    if (i == 1) {
        for (int s = -1; s <= 1; s += 2) {
            for (int q = -1; q <= 1; q += 2) {
                Vector3 leg = P(x + 6 + s * 9, -1, z + q * 7);
                tube3(leg, Vector3Add(leg, P(0, 6, 0)), 1.01f, rust);
                Vector3 foot = P(x + 14 + s * 3, y, z + q * 3);
                Vector3 tip = P(x + 14 + s * .72f, y + 18, z + q * .72f);
                tube3(foot, tip, .23f, SUN);
                for (int k = 0; k < 6; k++) {
                    float a = k / 6.f;
                    Vector3 v = Vector3Lerp(foot, tip, a);
                    tube3(v, P(x + 28 - v.x + x, v.y, z + z - v.z), .091f, rust);
                    tube3(v, P(v.x, v.y, z + z - v.z), .086f, SUN);
                }
            }
        }
        box3(P(x + 6, y - .48f, z), 23, 1.03f, 17, C(464253));
        for (int j = 0; j < 4; j++)
            tube3(P(x + 5 + j * 2, y, z + 5), P(x + 5 + j * 2, y + 3, z + 5), .89f, C(658097));
    } else if (i == 2) {
        for (int j = -4; j <= 4; j++) {
            float u = x + 10 * j, h = y;
            if (j == -1 || j == 2)
                h -= 4 + Clamp(rescueAge[i] * 4, 0, 7);
            box3(P(u, h - .68f, z), 9.91f, 1.35f, 9, C(604d5a));
            box3(P(u, h + .02f, z), 5, .06f, .26f, SUN);
            if (j % 2 == 0)
                tube3(P(u, -2, z), P(u, h - 1, z), 2, C(658097));
        }
        for (int s = -1; s <= 1; s += 2) {
            float u = x + 30 * s;
            box3(P(u, y + 9, z - 4), 1.2f, 18, 1.2f, rust);
            for (int k = 1; k < 5; k++)
                tube3(P(u, y + 17, z - 4), P(u - s * k * 5, y, z - 4), .093f, MILK);
        }
    } else {
        DrawCylinderEx(P(x + 5, -1, z), P(x + 5, y, z), 13, 10, 12, rock3(C(664a51)));
        for (int k = 0; k < 6; k++) {
            float u = x + 10;
            DrawCylinderEx(P(u, y + 2 * k, z + 7), P(u, y + 2 * k + 2, z + 7), 3 - .21f * k,
                           2.79f - .21f * k, 12, k % 2 ? MILK : rust);
        }
        tube3(P(x + 10, y + 12, z + 7), P(x + 10, y + 12.6f, z + 7), 2.4f, INK);
        tube3(P(x + 10, y + 12.6f, z + 7), P(x + 10, y + 15, z + 7), 1.8f, lamp3(SUN));
        DrawCylinderEx(P(x + 10, y + 15, z + 7), P(x + 10, y + 17, z + 7), 2.3f, .15f, 10, RED);
    }
}
static void site3(int i, float t) {
    Vector3 p = incidentPoint(i);
    if (lateralGap(heli, p) > 210)
        return;
    if (!i || i == BASE_SHIP)
        vessel(p, i == BASE_SHIP);
    else
        platform3(i, p);
    if (i < STATIONS) {
        if (passenger != i && !(secured & (1 << i)))
            sailor(p, t, false);
        inferno(i, Vector3Add(fireSpot(i), P(0, i == 0 ? 3.72f : 0, 0)), t);
    }
    if (i != nearby)
        return;
    for (int j = 0; j < 28; j++) {
        float a = j * PI / 14 + t, b = a + .17f;
        float r = i < 4 ? 2.7f : 4.3f;
        tube3(Vector3Add(p, P(r * cosf(a), .15f, r * sinf(a))),
              Vector3Add(p, P(r * cosf(b), .15f, r * sinf(b))), .089f, lamp3(SEA));
    }
}
static void archipelago(void) {
    for (int i = 0; i < 29; i++) {
        float a = 2.4f * i;
        float x = (145 + 47 * coastalNoise(i * 4)) * sinf(a);
        float z = -34 + (138 + 52 * coastalNoise(i + 77)) * cosf(a);
        if (hypotf(heli.x - x, heli.z - z) > 237 || z > heli.z + 22)
            continue;
        float h = 6 + 36 * coastalNoise(i * 131), r = 8 + 19 * coastalNoise(i + 15);
        // Irregular talus, vegetated escarpment and basalt spine. Each key
        // selects the cross section, leaning direction and summit profile.
        Vector3 prev[15] = {0};
        for (int layer = 0; layer < 5; layer++) {
            Vector3 row[15];
            float k = layer * .25f;
            float width = layer == 4 ? 0 : r * (1.5f - 1.52f * k);
            for (int j = 0; j < 15; j++) {
                float ang = j * PI * 2 / 15;
                int key = i * 521 + j * 19;
                float arm = width * (.67f + .52f * coastalNoise(key) +
                                     .24f * coastalNoise(key + layer * 71));
                float top = layer == 4 ? h : k * h * (.68f + .61f * coastalNoise(key + 13)) - 1;
                row[j] = P(x + cosf(ang) * arm + k * 17 * sinf(a), top,
                           z + sinf(ang) * arm + k * r * .46f);
            }
            if (layer)
                for (int j = 0; j < 15; j++) {
                    int next = (j + 1) % 15;
                    Color earth =
                        coastalNoise(i * 731 + j + layer * 21) < .23f ? C(375350) : C(674451);
                    sheet3(prev[j], prev[next], row[next], row[j], rock3(earth));
                }
            for (int j = 0; j < 15; j++)
                prev[j] = row[j];
        }
    }
}
static AudioStream engines;
static float rotorLevel, pumpLevel;
static void rotorMix(void *buffer, unsigned count) {
    static float crank, rotor, low, volume, stream, mid;
    static unsigned state = 18359;
    float *p = buffer;
    for (unsigned i = 0; i < count; i++) {
        state = state * 1664525u + 1013904223u;
        float noise = (state >> 8) / 8388608.f - 1;
        low += .108f * (noise - low);
        mid += .44f * (noise - mid);
        stream += .00054f * (pumpLevel - stream);
        volume += .001f * (rotorLevel - volume);
        crank += .011f + volume * .003f;
        rotor += .00229f + volume * .00052f;
        if (crank > PI * 2)
            crank -= PI * 2;
        if (rotor > PI * 2)
            rotor -= PI * 2;
        float blade = .5f - .5f * cosf(rotor);
        float s = volume * ((.017f + .27f * blade * blade) * low + .021f * sinf(crank) +
                            .012f * sinf(6 * rotor));
        s += stream * ((mid - low) * (.12f + .021f * sinf(rotor)) + .014f * sinf(crank * 4));
        *p++ = s;
        *p++ = s;
    }
}
static void flightDisplay(void) {
    Vector3 goal = incidentPoint(nearby);
    float d = lateralGap(heli, goal);
    pill(16, 15, 210, 53, Fade(INK, .88f));
    text(TextFormat("%s   %d M", incident[nearby], (int)d), 121, 21, 17, WHITE);
    text(TextFormat("ABOARD   %d / 4", safe), 121, 44, 14, SEA);
    pill(594, 15, 190, 53, Fade(INK, .88f));
    text(TextFormat("FUEL   %02d S", (int)ceilf(reserve)), 689, 21, 18, reserve < 14 ? ROSE : SUN);
    int limit = difficulty == EASY ? 6 : difficulty == EXPERT ? 3 : 4;
    for (int i = 0; i < limit; i++)
        pill(606 + 166 * i / limit, 49, 166 / limit - 5, 7, i < limit - damage ? SEA : ROSE);
    pumpDisplay();
    pill(17, 295, 143, 139, Fade(INK, .89f));
    for (int i = 0; i <= STATIONS; i++) {
        Vector3 q = incidentPoint(i);
        Vector2 dot = V(88 + .47f * q.x, 381 + .48f * q.z);
        Color c = (secured & (1 << i)) ? GRAY : i == BASE_SHIP ? SEA : SUN;
        if (i == nearby) {
            line(V(88 + .47f * heli.x, 381 + .48f * heli.z), dot, 1.24f, c);
            DrawRing(dot, 8, 10, 0, 360, 32, c);
        }
        DrawCircleV(dot, 4, c);
    }
    Vector2 craft = V(88 + .47f * heli.x, 381 + .48f * heli.z);
    DrawCircleV(craft, 5, WHITE);
    line(craft, V(craft.x + sinf(heading3) * 11, craft.y - cosf(heading3) * 11), 3, WHITE);
    if (alarm || toast || d < 24 || passenger >= 0) {
        pill(247, 376, 306, 48, Fade(INK, .93f));
        if (alarm)
            text("FIRE DAMAGE", 400, 389, 20, ROSE);
        else if (passenger >= 0)
            text(down(A, KEY_SPACE) ? "RELEASE TO HOIST" : "HOISTING", 400, 389, 19, SUN);
        else if (d < 8 && safe < 4 && heli.y - goal.y > 14.8f)
            text("DESCEND TO REACH", 400, 389, 18, ROSE);
        else if (toast)
            text(safe == 4 ? "RETURN TO SHIP" : "SURVIVOR SAFE", 400, 389, 19, SEA);
        else if (safe == 4 || Vector3Length(speed3) > 5.8f)
            wcHint(400, 400, 26, WC_EAST, "", "HOLD TO HOVER");
        else
            wcHint(400, 400, 26, WC_SOUTH, "", "HOLD TO LOWER");
    }
    pill(630, 390, 154, 42, INK);
    text(TextFormat("CABLE  %02d M", (int)rope), 707, 396, 15, MILK);
    pill(640, 419, 134 * rope / 12, 6, SUN);
}
static void rescueRender(void) {
    static Shader sh;
    if (!sh.id) {
        sh = LoadShader("rescue.vs", "rescue.fs");
        engines = LoadAudioStream(48000, 32, 2);
        SetAudioStreamCallback(engines, rotorMix);
        PlayAudioStream(engines);
    }
    pumpLevel = mode == PLAY ? (spraying >= 0 ? 1 : filling ? .58f : 0) : 0;
    rotorLevel = mode == PLAY ? .53f + .34f * attitude : 0;
    float t = mode == TITLE ? age / 60.f : phase;
    float range = lateralGap(heli, incidentPoint(nearby));
    float over = Clamp((32 - range) / 24, 0, 1);
    float storm = Clamp((t - 10) / 14, 0, 1) * Clamp(1 - rescueAge[3] * .15f, 0, 1);
    rotorYaw = mode == TITLE ? -.69f + .17f * sinf(t * .54f) : heading3;
    bank3 = .13f * speed3.x / 23;
    dip = .19f * attitude + .019f * sinf(4 * t);
    float approach = Clamp((65 - lateralGap(heli, incidentPoint(0))) / 25, 0, 1) *
                     (1 - Clamp(rescueAge[0] * .72f, 0, 1));
    Vector3 position = Vector3Add(heli, P(5.2f - 14 * approach,
                                          1.1f + 9.5f * over + 5 * intakeView,
                                          13 + over * 4 + 7 * intakeView));
    Vector3 aim = Vector3Add(heli, P(0, -.83f - 4.44f * over, -2.8f));
    aim.y -= 6.3f * intakeView;
    if (mode == TITLE) {
        position = Vector3Add(heli, P(.5f, 1.57f, 11.8f));
        aim = Vector3Add(heli, P(0, -.64f, 0));
    }
    Camera3D cam = {position, aim, P(.022f * speed3.x / 23, 1, 0), 56 + 6 * attitude,
                    CAMERA_PERSPECTIVE};
    Vector3 fire = fireSpot(nearby < 4 ? nearby : 0);
    Vector4 sky = {storm, fire.x, fire.z, nearby < 4 ? 1 - (float)soaked[nearby] / SOAK : 0};
    Vector4 center = {heli.x, heli.y, heli.z, t};
    EndMode2D();
    BeginMode3D(cam);
    BeginShaderMode(sh);
    SetShaderValue(sh, GetShaderLocation(sh, "search"), &center, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "weather"), &sky, SHADER_UNIFORM_VEC4);
    SetShaderValue(sh, GetShaderLocation(sh, "eye"), &position, SHADER_UNIFORM_VEC3);
    // Keep the ocean grid and sky facing the lens during a side approach.
    Vector3 forward = Vector3Normalize(P(aim.x - position.x, 0, aim.z - position.z));
    Vector3 right = P(-forward.z, 0, forward.x);
    Vector3 horizon = Vector3Add(heli, Vector3Scale(forward, 396));
    Vector3 edge = Vector3Scale(right, 790);
    Vector3 leftSky = Vector3Subtract(horizon, edge), rightSky = Vector3Add(horizon, edge);
    sheet3(Vector3Add(leftSky, P(0, -560, 0)), Vector3Add(rightSky, P(0, -560, 0)),
           Vector3Add(rightSky, P(0, 490, 0)), Vector3Add(leftSky, P(0, 490, 0)), C(0000ff));
    archipelago();
    for (float z = -41; z < 270;) {
        float dist = fabsf(z), next = z + 1.05f + .058f * dist;
        float span = 47 + dist * 1.56f, spanB = 47 + fabsf(next) * 1.56f;
        Vector3 origin = P(heli.x, 0, heli.z);
        Vector3 row = Vector3Add(origin, Vector3Scale(forward, z));
        Vector3 rowB = Vector3Add(origin, Vector3Scale(forward, next));
        for (int i = -33; i < 33; i++) {
            float u = i / 33.f, v = (i + 1) / 33.f;
            Vector3 a = Vector3Add(row, Vector3Scale(right, u * span));
            Vector3 b = Vector3Add(row, Vector3Scale(right, v * span));
            Vector3 c = Vector3Add(rowB, Vector3Scale(right, v * spanB));
            Vector3 d = Vector3Add(rowB, Vector3Scale(right, u * spanB));
            DrawTriangle3D(a, b, c, C(ff00ff));
            DrawTriangle3D(a, c, d, C(ff00ff));
        }
        z = next;
    }
    for (int i = 0; i <= STATIONS; i++)
        site3(i, t);
    airframe(t);
    cable(t);
    waterRig(t);
    EndShaderMode();
    EndMode3D();
    beginLayout();
    if (storm > .08f)
        for (int i = 0; i < 384; i++) {
            float u = coastalNoise(i * 665);
            float y = fmodf(coastalNoise(i + 31) + t * (1.f + u), 1) * 520 - 45;
            float x = coastalNoise(i + 351) * 1010 - y * .32f;
            line(V(x, y), V(x - 7 - u * 5, y + 19 + u * 13), .77f,
                 Fade(MILK, storm * (.15f + u * .27f)));
        }
    if (!hideHud() && mode != END)
        flightDisplay();
}
