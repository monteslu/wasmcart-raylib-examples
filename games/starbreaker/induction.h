// Copper windings, a double armature and the glass insulator above the
// coolant channel. Electricity follows both live feeds to the turret eyes.
static void filament(Vector3 a, Vector3 b, int key, float t, Color c, float radius) {
    Vector3 last = a;
    for (int i = 1; i <= 17; i++) {
        float u = i / 17.f;
        float strength = .46f * sinf(PI * u);
        int n = key * 997 + (int)(t * 21) * 317 + i * 19;
        Vector3 p = Vector3Lerp(a, b, u);
        p = add(p,
                mul(P(yardHash(n) - .5f, yardHash(n + 1) - .5f, yardHash(n + 5) - .5f), strength));
        fuselage(last, p, radius, radius, lit(i % 3 ? c : MILK));
        last = p;
    }
}
static void induction(float t) {
    Boarding *r = &raid;
    if (r->p.z > -6 || r->p.z < -32)
        return;
    Color copper = C(c16536), steel = C(37445a), tip = lit(C(43faff));
    Vector3 hub = P(0, 4.47f, -21);
    fuselage(P(0, 5.99, -21), hub, .77, .49, steel);
    for (int j = 0; j < 6; j++) {
        float y = 5.33f - j * .18f;
        fuselage(P(0, y, -21), P(0, y - .11f, -21), .69, .65, j == 5 ? tip : copper);
    }
    DrawSphereEx(hub, .57, 12, 20, r->deck == 1 ? lit(SEA) : steel);
    for (int k = 0; k < 2; k++) {
        Vector3 end = emplacements[2 + k];
        bool live = r->guardBot[2 + k].hp > 0;
        float spin = t * (live ? 2.3f : .42f) * (k ? 1 : -1);
        for (int i = 0; i < 24; i++) {
            float a = spin + i * PI / 12, b = a + .249f, radius = 1.69f + .44f * k;
            Vector3 p =
                add(hub, P(radius * cosf(a), .48f * sinf(a) * (k ? 1 : -1), radius * sinf(a)));
            Vector3 q =
                add(hub, P(radius * cosf(b), .48f * sinf(b) * (k ? 1 : -1), radius * sinf(b)));
            fuselage(p, q, .118, .118, i % 6 == 0 && live ? tip : copper);
            if (i % 8 == 1) {
                Vector3 foot = Vector3Lerp(hub, p, .3f);
                fuselage(p, foot, .087, .14, steel);
                DrawSphereEx(p, .197, 6, 9, live ? tip : steel);
            }
        }
        if (live) {
            filament(hub, end, 2 + k, t, SEA, .043f);
            for (int j = 0; j < 19; j++) {
                float u = t * 2 + j * .33f;
                Vector3 a = add(end, P(1.05 * cosf(u), 1.05 * sinf(u), .84));
                Vector3 b = add(end, P(1.05 * cosf(u + .26), 1.05 * sinf(u + .26), .84));
                fuselage(a, b, .051, .03, tip);
            }
        }
    }
    if (r->deck == 1) {
        for (int i = -1; i <= 1; i += 2) {
            deckBox(i * 2.65f, .018, -20.5, .08, .032, 13, tip);
            deckBox(i * 2.8f, .018, -20.5, .046, .032, 13, copper);
        }
        float z = -20.5f + 6.5f * phaseError();
        deckBox(0, .043, z, 5.34, .045, .14, lit(fabsf(phaseError()) <= tolerance() ? SEA : SUN));
    }
    if (r->feedback) {
        for (int j = 0; j < 3; j++)
            filament(add(r->feedbackPoint, P(0, 2.2f + .16 * j, -.92f)), emplacements[r->overload],
                     30 + j, t, SEA, .056f);
    }
}
static void orbital(float t) {
    Boarding *r = &raid;
    if (r->reflected)
        filament(add(r->p, mul(r->forward, .65f)), emplacements[6], 81, t, SUN, .071);
    if (!r->salvo && !r->blastAge)
        return;
    bool fire = r->blastAge;
    Color warn = fire ? lit(SUN) : lit(ROSE);
    float x = r->strike.x, z = r->strike.z;
    deckBox(x, 5.42, z, 1.85, .29, 1.85, C(223349));
    fuselage(P(x, 5.32, z), P(x, 4.93, z), .91, .59, C(914663));
    fuselage(P(x, 4.93, z), P(x, 4.84, z), .57, .57, warn);
    float size = fire ? 1.46f * r->blastAge / 34.f : .028f;
    fuselage(P(x, .01, z), P(x, 4.84, z), size, size * .85f, fire ? lit(MILK) : warn);
    for (int i = 0; i < 38; i++) {
        float a = t * 1.35 + i * PI / 19;
        Vector3 p = P(x + strikeRadius * cosf(a), .046, z + strikeRadius * sinf(a));
        Vector3 q = P(x + strikeRadius * cosf(a + .153), .046, z + strikeRadius * sinf(a + .153));
        fuselage(p, q, .056, .053, warn);
        if (fire) {
            float v = 1 - r->blastAge / 34.f, speed = yardHash(i + 4);
            Vector3 d = P(cosf(a) * (1 + speed), 1 + 3 * yardHash(i * 12), sinf(a) * (1 + speed));
            Vector3 spark = add(P(x, .05, z), mul(d, v * 2));
            spark.y -= v * v * 3.7f;
            fuselage(spark, add(spark, mul(d, .11)), .044, .012, lit(i % 3 ? SUN : MILK));
        }
    }
}
// Fixed orientation. The round outline is the actual footprint of the strike.
static Vector2 enginePlot(Vector3 p) { return V(714 + p.x * 8, 33 + (p.z + 43) * 8); }
static void engineRadar(void) {
    Boarding *r = &raid;
    pill(649, 12, 130, 157, Fade(INK, .87f));
    DrawRectangleLinesEx((Rectangle){658, 33, 112, 120}, 1, Fade(MILK, .46f));
    Vector2 center = enginePlot(r->strike);
    if (r->salvo || r->blastAge) {
        DrawCircleV(center, strikeRadius * 8, Fade(ROSE, .43f));
        DrawRing(center, strikeRadius * 8 - 1, strikeRadius * 8 + 1, 0, 360, 32,
                 r->blastAge ? SUN : ROSE);
    }
    for (int i = 4; i < 6; i++)
        if (r->guardBot[i].hp)
            DrawCircleV(enginePlot(emplacements[i]), 6.6f, r->salvo && trapped() == i ? SUN : ROSE);
    DrawCircleV(V(714, 32), 9, r->deck == 3 ? SUN : SEA);
    Vector2 p = enginePlot(r->p);
    DrawCircleV(p, 5, WHITE);
    line(p, Vector2Add(p, V(r->forward.x * 11, r->forward.z * 11)), 3, WHITE);
    text("CORE", 714, 14, 11, MILK);
}
static void boardingPrompt(void) {
    Boarding *r = &raid;
    if (r->boom)
        return;
    if (r->p.z < -28)
        engineRadar();
    if (r->deck == 1) {
        bool synced = fabsf(phaseError()) <= tolerance();
        pill(207, 286, 386, 92, Fade(INK, .9f));
        if (!onLine()) {
            text(r->p.z > -14 ? "ENTER THE BLUE CHANNEL" : "STAND BETWEEN THE BLUE RAILS", 400, 305,
                 16, SEA);
            text("Move to the middle of the generator room", 400, 338, 14, MILK);
        } else {
            cartHint(400, 309, 24, WC_NORTH, "",
                     r->feedback && r->jam ? "Overloaded"
                     : r->jam    ? "Missed"
                     : synced    ? "Reverse now"
                                 : "Tap in the teal zone");
            pill(251, 340, 298, 9, C(424560));
            pill(400 - 149 * tolerance(), 340, 298 * tolerance(), 9, SEA);
            DrawCircle(400 + 149 * phaseError(), 344, 8, synced ? WHITE : SUN);
        }
    } else if (r->ambush && !r->salvo) {
        pill(226, 336, 348, 39, Fade(INK, .9f));
        text("FRIENDLY FIRE    +600", 400, 345, 18, SUN);
    } else if (r->salvo) {
        bool clear = Vector3Distance(r->p, r->strike) >= strikeRadius;
        bool safe = clear || r->guard > r->salvo;
        pill(237, 325, 326, 54, Fade(INK, .9f));
        text(clear ? (trapped() >= 0 ? "SENTRY IN BLAST" : "CLEAR OF STRIKE")
                  : safe ? "BARRIER READY FOR IMPACT"
                  : "STRAFE   /   L1 OR R1",
             400, 335, 16, safe ? SEA : ROSE);
        pill(263, 361, 274, 5, C(452938));
        pill(263, 361, 274 * r->salvo / warningTime(), 5, safe ? SEA : ROSE);
    }
    if (r->deck == 2 && r->p.z < -28 && !r->salvo && !r->ambush && !r->blastAge) {
        pill(206, 345, 388, 36, Fade(INK, .9f));
        text("Lure the strike onto a sentry", 400, 354, 16, SUN);
    }
    if (r->reflected) {
        pill(285, 64, 230, 36, Fade(INK, .9f));
        text("RETURNED   +250", 400, 72, 18, SUN);
    }
}
