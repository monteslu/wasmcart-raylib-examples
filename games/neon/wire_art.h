#pragma once
static void wireContact(Vector2 p, int role, float t, bool mirror) {
    Vector2 eye = mode == TITLE ? V(180.4, 51.4) : driver;
    float distance = Vector2Distance(eye, p);
    if (distance > (mirror ? 25 : 70) || distance < .42f)
        return;
    Vector2 toward = Vector2Subtract(eye, p);
    bool mobile =
        role >= 6 || (role == 3 && wire.phase == PRESS && !wire.separated && distance > 1.62);
    int k = role == 3 ? 2 : role >= 6 ? role - 6 : 0;
    float offer =
        distance < 4 && (!mobile || distance < 2.2f) ? .76f + .23f * sinf(t * 3 + role) : 0;
    Citizen actor = {.id = role * 317 + 73,
                     .role = role,
                     .gesture = offer,
                     .pos = p,
                     .coast = true,
                     .scale = role == 3   ? .953f
                              : role >= 6 ? 1.086f
                                          : 1,
                     .phase = mobile ? wire.pace[k] : t * 2.9f + role,
                     .yaw = mobile ? wire.turn[k] : atan2f(toward.x, -toward.y),
                     .velocity = mobile ? 4 : 0};
    crowdPerson(&actor, distance, mirror);
    if (distance < 19 && role >= 6) {
        lamp(P(p.x, 2.35, p.y), P(p.x, 2.18, p.y), .041, ROSE);
    }
}
// The handheld tuner is built in eye space and reflected light follows the
// player's wrist. Align the signal on its display with each pad on the lock.
static void tuner(Camera3D cam, float t) {
    Vector3 f = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    Vector3 right = Vector3Normalize(Vector3CrossProduct(f, cam.up)),
            up = Vector3CrossProduct(right, f);
    float bob = .005f * sinf(stride * 1.8f) + .002f * sinf(t * 3);
    float action = sinf(PI * Clamp(wire.stamp / 30.f, 0, 1));
    handOrigin = Vector3Add(
        cam.position, Vector3Add(Vector3Scale(f, .41f + .028f * action),
                                 Vector3Add(Vector3Scale(right, .214f + .009f * cosf(stride)),
                                            Vector3Scale(up, -.123f + bob + .052f * action))));
    handZ = Vector3Normalize(
        Vector3Add(f, Vector3Add(Vector3Scale(right, .42f), Vector3Scale(up, -.42f))));
    handX = Vector3Normalize(Vector3CrossProduct(handZ, up));
    handY = Vector3CrossProduct(handX, handZ);
    Color shell = C(21304a), strap = C(ac5824), ink = C(0c1327),
          pulse = lit(wire.alert ? ROSE : SEA);
    limb(weaponPoint(.087, -.161, -.15), weaponPoint(.026, -.071, .053), .074, .057, C(343450));
    limb(weaponPoint(.04, -.081, .028), weaponPoint(.036, -.07, .042), .061, .061, strap);
    DrawSphereEx(weaponPoint(.041, -.04, .047), .058, 11, 14, ink);
    casing(0, 0, 0, .064, .096, .019, shell);
    casing(0, .021, -.019, .055, .06, .002, ink);
    casing(.056, 0, -.017, .002, .084, .006, strap);
    casing(-.056, 0, -.017, .002, .084, .006, strap);
    limb(weaponPoint(-.038, .068, 0), weaponPoint(-.038, .152, 0), .008, .005, ink);
    limb(weaponPoint(-.038, .152, 0), weaponPoint(-.038, .164, 0), .005, .005, ROSE);
    for (int j = 0; j < 13; j++) {
        float x = (j - 6) * .007f;
        float height =
            .008f + .038f * powf(.5f + .5f * sinf(t * 6 + j * .54 + 1.55 * sinf(j * 8 + t)), 2);
        casing(x, .018, -.022, .0016, height, .001, j == 6 ? lit(MILK) : pulse);
    }
    for (int i = 0; i < 3; i++)
        casing(-.033 + i * .032, -.03, -.022, .012, .003, .001, i < wire.pins ? lit(SUN) : shell);
    for (int i = 0; i < 4; i++) {
        casing(-.036 + i * .024, -.062, -.023, .009, .013, .003, ink);
        casing(-.036 + i * .024, -.056, -.027, .005, .002, .001,
               i == wire.phase % 4 ? lit(SUN) : lit(SEA));
    }
    for (int i = 0; i < 3; i++)
        limb(weaponPoint(-.071, -.073 + .02 * i, .013), weaponPoint(-.064, -.071 + .02 * i, -.022),
             .013, .01, C(151e3b));
    limb(weaponPoint(.068, -.042, .01), weaponPoint(.035 - action * .047, -.061, -.041), .021, .014,
         ink);
}
static void newsTruck(float t) {
    if (mode != TITLE && Vector2Distance(driver, pressVan) > 85)
        return;
    coupe(pressVan.x, pressVan.y, C(15739a), false, 1, 0);
    Color steel = finishCoat(C(bdcbd8), 252);
    Vector3 base = local(0, 2.87f, .94f);
    DrawCylinderEx(local(0, 2.06f, .94f), base, .16f, .103f, 10, steel);
    Vector3 axis = Vector3Normalize(P(-.54f, .82f, .31f));
    Vector3 u = Vector3Normalize(Vector3CrossProduct(axis, P(0, 1, 0)));
    Vector3 v = Vector3CrossProduct(axis, u);
    Vector3 feed = Vector3Add(base, Vector3Scale(axis, .96f));
    Vector3 rim = {0}, last = {0};
    for (int i = 0; i <= 24; i++) {
        float a = PI * i / 12;
        Vector3 spoke = Vector3Add(Vector3Scale(u, cosf(a)), Vector3Scale(v, sinf(a)));
        Vector3 edge =
            Vector3Add(base, Vector3Add(Vector3Scale(axis, .32f), Vector3Scale(spoke, .89f)));
        Vector3 inner =
            Vector3Add(base, Vector3Add(Vector3Scale(axis, .08f), Vector3Scale(spoke, .48f)));
        if (i) {
            DrawTriangle3D(base, last, inner, steel);
            DrawTriangle3D(base, inner, last, steel);
            quad(last, rim, edge, inner, steel);
            DrawCylinderEx(rim, edge, .027f, .027f, 6, carCarbon);
            if (i % 8 == 0)
                DrawCylinderEx(edge, feed, .017f, .012f, 5, carCarbon);
        }
        rim = edge;
        last = inner;
    }
    DrawSphereEx(feed, .083f, 6, 8, lit(fmodf(t, 1) < .23f ? ROSE : SEA));
    for (int side = -1; side <= 1; side += 2) {
        float x = 1.034f * side;
        lamp(local(x, .84f, -1.4f), local(x, .84f, 1.91f), .036f, SEA);
        lamp(local(x, .77f, -.64f), local(x, .77f, 1.91f), .022f, ROSE);
    }
}
static void wireScene(Camera3D cam, float t, bool mirror) {
    Wire *w = &wire;
    wireContact(mica, 1, t, mirror);
    wireContact(kade, 2, t, mirror);
    wireContact(w->jun, 3, t, mirror);
    wireContact(broadcast, 4, t, mirror);
    wireContact(dealer, 5, t, mirror);
    for (int i = 0; i < w->alert; i++)
        wireContact(w->agents[i], 6 + i, t, mirror);
    Color navy = C(15182e), silver = C(8f9eb0);
    // Mica's independent record cart with cantilever canopy and turntable.
    ShopSide booth = {179.5, 47.7, 0, 1};
    trimBox(booth, 0, .58, 0, 2.5, 1.06, 1.24, navy);
    trimBox(booth, 0, 1.14, 0, 2.68, .1, 1.34, C(976044));
    trimBox(booth, 0, .86, .64, 2.4, .09, .05, lit(ROSE));
    for (int i = 0; i < 6; i++) {
        trimBox(booth, -.82 + i * .13, 1.37, 0, .095, .47, .46, i % 2 ? silver : navy);
    }
    for (int j = -1; j <= 1; j += 2) {
        strut(booth, j * 1.16, 0, -.46, j * 1.16, 2.83, -.46, .064, silver);
    }
    DrawCylinderEx(pavement(booth, .54, 1.19, 0), pavement(booth, .54, 1.26, 0), .38, .36, 20,
                   navy);
    trimBox(booth, 0, 2.8, 0, 4.9, .21, 2.3, C(82224c));
    trimBox(booth, 0, 2.66, 1.1, 4.87, .057, .089, lit(C(ff49a1)));
    shopName(booth, "RPM", 0, 3.71, 0, C(ff3782));
    // Scanner rig and copy station.
    Color warning = w->alert ? ROSE : SUN;
    for (int i = 0; i < 2; i++) {
        Vector2 p = poles[i], d = facing(scanner(i));
        DrawCylinderEx(P(p.x, 0, p.y), P(p.x, 3.62, p.y), .11, .079, 10, navy);
        Vector3 lens = P(p.x + d.x * .41f, 3.53, p.y + d.y * .41f);
        limb(P(p.x, 3.61, p.y), lens, .215, .18, silver);
        bool live = w->phase == SPLICE && !w->insider;
        DrawSphereEx(lens, .133, 6, 10, lit(live ? warning : SEA));
        if (!live)
            continue;
        Vector3 prev = {0};
        for (int j = -8; j <= 8; j++) {
            Vector2 a = Vector2Add(p, Vector2Scale(facing(scanner(i) + .04775f * j), 17));
            Vector3 tip = P(a.x, .05, a.y);
            if (j > -8)
                lamp(prev, tip, .032f, warning);
            if (abs(j) == 8 || j == 0) {
                lamp(lens, tip, .011f, warning);
                lamp(P(p.x, .046, p.y), tip, .019, warning);
            }
            prev = tip;
        }
    }
    float x = relay.x, z = relay.y;
    DrawCube(P(x, .91, z), 1.09, 1.82, .58, navy);
    DrawCube(P(x, 1.4, z + .277), .91, .51, .074, C(29405a));
    DrawCube(P(x, 1.05, z + .39), 1.04, .11, .49, silver);
    DrawCube(P(x, 1.78, z), 1.14, .071, .67, lit(w->phase > SPLICE ? SEA : SUN));
    for (int i = 0; i < 3; i++) {
        DrawCube(P(x - .285 + i * .285, 1.39, z + .331), .23, .27, .038,
                 lit(w->pins > i || w->phase > SPLICE ? SEA : ROSE));
    }
    for (int j = 0; j < 6; j++)
        DrawCube(P(x, .38 + j * .081, z + .301), .78, .039, .036, silver);
    // The newspaper van, fence's bike and exit marker.
    newsTruck(t);

    if (w->phase == EXTRACTION)
        pickupBeam(t);
    if (w->lure) {
        Vector2 p = w->bait;
        DrawSphereEx(P(p.x, .17, p.y), .16, 7, 10, lit(ROSE));
        DrawCircle3D(P(p.x, .061, p.y), .4 + fmodf(t * 7, 4), P(1, 0, 0), 90, lit(SUN));
    }
    if (!mirror && onWire() && !press.open)
        tuner(cam, t);
}
static void wireHud(Camera3D cam) {
    Wire *w = &wire;
    const char *names[] = {"MICA",       "KADE",      "COPY STATION", "JUN",
                           "CITY PRESS", "THE FENCE", "SAFE EXIT"};
    const char *goals[] = {"MEET MICA",  "BORROW THE BADGE", "COPY THE RECORDS", "TALK TO JUN",
                           "ESCORT JUN", "FIND THE FENCE",   "OUTRUN THE CREW"};
    bool near = wireNear(target);
    Vector2 aim = w->separated ? w->jun : target;
    Vector2 d = Vector2Subtract(aim, driver);
    float distance = Vector2Length(d);
    float angle = arc(atan2f(d.x, -d.y) - heading);
    Vector2 q = GetWorldToScreenEx(P(aim.x, 2.11, aim.y), cam, 800, 450);
    if (fabsf(angle) > .8f)
        q = V(angle < 0 ? 71 : 729, 202);
    q.x = Clamp(q.x, 79, 721);
    q.y = w->phase == EXTRACTION ? 129 : Clamp(q.y, 105, 260);
    pill(q.x - 68, q.y - 18, 136, 25, Fade(INK, .87f));
    text(TextFormat("%s  %d M", w->separated ? "JUN" : names[w->phase], (int)ceilf(distance)), q.x,
         q.y - 12, 12, SUN);
    Vector2 pointer = fabsf(angle) > .8f ? V(angle > 0 ? 1 : -1, 0) : V(0, 1);
    for (int j = -1; j <= 1; j += 2)
        line(V(q.x, q.y + 17),
             V(q.x - 8 * pointer.x + pointer.y * j * 8,
               q.y + 17 - 8 * pointer.y + pointer.x * j * 8),
             2.2, SUN);
    pill(15, 16, 255, 55, Fade(INK, .92f));
    text("THE WIRE", 142, 22, 13, SEA);
    text(w->separated ? "GO BACK FOR JUN" : goals[w->phase], 142, 41, 16, WHITE);
    pill(581, 16, 205, 55, Fade(INK, .92f));
    text(w->phase ? TextFormat("%d S   /   $%d",
                               ((difficulty == EASY     ? 8400
                                 : difficulty == EXPERT ? 4800
                                                        : 6300) -
                                w->age + 59) /
                                   60,
                               wireTake())
                  : "SUNSET STRIP",
         683, 23, 15, MILK);
    text(w->alert            ? "BEING FOLLOWED"
         : w->phase == PRESS ? TextFormat("JUN   %d M", (int)Vector2Distance(driver, w->jun))
         : w->fee            ? "BADGE ACTIVE"
                             : "OFF THE GRID",
         683, 46, 12, w->alert ? ROSE : SEA);
    if (w->phase == SPLICE && !w->insider) {
        pill(292, 20, 216, 40, INK);
        text(w->seen ? "IN CAMERA VIEW" : "EXPOSURE", 400, 25, 13, w->seen ? ROSE : SEA);
        DrawRectangle(307, 45, w->exposure * 1.55, 5, ROSE);
        if (near) {
            pill(231, 276, 338, 68, Fade(INK, .95f));
            text(w->notice ? "MISSED THE SIGNAL" : TextFormat("COPY   %d / 3", w->pins), 400, 283,
                 16, w->notice ? ROSE : MILK);
            DrawRectangle(250, 314, 300, 12, C(434a71));
            DrawRectangle(250 + 300 * (pinCenter() - pinSize()), 314, 600 * pinSize(), 12, SEA);
            DrawRectangle(247 + 300 * w->wheel, 307, 6, 25, SUN);
        }
    }
    if (w->caught) {
        pill(304, 75, 192, 31, INK);
        text("BREAK CONTACT", 400, 79, 13, ROSE);
        DrawRectangle(320, 98, 160 * danger, 4, ROSE);
    }
    for (int i = 0; i < w->alert; i++)
        DrawCircleV(marker(w->agents[i]), 3.6, ROSE);
    if (w->phase == PRESS)
        DrawCircleV(marker(w->jun), 3.6, SEA);
    const char *note = 0, *action = 0, *alt = 0;
    if (near) {
        switch (w->phase) {
        case TIPOFF:
            note = "MICA   /   Jun has proof the pier fire was a setup.";
            action = "V   Hire Kade";
            alt = "R / F   Go solo";
            break;
        case LOOKOUT:
            note = "KADE   /   My badge kills the cameras. I want $1200.";
            action = "V   Buy badge";
            break;
        case SPLICE:
            action = w->insider ? "V   Scan badge" : "V   Tap in mint";
            break;
        case WITNESS:
            note = "JUN   /   Take me to the press. Don't sell us out.";
            action = "V   Protect Jun";
            alt = "R / F   Sell files";
            break;
        case PRESS:
            if (Vector2Distance(w->jun, broadcast) > 5)
                note = "Wait for Jun to join you.";
            else
                action = "V   Go live";
            break;
        case FENCE:
            note = "FENCE   /   Deal. Those two outside? Not with me.";
            action = "V   Sell evidence";
            break;
        case EXTRACTION:
            action = "V   Slip away";
            break;
        }
    } else if (w->separated)
        note = "JUN   /   Slow down! I lost you.";
    else if (w->greet) {
        note = w->phase == LOOKOUT ? "MICA   /   Ask Kade for a badge. He owes me."
               : w->phase == SPLICE
                   ? (w->insider ? "KADE   /   Tap your badge at the terminal."
                                 : "MICA   /   Dodge the cameras. Match three signals.")
               : w->phase == PRESS ? "JUN   /   Stay within eleven meters. I'll follow."
               : w->phase == FENCE ? "JUN   /   You're handing them the only copy?"
                                   : "Lose the crew. Drop a lure and sprint to the exit.";
    }
    if ((w->phase >= PRESS || w->phase == SPLICE) && w->alert && !alt && !near)
        alt = w->lure ? "Lure active" : TextFormat("R / F   Lure x%d", w->charges);
    if (near && w->phase == SPLICE && w->alert)
        alt = "R / F   Decoy";
    if (!near && w->phase == TIPOFF && nearbyRide() >= 0) {
        pill(624,394,158,37,Fade(INK,.91f));
        cartHint(703,412,21,WC_WEST,"","Photo job");
        pill(237, 394, 385, 37, Fade(INK, .91f));
        int car = nearbyRide();
        text(car >= 31 || (!car && ride == BIKE)   ? "L1 / E   Mount motorcycle"
             : car > 0 && getaway[car - 1].present ? "L1 / E   Retrieve getaway car"
             : car                                 ? "L1 / E   Steal a vehicle for the buyer"
                                                   : "L1 / E   Take car   /   Back up for bike",
             430, 403, 14, WHITE);
    }
    if (note || action || alt) {
        pill(184, 359, 532, 77, Fade(INK, .91));
        if (note)
            text(note, 450, 370, 15, WHITE);
        if (action)
            cartHint(alt ? 320 : 450, 409, 22, WC_NORTH, "", action);
        if (alt)
            text(alt, action ? 578 : 450, 400, 15, SUN);
    }
}

