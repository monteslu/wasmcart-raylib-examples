#pragma once
// Coastal light rail stays on the seaward side of the carriageway. The
// service dwells briefly at Pier Market before heading up the waterfront.
static void coastLine(float t) {
    if (driver.x < 68)
        return;
    Color steel = C(343c54), navy = C(11162c), gold = lit(C(ffad43)), cyan = lit(C(50eaf5));
    float x = 201.8f;
    DrawCube(P(x, 11.7, 0), 2.37, .87, 408, steel);
    for (int side = -1; side <= 1; side += 2) {
        DrawCube(P(x + side * 1.28, 11.44, 0), .35, .39, 408, navy);
        DrawCube(P(x + side * 1.46, 11.53, 0), .042, .093, 408, cyan);
        DrawCube(P(x + side * .77, 12.24, 0), .12, .21, 408, steel);
    }
    static const float posts[] = {-197, -155, -103, -67, -31, 8, 47, 81, 99, 139, 173, 201};
    for (int i = 0; i < 12; i++) {
        float z = posts[i];
        if (fabsf(z - driver.y) > 115)
            continue;
        DrawCube(P(203.25, 5.55, z), .79, 11.23, 1.14, steel);
        DrawCube(P(203.25, 1.2, z), 1.26, 2.34, 1.68, navy);
        DrawCube(P(203.25, 2.16, z), 1.32, .16, 1.72, i % 3 ? gold : cyan);
        DrawCube(P(201.88, 10.88, z), 4.24, .8, 1.36, steel);
        DrawCylinderEx(P(203.23, 7.6, z), P(200.17, 10.93, z), .33, .52, 6, steel);
        if (fabsf(z - driver.y) < 63) {
            DrawCube(P(200.27, 10.43, z), .68, .13, .82, lit(MILK));
            lamp(P(202.81, 3.1, z + .61), P(202.81, 8.73, z + .61), .047, i % 3 ? SUN : SEA);
        }
    }
    // A real skyline window above the fish market. Slender cantilevers let
    // riders see out past the quay, with the lower street open to traffic.
    if (fabsf(driver.y - 90) < 128) {
        DrawCube(P(206, 12, 90), 5, .52, 29, navy);
        DrawCube(P(206, 14.05, 90), 4.68, 3.82, 26, marinaGlass(96));
        DrawCube(P(204.1, 16.37, 90), 10, .61, 30, steel);
        DrawCube(P(199.08, 16.44, 90), .15, .21, 30, gold);
        DrawCube(P(204, 12.36, 90), .1, .19, 29, gold);
        ShopSide s = {206.3, 105, 0, 1};
        trimBox(s, 0, 15, 0, 5.35, 2.48, .52, navy);
        shopName(s, "BAY", 0, 15, .32, C(ff8752));
        for (int j = -1; j <= 1; j += 2) {
            float z = 90 + j * 11;
            DrawCube(P(207, 6, z), 1.84, 12, 1.47, steel);
            DrawCube(P(207, 8, z), 2.05, .49, 1.63, gold);
        }
    }
    float phase = fmodf(t + 4.4f, 56);
    float z = phase < 8    ? 131 + 50 * cosf(phase * PI / 8)
              : phase < 11 ? 81
              : phase < 31 ? -56 + 137 * cosf((phase - 11) * PI / 20)
              : phase < 32 ? -193
              : phase < 55 ? -6 - 187 * cosf((phase - 32) * PI / 23)
                           : 181;
    if (fabsf(z - driver.y) > 124)
        return;
    int front = phase < 32 ? 0 : 1;
    for (int i = 0; i < 2; i++) {
        float center = z + i * 15;
        DrawCube(P(x, 13.87, center), 3.1, 2.74, 14.67, steel);
        DrawCube(P(x, 14.17, center), 3.27, 1.19, 14.74, navy);
        DrawCube(P(x, 13.28, center), 3.34, .12, 14.84, lit(i ? ROSE : SUN));
        DrawCube(P(x, 15.42, center), 2.49, .42, 9.14, navy);
        for (int j = -3; j <= 3; j++) {
            float a = center + 1.96 * j;
            DrawCube(P(x, 14.19, a), 3.32, .88, 1.72,
                     lit(seed(i * 73 + 12 * j) > .53 ? C(efa468) : C(62bbd2)));
            if (abs(j) == 2)
                DrawCube(P(x, 13.91, a), 3.38, 2.43, .29, steel);
        }
        for (int j = -1; j <= 1; j += 2)
            DrawSphereEx(P(x + j, 13.1, center + (i ? 7.37 : -7.37)), .16, 5, 7,
                         i == front ? lit(MILK) : lit(ROSE));
    }
}
static void crossingLights(ShopSide s, float high, float sag, int key, float t) {
    Color iron = C(232439);
    Vector3 prev = pavement(s, -11, high, 0);
    for (int j = 1; j <= 18; j++) {
        float u = j / 18.f;
        Vector3 q = pavement(s, -11 + 22 * u, high - sag * 4 * u * (1 - u), u * 2);
        DrawCylinderEx(prev, q, .038, .038, 5, iron);
        prev = q;
        if (j == 18 || (j != 8 && seed(key + j * 61) < .21))
            continue;
        float radius = j == 8 ? .42f : .167f + .154f * seed(key + 93 * j);
        float dy = .21f + radius;
        Vector3 a = Vector3Add(q, P(.064 * sinf(1.3 * t + j), -dy, 0));
        DrawCylinderEx(q, a, .018, .018, 4, iron);
        Color c = seed(key + j * 13) > .72 ? C(ffba65) : C(ff4325);
        DrawSphereEx(a, radius, 7, 9, lit(c));
        if (j == 8) {
            for (int k = -1; k <= 1; k += 2) {
                Vector3 b = Vector3Add(a, P(0, k * radius * .63, 0));
                DrawCylinderEx(b, Vector3Add(b, P(0, .052, 0)), .354, .35, 12, iron);
            }
            lamp(a, Vector3Add(a, P(0, -.69, 0)), .045, C(ff742f));
        }
        if (radius > .21) {
            Vector3 base = Vector3Subtract(a, P(0, radius, 0));
            DrawCylinderEx(base, Vector3Add(base, P(0, .092, 0)), .114, .134, 6, iron);
            lamp(base, Vector3Add(base, P(0, -.18, .048 * sinf(j + t))), .023, SUN);
        }
    }
}
// Distinct pedestrian links, a hanging planted terrace at the port, a
// suspended glass arcade on the east side, and a service pipe crossing.
static void cityLinks(float t) {
    static const ShopSide spans[] = {{128, 96, 0, 1}, {96, 128, 1, 0},   {64, -32, 0, 1},
                                     {-96, 0, 1, 0},  {-64, -157, 0, 1}, {0, 96, 0, 1},
                                     {96, -64, 1, 0}, {32, 0, 1, 0},     {97, 0, 1, 0}};
    for (int i = 0; i < 9; i++) {
        ShopSide s = spans[i];
        float d = Vector2Distance(driver, V(s.x, s.z));
        if (d > 122)
            continue;
        float y = (float[]){14, 9, 23, 12, 8, 19, 16, 12, 17}[i];
        Color iron = C(283249), tube = lit(shopNeon(119 * i + 5));
        for (int j = -1; j <= 1; j += 2) {
            trimBox(s, 13 * j, y * .5, -1, 1.48, y + 4, 4, iron);
            strut(s, 12 * j, y - 4, 1, 8 * j, y, 1, .36, iron);
        }
        if (i == 4 || i == 3) {
            for (int j = -1; j <= 1; j++) {
                strut(s, -13, y + .36 * j, j, 13, y + .36 * j, j, .41, j == 0 ? C(c45234) : iron);
                for (int h = -2; h <= 2; h++)
                    strut(s, h * 5, y + .36 * j, j, h * 5 + .22, y + .36 * j, j, .45,
                          h == j ? tube : iron);
            }
            continue;
        }
        trimBox(s, 0, y, 0, 29, .67, 4.28, iron);
        if (i != 1)
            trimBox(s, 0, y + 1.79, 0, 28, 2.81, 3.71, marinaGlass(43 + i * 12));
        trimBox(s, 0, y + 3.27, 0, 28, .23, 4.3, iron);
        for (int sign = -1; sign <= 1; sign += 2) {
            trimBox(s, 0, y - .14, sign * 2.15, 26, .12, .06, tube);
            if (d < 89) {
                int n = 4 + i % 3;
                for (int j = 0; j < n; j++) {
                    float a = -12 + 24.f * j / n, b = -12 + 24.f * (j + 1) / n;
                    strut(s, a, y, 2 * sign, i % 2 == 0 ? b : a, y + 3.22, 2 * sign, .118, iron);
                    if (i == 1) {
                        for (int k = 0; k < 4; k++) {
                            float h = .33f + 1.42f * seed(j * 93 + k * 23);
                            DrawCylinderEx(pavement(s, a + k, y + .51, 2 * sign),
                                           pavement(s, a + k + .23, y - h, 2.25 * sign), .51, .081,
                                           6, C(197561));
                        }
                    }
                }
            }
        }
        if (i == 7 || i == 8) {
            ShopSide front = {s.x + 2.22, s.z, 1, 0};
            trimBox(front, 0, y + 1.54, 0, i == 8 ? 14 : 10, 2.93, .37, iron);
            shopName(front, i == 8 ? "GLASS" : "WEST", 0, y + 1.63, .23,
                     i == 8 ? C(ff7131) : C(65edff));
            strut(front, -8, y + 3.22, .19, 8, y + 3.22, .19, .086, tube);
            if (i == 7) {
                ShopSide walk = {s.x + 17, s.z, 1, 0};
                crossingLights(walk, 9.5, 2.31, 617, t);
            }
        }
        if (i == 2 || i == 5)
            crossingLights(s, y - 1.3, 1.68, i * 137, t);
    }
}
static void nightMarket(float t) {
    coastLine(t);
    cityLinks(t);
    if (driver.x < 89 || driver.y < -32)
        return;
    ShopSide s = {192, 101, 0, 1};
    crossingLights(s, 10.12, 2.31, 246, t);
    crossingLights((ShopSide){192, 76, 0, -1}, 9.27, 1.31, 747, t);
    Color iron = C(18233b), warm = lit(C(ff7322));
    // The cinema's cantilevered balcony and arched neon entrance.
    DrawCube(P(179.3, 5.83, 94), 8, .53, 24, iron);
    DrawCube(P(183.36, 5.84, 94), .15, .28, 24, warm);
    DrawCube(P(179.4, 9.5, 94), 7.5, .23, 23.7, iron);
    DrawCube(P(183.2, 9.44, 94), .14, .11, 23.8, lit(ROSE));
    ShopSide wall = {183, 94, 1, 0};
    trimBox(wall, 0, 6.41, 0, 24, .71, .41, marinaGlass(72));
    trimBox(wall, 0, 7.02, 0, 24, .13, .17, iron);
    for (int i = -2; i <= 2; i++) {
        strut(wall, 5.4 * i, 5.9, .2, 5.4 * i, 9.6, .2, .138, iron);
        trimBox(wall, 5.4 * i, 8.34, .29, .053, 2.14, .09, lit(SUN));
    }
    Vector3 prev = pavement(wall, -4, 4, .14);
    for (int i = 1; i <= 22; i++) {
        float a = i * PI / 22;
        Vector3 p = pavement(wall, -4 * cosf(a), 4 + 1.56 * sinf(a), .14);
        lamp(prev, p, .095, C(ff5132));
        prev = p;
    }
    // Market delivery carts sit along the curb beyond the traffic lanes.
    const float stops[] = {88, 108, 136, 154};
    for (int i = 0; i < 4; i++) {
        float z = stops[i];
        if (fabsf(driver.y - z) > 59)
            continue;
        ShopSide push = {201.65f, z, -1, 0};
        Color color = shopNeon(13 * i + 7);
        trimBox(push, 0, .65, 0, 3.22, .74, 1.76, i % 2 ? C(b3432e) : C(234263));
        trimBox(push, 0, 1.07, 0, 3.51, .108, 1.97, iron);
        for (int j = -1; j <= 1; j += 2) {
            strut(push, j * 1.42, 1, -.65, j * 1.42, 2.63, -.65, .066, iron);
            strut(push, j * 1.16, .32, .77, j * 1.16, .32, .95, .32, iron);
        }
        if (i == 1 || i == 3) {
            trimBox(push, 0, 1.52, -.71, 3.08, 1.01, .16, iron);
            trimBox(push, 0, 1.93, -.52, 3.07, .064, .53, lit(SUN));
            for (int k = 0; k < 4; k++) {
                float u = -1.2 + k * .75;
                strut(push, u, 2.41, .83, u, 2.68, .83, .016, iron);
                DrawSphereEx(pavement(push, u, 2.36, .83), .138, 6, 8, lit(k == i ? SEA : SUN));
            }
            for (int k = -1; k <= 1; k += 2) {
                trimBox(push, k * 1.22, .71, .89, .27, .52, .026, lit(SUN));
                trimBox(push, k * .51, .57, .88, .61, .22, .031, iron);
            }
        }
        if (i == 2) {
            trimBox(push, 0, 1.72, -.58, 3, 1.4, .35, displayGlass(67));
            trimBox(push, 0, 2.33, -.24, 3, .1, .43, lit(color));
        } else {
            trimBox(push, 0, 2.71, 0, 3.99, .17, 2.3, color);
            trimBox(push, 0, 2.59, 1.11, 3.96, .14, .092, warm);
        }
        for (int j = 0; j < 6; j++) {
            float u = -1.24f + .45f * j;
            float h = 1.22f + .73f * seed(i * 84 + j * 7);
            if (i % 2)
                strut(push, u, 1.11, 0, u, h, 0, .15, lit(j % 3 ? C(f26944) : SUN));
            else
                trimBox(push, u, 1.26, .2, .33, .29, .31, j % 2 ? C(358277) : C(d4964f));
        }
    }
}

