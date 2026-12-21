#pragma once
static void drawCrane(void) {
    Vector3 load = crane.p;
    Color copper = C(faa043), steel = C(56758a), glow = emissive(C(ff8026));
    if (!crane.flying) {
        Vector3 head = P(aim.x, 8.37f, 2.45f);
        Vector3 clamp = add(load, P(0, .72f, 0));
        DrawCube(head, 1.71f, .49f, .91f, steel);
        for (int s = -1; s <= 1; s += 2) {
            Vector3 winch = add(head, P(s * .49f, -.22f, 0));
            bar(winch, add(winch, P(0, 0, .61f)), .25f, copper);
            bar(add(winch, P(0, 0, .61f)), add(winch, P(0, 0, .67f)), .13f, glow);
            for (int k = -1; k <= 1; k += 2) {
                Vector3 a = add(winch, P(.066f * k, 0, 0));
                Vector3 b = add(clamp, P(.29f * s + .041f * k, 0, 0));
                bar(a, b, .022f, steel);
            }
            Vector3 elbow = add(load, P(.62f * s, .34f, 0));
            bar(clamp, elbow, .11f, copper);
            bar(elbow, add(load, P(s * .54f, -.17f, 0)), .083f, steel);
            bar(elbow, add(elbow, P(0, 0, .12f)), .089f, glow);
        }
        DrawCube(clamp, .97f, .18f, .44f, C(3f3943));
        DrawCube(add(clamp, P(0, 0, .23f)), .8f, .052f, .042f, emissive(SEA));
    }
    bar(add(load, P(0, 0, -.37f)), add(load, P(0, 0, .34f)), .47f, C(352637));
    band(load, .414f, .356f, .048f, copper);
    band(load, .313f, .364f, .026f, glow);
    DrawSphereEx(add(load, P(0, 0, .39f)), .23f, 12, 20, glow);
    for (int i = 0; i < 6; i++) {
        float a = PI * i / 3 + tick * .062f;
        bar(radial(load, .31f, a, .39f), radial(load, .47f, a + .22f, .39f), .04f, steel);
    }
    for (int i = 0; i < 22; i++) {
        float u = fmodf(tick * .058f + slag(i), 1), a = i * 2.41f;
        Vector3 p = radial(load, .28f + u * u * .69f, a, .47f);
        p.y += u * (.5f + slag(i + 3));
        bar(p, add(p, P(.08f * cosf(a), .11f, .02f)), .019f, emissive(i % 3 ? SUN : MILK));
    }
}
static void craneHud(Camera3D cam) {
    if (!crane.carrying && (!powderLeft() || flight || squeeze || !rounds || !reactors))
        return;
    if (crane.carrying) {
        Vector3 p = landingPoint();
        p.z = .81f;
        Vector2 q = GetWorldToScreenEx(p, cam, 800, 450);
        float radius =
            Vector2Distance(q, GetWorldToScreenEx(add(p, P(2.54f, 0, 0)), cam, 800, 450));
        DrawRing(q, radius - 1.9f, radius + 1, 0, 360, 80, Fade(INK, .74f));
        DrawRing(q, radius - 1, radius + .53f, 0, 360, 80, SUN);
        for (int j = -1; j <= 1; j += 2)
            line(Vector2Add(q, V(6 * j, 0)), Vector2Add(q, V(16 * j, 0)), 2, SUN);
        if (crane.flying)
            return;
    }
    pill(17, 350, 180, 31, Fade(INK, .91f));
    wcHint(107, 365, 20, WC_WEST, "",
           crane.carrying      ? "Release to throw"
           : powderNear() >= 0 ? "Hold to lift"
                               : "Aim at powder");
}
