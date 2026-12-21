#pragma once
// Supply, return and motor housings on the front of the loading platform.
static void apron(float t) {
    Color iron = C(283247), brass = C(c77c3b);
    Color light = emissive(((Color[]){C(ff6d23), C(37cfd8), C(f16b94), C(9a60e2)})[stage]);
    DrawCube(P(0, -.62f, 1.25f), 18.93f, .92f, .14f, C(151926));
    DrawCube(P(0, -.14f, 1.27f), 19, .072f, .12f, brass);
    float port = stage == 0 ? -4.9f : stage == 1 ? 4.4f : stage == 2 ? -3.5f : 5.7f;
    for (int s = -1; s <= 1; s += 2) {
        float end = s * 9.3f, near = port + s * .78f;
        conduit(P(near, -.47f, 1.45f), P(end, -.47f, 1.45f), .187f, iron);
        bar(P(near, -.70f, 1.42f), P(end, -.70f, 1.42f), .052f, light);
        float u = near + .32f * (end - near), v = near + .73f * (end - near);
        DrawCube(P((u + v) / 2, -.67f, 1.69f), fabsf(u - v), .65f, .14f, iron);
        bar(P(u, -.48f, 1.77f), P(v, -.48f, 1.77f), .027f, brass);
        for (int j = 0; j < 3; j++) {
            float l = .13f + .042f * sinf(j * 1.756f + t * .047f);
            DrawCube(P(u + s * (.31f + j * .24f), -.79f + l * .5f, 1.78f), .11f, l, .044f, light);
        }
    }
    Vector3 hub = P(port, -.57f, 1.48f);
    bar(hub, add(hub, P(0, 0, .47f)), .54f, iron);
    band(hub, .44f, .5f, .043f, brass);
    for (int i = 0; i < 5; i++) {
        float a = t * .037f + i * PI * .4f;
        bar(radial(hub, .1f, a, .5f), radial(hub, .36f, a + .55f, .5f), .047f, light);
    }
    bar(add(hub, P(0, 0, .5f)), add(hub, P(0, 0, .56f)), .12f, brass);
}
static void panelDetail(Vector3 p, int n) {
    unsigned design = (unsigned)(slag(151 + stage * 71 + n) * 100000);
    int type = fittings[n];
    float sign = design & 16 ? -1 : 1;
    Color edge = design & 32 ? C(c18347) : C(93a5b3);
    if (type == 0) {
        Vector3 fan = add(p, P(sign * .053f, 0, .12f));
        bar(fan, add(fan, P(0, 0, .055f)), .341f, C(172032));
        for (int j = 0; j < 5; j++) {
            float a = .4f * PI * j + tick * .041f * sign;
            bar(radial(fan, .06f, a, .08f), radial(fan, .29f, a + .59f, .08f), .051f, edge);
        }
        bar(add(fan, P(0, 0, .08f)), add(fan, P(0, 0, .13f)), .09f, C(465469));
    } else if (type == 1) {
        Vector3 dial = add(p, P(sign * .08f, .06f, .16f));
        bar(dial, add(dial, P(0, 0, .03f)), .26f, INK);
        bar(dial, add(dial, P(0, 0, .04f)), .194f, C(bba78c));
        bar(add(dial, P(0, 0, .06f)),
            radial(dial, .18f, 1.6f + 1.24f * sinf(n + .036f * tick), .06f), .027f, C(340a14));
    } else if (type == 2) {
        DrawCube(add(p, P(.015f, .14f, .12f)), .57f, .26f, .06f, C(1c2334));
        for (int k = 0; k < 4; k++) {
            float h = .071f + .116f * slag(n * 9 + k);
            DrawCube(add(p, P(-.167f + k * .12f, .058f + h * .5f, .17f)), .068f, h, .05f,
                     k == 3 ? edge : C(516448));
        }
    } else if (type == 3) {
        for (int j = 0; j < 2; j++) {
            float x = sign * (j ? .26f : .01f), y = .09f * j;
            Vector3 bend = add(p, P(x, y, .15f));
            bar(add(p, P(x, -.39f, .15f)), bend, .069f, edge);
            bar(bend, add(p, P(x - .19f * sign, y + .23f, .15f)), .071f, edge);
            bar(add(p, P(x, -.31f, .15f)), add(p, P(x, -.23f, .15f)), .09f, C(262939));
        }
    } else if (type == 4) {
        bar(add(p, P(.41f * sign, -.42f, .12f)), add(p, P(-.41f * sign, .42f, .12f)), .074f, edge);
    } else if (type == 5) {
        float offset = sign * .22f;
        DrawCube(add(p, P(offset, 0, .12f)), .14f, .73f, .08f, C(333442));
        DrawCube(add(p, P(offset, .05f, .17f)), .08f, .31f, .05f, edge);
    } else if (type == 6) {
        Vector3 pivot = add(p, P(-.24f * sign, -.12f, .18f));
        bar(pivot, add(pivot, P(.47f * sign, .26f, .02f)), .072f, INK);
        bar(pivot, add(pivot, P(0, 0, .066f)), .128f, edge);
    } else if (type == 7) {
        float offset = sign * .15f;
        DrawCube(add(p, P(offset, 0, .12f)), .53f, .51f, .06f, INK);
        for (int j = -1; j <= 1; j++)
            DrawCube(add(p, P(offset, .136f * j, .16f)), .42f, .047f, .045f, edge);
    }
}
static void powderCell(Vector3 p) {
    // A triangular charge cradle remains distinguishable from the round reactor in grayscale.
    Color copper = C(dc7c25), hot = emissive(C(ff681c));
    for (int i = 0; i < 3; i++) {
        float a = PI * .5f + i * PI * 2 / 3;
        Vector3 from = radial(p, .48f, a, .14f), to = radial(p, .48f, a + PI * 2 / 3, .14f);
        bar(from, to, .081f, INK);
        from.z += .076f;
        to.z += .076f;
        bar(from, to, .039f, hot);
        bar(from, add(from, P(0, 0, .08f)), .066f, copper);
    }
    DrawSphereEx(add(p, P(0, 0, .18f)), .174f, 10, 15, hot);
}
