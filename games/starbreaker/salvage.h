#pragma once
// The cradle, pilot and glass share a roll axis pointing toward the recovery ship.
static void capsule(int id) {
    Vector3 center = retrieval.pod[id];
    Vector3 forward = unit(sub(ship, center));
    Vector3 right = unit(Vector3CrossProduct(P(0, 1, 0), forward));
    Vector3 up = Vector3CrossProduct(forward, right);
    float a = (id ? -.39f : .42f) + .17f * sinf(tick * .047f);
    Vector3 x = add(mul(right, cosf(a)), mul(up, sinf(a)));
    Vector3 y = Vector3CrossProduct(forward, x);
#define POD(u, v, w) add(center, add(mul(x, u), add(mul(y, v), mul(forward, w))))
    Color paint = id ? C(f0ad27) : C(ff5c12), dark = C(1e2434), trim = C(c5dbde),
          lamp = lit(C(63ffcb));
    fuselage(POD(0, -1.84f, 0), POD(0, -.47f, 0), .49f, 1.03f, paint);
    fuselage(POD(0, -1.65f, 0), POD(0, -1.48f, 0), .66f, .75f, trim);
    fuselage(POD(0, -.65f, 0), POD(0, -.38f, 0), 1.06f, 1.04f, dark);
    fuselage(POD(0, -.39f, 0), POD(0, -.29f, 0), 1.01f, 1.01f, lamp);
    fuselage(POD(0, 1.17f, 0), POD(0, 1.53f, 0), .91f, .61f, paint);
    fuselage(POD(0, 1.54f, 0), POD(0, 1.65f, 0), .54f, .48f, dark);
    DrawSphereEx(POD(0, 1.72f, 0), .23f, 8, 12, lit(sinf(tick * .27f) > 0 ? WHITE : ROSE));
    // Seat, flight suit and mirrored visor.
    fuselage(POD(0, -.3f, -.34f), POD(0, 1.14f, -.37f), .69f, .53f, dark);
    DrawSphereEx(POD(0, -.16f, .32f), .47f, 9, 14, paint);
    DrawSphereEx(POD(0, .47f, .22f), .45f, 12, 16, trim);
    DrawSphereEx(POD(0, .48f, .42f), .369f, 12, 16, C(102838));
    fuselage(POD(-.22f, .54f, .72f), POD(.21f, .61f, .73f), .048f, .016f, lamp);
    for (int i = -1; i <= 1; i += 2) {
        fuselage(POD(i * .91f, -.37f, 0), POD(i * .77f, 1.2f, 0), .138f, .107f, trim);
        fuselage(POD(i * 1.02f, -1.21f, -.12f), POD(i * 1.14f, .29f, -.12f), .2f, .26f, dark);
        fuselage(POD(i * 1.04f, -.86f, -.12f), POD(i * 1.17f, .14f, -.12f), .25f, .29f, paint);
        fuselage(POD(i * 1.06f, -1.24f, -.12f), POD(i * 1.08f, -1.85f, -.12f), .14f, .01f,
                 lit(C(54c4ff)));
    }
    DrawSphereEx(POD(0, .34f, .01f), .96f, 16, 24, (Color){54, 145, 177, 197});
#undef POD
}
static void recoveryScene(bool pilot) {
    Retrieval r = retrieval;
    Drone wreckage = bots[0];
    wreckage.flash = 0;
    wreckage.fire = 120;
    carrier(wreckage);
    Vector3 facing = unit(sub(ship, wreck()));
    Vector3 across = unit(Vector3CrossProduct(P(0, 1, 0), facing));
    Vector3 up = Vector3CrossProduct(facing, across);
    Vector3 hub = add(wreck(), mul(facing, 7.62f));
    // The magnetic collar projects beyond the damaged nose.
    Vector3 throat = sub(hub, mul(facing, 2.24f));
    fuselage(wreck(), throat, 2.04f, 2.64f, C(14152b));
    // Recessed pressure door with a lit diagonal seal on each leaf.
    for (int side = -1; side <= 1; side += 2) {
        Vector3 seam = add(throat, mul(facing, .027f));
        Vector3 outer = add(seam, mul(across, 1.18f * side));
        fuselage(sub(outer, up), add(outer, up), .109f, .109f, C(b59672));
        for (int h = -1; h <= 1; h += 2)
            fuselage(add(seam, mul(up, h * .24f)), add(outer, mul(up, h * .89f)), .06f, .045f,
                     lit(ROSE));
    }
    float iris = Clamp((r.latch - 6) / 30.f, 0, 1);
    for (int k = 0; k < 32; k++) {
        float a = k * PI / 16, b = (k + 1) * PI / 16;
        Vector3 u = add(mul(across, cosf(a)), mul(up, sinf(a)));
        Vector3 v = add(mul(across, cosf(b)), mul(up, sinf(b)));
        Vector3 left = add(hub, mul(u, 2.44f)), right = add(hub, mul(v, 2.44f));
        Vector3 back = add(throat, mul(u, 1.94f)), edge = add(throat, mul(v, 1.94f));
        tri(left, right, edge, C(3f506a));
        tri(left, edge, back, C(3f506a));
        if (k % 4 == 0)
            fuselage(left, back, .043f, .065f, lit(SEA));
        if (k % 8 < 6)
            fuselage(back, edge, .075f, .075f, lit(C(f88c35)));
        Vector3 mid = add(hub, mul(facing, .035f));
        Vector3 q = add(mid, mul(u, iris * 2.42f + .01f)),
                w = add(mid, mul(v, iris * 2.42f + .01f));
        Color plate = k % 4 < 2 ? C(405066) : C(262032);
        tri(left, right, q, plate);
        tri(q, right, w, plate);
        fuselage(q, w, .038f, .038f, lit(r.latch ? SEA : ROSE));
    }
    for (int i = 0; i < 16; i++) {
        float a = i * PI / 8 + .008f * tick;
        Vector3 arm = add(mul(across, cosf(a)), mul(up, sinf(a)));
        Vector3 foot = add(hub, mul(arm, 2.67f));
        Vector3 tip = add(foot, mul(facing, .45f + .018f * r.latch));
        fuselage(sub(foot, mul(facing, 1.96f)), tip, .47f, .41f, i % 4 ? C(566279) : C(e37b27));
        fuselage(tip, sub(tip, mul(arm, .58f)), .12f, .098f, lit(r.latch ? SEA : SUN));
        Vector3 hook = add(hub, mul(arm, .23f + 2.18f * iris));
        fuselage(foot, hook, .29f, .042f, C(242137));
        fuselage(hook, add(hook, mul(facing, .073f)), .067f, .055f, lit(SUN));
    }
    for (int i = 0; i < 57; i++) {
        float f = fmodf(tick * (.004f + .014f * yardHash(i + 76)) + yardHash(i * 3), 1);
        Vector3 source = add(wreck(), add(mul(across, i % 3 ? 5.6f : -6.2f), mul(facing, 3.8f)));
        Vector3 d = P(yardHash(i + 17) - .5f, yardHash(i + 99), yardHash(6 * i) - .5f);
        Vector3 head = add(source, mul(d, 13 * f));
        fuselage(head, sub(head, mul(d, .85f)), .033f, .004f, lit(i % 3 ? C(ff633a) : SUN));
    }
    for (int i = 0; i < 2; i++)
        if (!r.rescued[i] && r.fuel)
            capsule(i);
    if (!r.latch && r.tow < 0)
        return;
    Vector3 to = r.latch ? hub : r.pod[r.tow];
    for (int side = -1; side <= 1; side += 2) {
        Vector3 root = add(ship, add(mul(starboard, side * (pilot ? 1.56f : 2.1f)),
                                     mul(vertical, pilot ? -.58f : 0)));
        Vector3 end = add(to, mul(starboard, side * (r.latch ? 1.88f : .77f)));
        Vector3 last = root;
        for (int j = 1; j <= 36; j++) {
            float u = j / 36.f, a = u * 14 - tick * .27f + side * PI * .5f, w = sinf(PI * u) * .49f;
            Vector3 p = add(Vector3Lerp(root, end, u),
                            add(mul(starboard, w * cosf(a)), mul(vertical, w * sinf(a))));
            fuselage(last, p, .04f, .043f, lit(side > 0 ? SEA : C(64abff)));
            if (j % 9 == (tick / 2) % 9)
                DrawSphereEx(p, .118f, 6, 9, lit(MILK));
            last = p;
        }
    }
}
static void recoveryHud(Camera3D cam, Vector3 look, Vector3 right, Vector3 head) {
    Retrieval r = retrieval;
    for (int j = 0; j < 3; j++) {
        if (j < 2 && (r.rescued[j] || !r.fuel))
            continue;
        Vector3 p = j == 2 ? wreck() : r.pod[j];
        if (firstPerson) {
            Vector3 d = sub(p, ship);
            Vector2 scope =
                Vector2ClampValue(V(dot3(d, starboard), d.z * cosf(yaw) - d.x * sinf(yaw)), 0, 31);
            DrawCircleV(Vector2Add(V(147, 404), scope), 3, j == 2 ? SUN : SEA);
        }
        if (j == 2 && r.tow >= 0)
            continue;
        Vector3 delta = sub(p, cam.position);
        float depth = dot3(delta, look);
        Vector2 q = depth > .1f ? GetWorldToScreenEx(p, cam, 800, 450) : V(-1, -1);
        Color col = j == 2 ? SUN : SEA;
        if (q.x < 53 || q.x > 747 || q.y < 89 || q.y > 329) {
            Vector2 v = Vector2Normalize(V(dot3(delta, right), -dot3(delta, head)));
            if (Vector2Length(v) < .1f)
                v = V(1, 0);
            q = V(400 + 228 * v.x, 210 + 112 * v.y);
            Vector2 foot = Vector2Subtract(q, Vector2Scale(v, 13)), perp = V(v.y * 6, -v.x * 6);
            line(q, Vector2Add(foot, perp), 3, col);
            line(q, Vector2Subtract(foot, perp), 3, col);
        } else {
            float radius = Clamp((j == 2 ? 1680 : 760) / depth, 20, 65);
            for (int k = 0; k < 4; k++)
                DrawRing(q, radius, radius + 1.8f, 90 * k + 31, 90 * k + 59, 8, col);
            q.y = Clamp(q.y - radius - 14, 79, 320);
        }
        if (j < 2 && dot3(delta, look) > .01f && r.tow == j)
            q.y = Clamp(213 - 1560 / fmaxf(depth, 1), 80, 185);
        pill(q.x - 39, q.y - 10, 78, 20, Fade(INK, .85f));
        text(TextFormat("%s %dM", j == 2 ? "BAY" : "SOS", (int)Vector3Distance(ship, p)), q.x,
             q.y - 6, 12, col);
    }
    pill(202, 14, 396, 49, Fade(INK, .9f));
    text(r.latch      ? "DOCKING"
         : r.tow >= 0 ? "REELING IN"
         : r.notice   ? "PILOT SAFE   +750"
                      : "FLAGSHIP DISABLED",
         400, 20, 17, WHITE);
    text(rescued() == 2 ? "BOTH PILOTS SAFE    /    +2 SUIT"
         : r.fuel ? TextFormat("PILOTS   %d / 2       POD LIFE   %.1f S", rescued(), r.fuel / 60.f)
                  : "RESCUE WINDOW CLOSED",
         400, 42, 13, SEA);
    DrawCircleLines(400, 225, 8, WHITE);
    DrawCircle(400, 225, 1.8f, WHITE);
    if (r.latch)
        DrawRing(V(400, 225), 15, 18, -90, -90 + 360 * fminf(1, r.latch / 46.f), 40, SEA);
    pill(156, 337, 488, 44, Fade(INK, .92f));
    if (!r.latch && r.tow < 0 && r.fuel && rescued() < 2) {
        pill(230, 66, 340, 25, Fade(INK, .84f));
        cartHint(400, 79, 18, WC_WEST, "", "Aim at SOS and hold Z for +1 suit");
    }
    if (!r.armed)
        text("Release fire to switch to tractor beam", 400, 351, 15, WHITE);
    else if (r.tow >= 0 || nearestPod() >= 0)
        cartHint(400, 359, 22, WC_WEST, "", "Hold Z   /   Pull pilot aboard");
    else if (canReach(wreck(), .938f))
        cartHint(400, 359, 22, WC_SOUTH, "", "Hold Space   /   Grapple bay");
    else if (covered(ship, wreck()))
        text("Bay obstructed   /   Climb or circle the tower", 400, 351, 14, SUN);
    else if (Vector3Distance(ship, wreck()) >= 55)
        text("R1 or W to close within 55 m", 400, 351, 14, MILK);
    else
        cartHint(400, 359, 22, WC_EAST, "", "Hold X to face the bay");
}