// Purpose-built skyline pieces on otherwise procedural blocks. All podiums
// stay within the original footprint, including the projecting corner fins.
static void towers(float t) {
    Color soot = C(232336), bronze = C(7e5141), aqua = lit(C(5ed6ee)), flame = lit(C(f8703e));
    if (Vector2Distance(driver, V(96, 96)) < 213) {
        // Grand Central. Two staggered vertical drums and a revolving restaurant.
        drum(106, 89, 2, 75, 9.5, 8, marinaGlass(214));
        drum(93, 94, 2, 64, 10, 9.7, marinaGlass(157));
        drum(106, 89, 76, 3, 9, 12, soot);
        drum(106, 89, 79, 4, 12, 12, marinaGlass(33));
        drum(106, 89, 83, .37, 12.4, 12.4, aqua);
        drum(106, 89, 83, 7, 8, 4, bronze);
        lamp(P(106, 90, 89), P(106, 107, 89), .25, SUN);
        for (int i = 0; i < 5; i++) {
            float a = i * PI * .4f + .23f * t;
            DrawSphereEx(P(106 + 12.3 * cosf(a), 81, 89 + 12.3 * sinf(a)), .54, 4, 6, lit(SUN));
        }
    }
    if (Vector2Distance(driver, V(161, -29)) < 227) {
        // The peninsula hotel has asymmetric fins and a split crown.
        DrawCube(P(150, 23, -39), 16, 45, 20, marinaGlass(46));
        DrawCube(P(164, 29, -34), 13, 58, 28, marinaGlass(9));
        DrawCube(P(169, 28, -34), 3.1, 65, 29, soot);
        lamp(P(170.6, 7, -19.5), P(170.6, 59, -19.5), .18, SEA);
        for (int i = 0; i < 3; i++) {
            float z = -19.4 - i * 3.7;
            DrawCube(P(173.72, 21 + i * 3, z), 6.14, 36 + i * 6, 1.8, marinaGlass(88 + i * 12));
            DrawCube(P(176.91, 21 + i * 3, z), .22, 36 + i * 6, 1.8, i == 1 ? aqua : flame);
        }
        DrawCube(P(162, 58, -38), 9, 3, 16, soot);
        DrawCube(P(162, 60, -38), 10, .45, 17, flame);
        drum(162, -38, 60, 11, 1, .15, soot);
        DrawSphereEx(P(162, 71, -38), .42, 4, 6, lit(sinf(4 * t) > 0 ? ROSE : C(681b27)));
    }
    if (Vector2Distance(driver, V(-93, -28)) < 238) {
        // Drydock lifting crane. Its jib hangs over the avenue.
        for (int sign = -1; sign <= 1; sign += 2) {
            DrawCylinderEx(P(-93 + 4 * sign, 1, -28), P(-93 + 1.6 * sign, 72, -28), 1.8, .96, 7,
                           bronze);
            DrawCube(P(-91, 67 + sign * 1.5, -28), 68, .9, 1.4, bronze);
            DrawCylinderEx(P(-93, 75, -28), P(-93 + sign * 29, 68, -28), .13, .13, 5, soot);
        }
        DrawCube(P(-103, 65, -28), 8, 4, 5, marinaGlass(139));
        DrawCube(P(-119, 64, -28), 8, 5, 4, soot);
        lamp(P(-124, 69, -28), P(-58, 69, -28), .12, SUN);
        for (int i = 0; i < 8; i++) {
            float x = -124 + 8 * i;
            DrawCylinderEx(P(x, 66, -28), P(x + 4, 68.5, -28), .35, .35, 5, bronze);
            DrawCylinderEx(P(x + 4, 68.5, -28), P(x + 8, 66, -28), .35, .35, 5, bronze);
        }
        float y = 51 + 3 * sinf(t * .51f);
        DrawCylinderEx(P(-65, 67, -28), P(-65, y, -28), .094, .094, 5, soot);
        DrawCube(P(-65, y, -28), 5.7, 2.7, 3, bronze);
        DrawCube(P(-65, y + .43, -28), 5.8, .21, 3.1, flame);
    }
    if (Vector2Distance(driver, V(-32, 32)) < 232) {
        // Glass Mile communications exchange under construction.
        for (int i = 0; i < 4; i++) {
            float x = -46 + 9 * i, h = (float[]){57, 79, 86, 63}[i];
            DrawCube(P(x, h * .5, 32), 8.41, h, 24 + 2 * i, marinaGlass(153 + i * 9));
            DrawCube(P(x, h, 32), 8.61, .61, 25 + 2 * i, i < 2 ? flame : aqua);
            DrawCube(P(x - 3.65, h * .5, 19.8 - i), .67, h, 1.1, soot);
        }
        DrawCube(P(-32, 61, 32), 38, 3.7, 32, soot);
        DrawCube(P(-32, 62, 32), 38.3, .38, 32.6, aqua);
        for (int i = 0; i < 3; i++) {
            float x = -32 - i * 2;
            lamp(P(x, 66, 32), P(x, 104 - i * 5, 32), .18, i == 0 ? ROSE : SEA);
        }
    }
}