// Quinn's service truck faces the water, with a folding inspection light.
static void drawBuyer(float t, bool mirror) {
    Vector2 q = V(yard.x + 2.2f, yard.y - 2.7f);
    float d = Vector2Distance(driver, q);
    if (d > 72)
        return;
    Vector2 delta = Vector2Subtract(driver, q);
    Citizen quinn = {.id = 973, .pos = q, .scale = 1.06f, .coast = true,
                     .phase = t * 2.7f, .yaw = atan2f(delta.x, -delta.y),
                     .gesture = d < 15 ? .84f + .15f * sinf(t * 4) : 0};
    crowdPerson(&quinn, d, mirror);
    float x = yard.x + 6, z = yard.y - 3;
    coupe(x, z, C(196450), false, 1, PI / 2);
    Color mint = wanted ? ROSE : C(75fbb3);
    Vector3 base = P(x - 1, 1.7, z), hinge = P(x - 1, 3.6, z);
    Vector3 light = P(x - 3.2, 3.3 + .2f * sinf(t * 2), z + 1.5f);
    DrawCylinderEx(base, hinge, .092, .066, 8, C(364268));
    DrawCylinderEx(hinge, light, .066, .044, 8, C(917781));
    DrawSphereEx(hinge, .136, 6, 8, C(ffa336));
    lamp(light, Vector3Add(light, P(0, 0, 1.3)), .105f, mint);
    for (int side = -1; side <= 1; side += 2)
        lamp(P(x - 1.7, 1.86, z + side * .65), P(x + 1.2, 1.86, z + side * .65), .044, mint);
}
