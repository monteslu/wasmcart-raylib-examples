#pragma once
// Painted body, smoked canopy, running lights and rocky coast are distinguished
// by material codes in the vertex alpha byte.
static Color finish3(Color c, int material) {
    c.a = material;
    return c;
}
static Color lamp3(Color c) { return finish3(c, 250); }
static Color rock3(Color c) { return finish3(c, 248); }
static void tube3(Vector3 a, Vector3 b, float r, Color tint) {
    DrawCylinderEx(a, b, r, r, 7, tint);
}
static void box3(Vector3 p, float w, float h, float d, Color tint) { DrawCube(p, w, h, d, tint); }
static void sheet3(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color tint) {
    face3(a, b, c, tint);
    face3(c, d, a, tint);
}
static float rotorYaw, bank3, dip;
static Vector3 body3(float x, float y, float z) {
    float u = x + y * bank3, w = z - y * dip;
    return P(heli.x + u * cosf(rotorYaw) - w * sinf(rotorYaw), heli.y + y - x * bank3 + z * dip,
             heli.z + w * cosf(rotorYaw) + u * sinf(rotorYaw));
}
static Vector3 rotorDirection(bool tail, float c, float s) {
    return Vector3Subtract(tail ? body3(0, c, s) : body3(c, 0, s), heli);
}
static void rotor3(Vector3 center, bool tail, float time) {
    int count = tail ? 4 : 5;
    float span = tail ? .95f : 5.19f;
    Color alloy = C(869bb2);
    DrawSphereEx(center, tail ? .119f : .266f, 5, 9, alloy);
    for (int i = 0; i < count; i++) {
        float a = time * (tail ? 33 : 17) + i * 2 * PI / count;
        float c = cosf(a), s = sinf(a), w = tail ? .087f : .16f;
        Vector3 axis = rotorDirection(tail, c, s);
        Vector3 chord = rotorDirection(tail, -s * w, c * w);
        Vector3 root = Vector3Add(center, Vector3Scale(axis, span * .088f));
        tube3(center, root, tail ? .029f : .086f, alloy);
        for (int k = 0; k < 3; k++) {
            float f = (float[]){.81f, .91f, 1}[k];
            Vector3 end = Vector3Add(center, Vector3Scale(axis, span * f));
            sheet3(Vector3Add(root, chord), Vector3Subtract(root, chord),
                   Vector3Subtract(end, chord), Vector3Add(end, chord), k == 1 ? SUN : C(171d2e));
            tube3(root, end, tail ? .026f : .048f, k == 1 ? SUN : C(151929));
            root = end;
        }
        // Faint trailing arc leaves the solid blade visible at low frame rates.
        for (int k = 0; k < 4; k++) {
            float t = a - .091f * (k + 1);
            Vector3 d = rotorDirection(tail, cosf(t), sinf(t));
            Vector3 end = Vector3Add(center, Vector3Scale(d, span));
            face3(center, root, end, Fade(C(acbdcf), .17f - .04f * k));
            root = end;
        }
    }
}
static void airframe(float t) {
    Color orange = C(ff4b13), cream = C(fff1cf), steel = C(75869a), glass = finish3(C(194557), 249);
    static const float hullSections[][4] = {
        {-3.08f, .13f, -.32f, .17f},   {-2.89f, .59f, -.28f, .48f},  {-2.54f, .93f, -.16f, .84f},
        {-2.03f, 1.12f, -.04f, 1.06f}, {-1.39f, 1.23f, .02f, 1.16f}, {-.87f, 1.26f, .03f, 1.18f},
        {.52f, 1.27f, .04f, 1.18f},    {1.29f, 1.19f, .08f, 1.11f},  {1.94f, .92f, .18f, .89f},
        {2.58f, .56f, .35f, .57f},     {2.99f, .32f, .43f, .36f}};
    for (int s = -1; s <= 1; s += 2) {
        Vector3 last[13] = {0};
        for (int j = 0; j < 11; j++) {
            const float *q = hullSections[j];
            Vector3 ring[13];
            for (int i = 0; i <= 12; i++) {
                float a = i * PI / 12;
                ring[i] = body3(s * q[1] * sinf(a), q[2] + q[3] * cosf(a), q[0]);
                if (!j || !i)
                    continue;
                bool clear = (j >= 2 && j <= 5 && i >= 3 && i <= 7) || (j == 6 && i >= 4 && i <= 7);
                Color color = clear ? glass : i > 10 ? INK : i == 9 || i == 3 ? cream : orange;
                sheet3(last[i - 1], last[i], ring[i], ring[i - 1], color);
                if (clear && (j == 4 || j == 6))
                    tube3(ring[i - 1], ring[i], .035f, INK);
                if (clear && i == 7)
                    tube3(last[i], ring[i], .029f, steel);
            }
            for (int i = 0; i <= 12; i++)
                last[i] = ring[i];
        }
        // Door rails, inset vents and emergency cross.
        tube3(body3(s * 1.08f, .67f, -.97f), body3(s * 1.08f, .67f, 1.21f), .053f, cream);
        tube3(body3(s * 1.257f, -.22f, .31f), body3(s * 1.257f, -.22f, .06f), .036f, steel);
        tube3(body3(s * 1.25f, .06f, .62f), body3(s * 1.25f, .06f, 1.21f), .083f, cream);
        tube3(body3(s * 1.25f, -.22f, .9f), body3(s * 1.25f, .35f, .9f), .086f, cream);
        for (int i = 0; i < 4; i++)
            tube3(body3(s * 1.09f, .26f, 1.46f + .085f * i),
                  body3(s * .99f, .56f, 1.44f + .085f * i), .031f, INK);
        // Curved skids and supports.
        for (int j = -1; j <= 1; j += 2) {
            tube3(body3(s * .65f, -.78f, j * 1.11f), body3(s * 1.31f, -1.51f, j * 1.11f), .071f,
                  steel);
            tube3(body3(s * 1.29f, -1.53f, j * 1.12f), body3(s * 1.29f, -1.53f, j * 1.35f), .11f,
                  INK);
        }
        tube3(body3(s * 1.3f, -1.53f, -2.1f), body3(s * 1.3f, -1.53f, 1.9f), .077f, steel);
        tube3(body3(s * 1.3f, -1.53f, -2.1f), body3(s * 1.3f, -1.26f, -2.51f), .076f, steel);
        // Engine housings and turbine exhaust.
        DrawCylinderEx(body3(s * .51f, .94f, -1.23f), body3(s * .51f, 1.01f, 1.48f), .305f, .48f,
                       12, orange);
        DrawCylinderEx(body3(s * .51f, 1.01f, 1.49f), body3(s * .54f, 1.08f, 1.95f), .375f, .255f,
                       13, steel);
        tube3(body3(s * .54f, 1.08f, 1.947f), body3(s * .54f, 1.08f, 1.99f), .21f, INK);
        tube3(body3(s * .54f, 1.08f, 1.99f), body3(s * .54f, 1.08f, 2.005f), .12f,
              lamp3(C(ff5e18)));
        DrawSphereEx(body3(s * 1.2f, -.49f, -.4f), .112f, 5, 7, lamp3(s > 0 ? SEA : ROSE));
        sheet3(body3(0, .69f, 4.65f), body3(s * 1.75f, .82f, 5.06f), body3(s * 1.75f, .85f, 5.43f),
               body3(0, .75f, 5.51f), cream);
        tube3(body3(s * 1.75f, .82f, 5.06f), body3(s * 1.75f, .85f, 5.43f), .055f, orange);
    }
    for (int j = 0; j < 11; j++) {
        float u = j / 11.f, v = (j + 1) / 11.f;
        DrawCylinderEx(body3(0, .38f + u * .51f, 2.21f + u * 4.99f),
                       body3(0, .38f + v * .51f, 2.21f + v * 4.99f), .52f - .39f * u,
                       .52f - .39f * v, 10, j == 1 || j == 2 || j == 7 || j == 9 ? cream : orange);
    }
    sheet3(body3(0, .79f, 6.32f), body3(0, 2.43f, 7.1f), body3(0, 2.48f, 7.66f),
           body3(0, .78f, 7.16f), orange);
    tube3(body3(0, 2.44f, 7.12f), body3(0, 2.48f, 7.65f), .042f, cream);
    DrawSphereEx(body3(0, 2.57f, 7.4f), .107f, 5, 8, lamp3(sinf(t * 8) > 0 ? ROSE : INK));
    tube3(body3(.19f, 1.08f, 6.98f), body3(-.34f, 1.08f, 6.98f), .089f, steel);
    rotor3(body3(-.34f, 1.08f, 6.98f), true, t);
    tube3(body3(0, .95f, 0), body3(0, 2.06f, 0), .163f, steel);
    for (int i = 0; i < 4; i++)
        tube3(body3(0, 1.42f + .13f * i, 0), body3(0, 1.49f + .13f * i, 0), .314f, INK);
    rotor3(body3(0, 2.04f, 0), false, t);
    DrawSphereEx(body3(0, -.83f, -2.19f), .23f, 6, 9, lamp3(MILK));
}
