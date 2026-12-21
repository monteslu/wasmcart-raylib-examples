#pragma once
// Garage preview uses the street meshes and road reflection pass.
static void showroom(bool mirror) {
    float spin = .97f + age * .011f;
    Color pink = C(ff45a1);
    for (int s = -1; s <= 1; s += 2) {
        Color strip = s > 0 ? pink : SEA;
        Vector3 foot = P(s * 4, .05f, -3.2f), bend = P(s * 2.85f, 3.54f, -3.2f);
        lamp(foot, bend, .22f, C(191d3a));
        lamp(P(s * 3.87f, .05f, -3.04f), P(s * 2.72f, 3.54f, -3.04f), .055f, strip);
        lamp(bend, P(0, 3.54f, -3.2f), .09f, strip);
        lamp(P(s * 4, .12f, -3), P(s * 4, .12f, 4.1f), .042f, strip);
    }
    for (int i = 0; i < 72; i++) {
        float a = i * PI / 36, b = a + PI / 36;
        lamp(P(2.75f * cosf(a), .07f, 2.75f * sinf(a)),
             P(2.75f * cosf(b), .07f, 2.75f * sinf(b)), .022f, i > 35 ? pink : SEA);
    }
    if (choice == 1)
        motorbike(0, 0, spin, false);
    else
        coupe(0, 0, choice == 0 ? C(483687) : carPalette[(CUSTOM - 1) % 5], true, choice, spin);
}
static Vector2 chart(Vector2 p) { return V(217 + .81f * p.x, 223 + .81f * p.y); }
static void chartView(void) {
    pill(25, 32, 384, 382, Fade(C(0b2940), .98f));
    DrawRectangleRounded((Rectangle){49, 55, 336, 336}, .17f, 9, C(102236));
    for (int z = -3; z < 3; z++)
        for (int x = -3; x < 3; x++) {
            Vector2 center = chart(V(x * 64 + 32, z * 64 + 32));
            int key = 6 * (z + 3) + x + 3;
            float u = center.x - 19, v = center.y - 19;
            if (plaza(x, z)) {
                DrawRectangle(u, v, 38, 38, C(125450));
                for (int j = 0; j < 13; j++) {
                    int k = key * 39 + j * 3;
                    DrawCircleV(V(u + 5 + 28 * seed(k), v + 5 + 28 * seed(k + 1)),
                                2 + 4 * seed(k + 2), C(197166));
                }
                Color path = C(78a88d);
                if (x == -3) {
                    DrawRing(center, 10, 12, 0, 360, 32, path);
                    DrawCircleV(center, 7, C(28849c));
                    line(V(u, v + 19), V(u + 8, v + 19), 2, path);
                } else if (z == 2) {
                    DrawEllipse(u + 15, v + 23, 13, 7, C(28849c));
                    line(V(u + 19, v + 3), V(u + 19, v + 22), 3, path);
                } else if (x == 2) {
                    line(V(u + 8, v), V(u + 8, v + 28), 2, path);
                    line(V(u + 8, v + 28), V(u + 38, v + 28), 2, path);
                } else if (z == 1) {
                    line(V(u, v + 38), V(u + 38, v), 2, path);
                } else if (x == 1) {
                    line(V(u, v + 7), V(u + 38, v + 31), 2, path);
                    line(center, V(u + 28, v), 2, path);
                } else {
                    DrawRing(V(u, v + 38), 22, 24, 270, 360, 18, path);
                }
                continue;
            }
            Color base = ColorLerp(C(382553), C(254e6a), seed(key));
            int rows = 1 + (int)(3 * seed(key + 38));
            for (int j = 0; j < rows; j++) {
                int k = key * 31 + j * 9;
                float h = 40.f / rows, w = 9 + 17 * seed(k + 45);
                for (int n = 0; n < 2; n++) {
                    float dx = u + (n ? w : 0), dz = v + j * h;
                    float span = (n ? 40 - w : w) - 2;
                    float depth = h * (.77f + .23f * seed(k + n + 63)) - 1;
                    Color roof = ColorBrightness(base, .16f * seed(k + n + 77));
                    DrawRectangle(dx, dz, span, depth, roof);
                    DrawRectangle(dx, dz, span, 1, ColorBrightness(roof, .22f));
                    if (span > 16 && depth > 13)
                        DrawRectangle(dx + 3, dz + 3, span * .48f, depth * .55f, base);
                }
            }
        }
    for (int i = -3; i <= 3; i++) {
        Color road = i == 0 ? C(efa46a) : C(709ab3);
        line(chart(V(i * 64, -192)), chart(V(i * 64, 192)), 2, road);
        line(chart(V(-192, i * 64)), chart(V(192, i * 64)), 2, road);
    }
    Vector2 from = chart(driver);
    drawDirections(stopAt(choice), chart, 4);
    for (int i = 0; i < 7; i++) {
        Vector2 p = chart(stopAt(i));
        if (i == 3 || i == 4 || i == 6) {
            Vector2 label = Vector2Add(p, i == 3 ? V(-16,-16) : i == 6 ? V(-25,4) : V(18,1));
            line(p, label, 1, MILK);
            p = label;
        }
        DrawCircleV(p, 10, INK);
        DrawCircleV(p, 8, choice == i ? SUN : i < 3 ? ROSE : SEA);
        text(TextFormat("%d", i+1), p.x, p.y - 6, 12, INK);
    }
    for (int i = 0; i < 28; i++)
        if (getaway[i].present) {
            Vector2 p = chart(getaway[i].pos);
            DrawCircleV(p, 6, INK);
            DrawCircleV(p, 4, C(ff943e));
        }
    if (hotCar())
        DrawCircleV(chart(homeCar), 4, SEA);
    if (walking)
        DrawCircleV(chart(parked), 4, SEA);
    for (int i = 0; i < squad(); i++)
        DrawCircleV(chart(patrol[i]), 5, ROSE);
    DrawCircleV(from, 6, INK);
    DrawCircleV(from, 4, WHITE);
    line(from, Vector2Add(from, Vector2Scale(facing(heading), 11)), 3, WHITE);
    text("WEST KEYS", 108, 173, 11, MILK);
    text("HIGHLINE", 216, 119, 11, MILK);
    text("GLASS MILE", 271, 222, 11, MILK);
    text("PORT CORAL", 217, 40, 13, SEA);
    text("N", 394, 54, 14, WHITE);
    text("YOU   WHITE     CAR   MINT     GETAWAY   ORANGE", 217, 392, 12, MILK);
}
static void cityPanel(void) {
    if (!tab) {
        DrawRectangle(0, 0, 800, 450, Fade(INK, .55f));
        chartView();
    } else {
        DrawRectangleGradientV(0, 0, 420, 130, INK, Fade(INK, 0));
        seriesLeft("QUINN'S GARAGE", 31, 27, 20, 2, SEA);
        seriesLeft(models[choice], 29, 52, 35, 0, WHITE);
        pill(86, 373, 258, 35, Fade(INK, .85f));
        text((const char *[]){"GT    /    108 KM/H", "MOTO    /    140 KM/H", "V8    /    122 KM/H"}[choice],
             215, 382, 16, MILK);
    }
    pill(426, 22, 350, 405, Fade(C(080e20), .97f));
    seriesLeft("PORT   /   07", 448, 42, 14, 1, ROSE);
    text(TextFormat("$%d", wallet), 694, 38, 21, SEA);
    pill(446 + tab*155, 74, 155, 32, SEA);
    text("JOBS", 523, 82, 16, tab ? WHITE : INK);
    text("GARAGE", 678, 82, 16, tab ? INK : WHITE);
    for (int i = 0; i < (tab ? 3 : 7); i++) {
        int y = 114 + (tab ? 60 : 28) * i;
        Color ink = i == choice ? INK : MILK;
        pill(446, y, 310, tab ? 53 : 25, i == choice ? SUN : C(17243c));
        seriesLeft(tab ? models[i] : TextFormat("%d   %s", i+1, stops[i]), 457, y+6, 15, 1, ink);
        text(tab ? vehicleOwned(i) ? "OWNED" : TextFormat("$%d", prices[i])
                 : TextFormat("%d M", (int)Vector2Distance(driver, stopAt(i))), 711, y+6, 14, ink);
        if (tab)
            seriesLeft((const char *[]){"Your original coupe", "Fast starts and tight corners",
                       "More top speed and a loose rear axle"}[i], 457, y+28, 12, 1, ink);
    }
    const char *help[] = {"Raid on foot    /    $2500", "Raid on foot    /    $4250",
                          "Raid on foot    /    $6000", "Meet Mica at the record stand",
                          "Arrive in your own ride    /    $4500", "Sell a stolen vehicle at the docks",
                          "Enter on foot    /    Up to $8300"};
    label(message ? message : tab ? "Delivery requires a quiet street" : help[choice],
          601, 322, 310, 15, SEA);
    cartHint(601, 354, 20, WC_DPAD, "", "Left / right tabs     Up / down select");
    cartHint(525, 394, 22, WC_SOUTH, "", tab ? vehicleOwned(choice) ? "Deliver" : "Buy + deliver" : "Set route");
    cartHint(689, 394, 22, WC_EAST, "", "Resume");
}
