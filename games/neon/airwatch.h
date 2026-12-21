#pragma once
static void drawAircraft(void) {
    if (wanted < 2 || raid < 0 || Vector2Distance(driver, aircraft) > 115)
        return;
    float t = airTicks / 60.f;
    Vector3 p = P(aircraft.x, 11 + .86f * cosf(1.8f * t), aircraft.y);
    Color steel = C(243450), ivory = C(9eaacf), charcoal = C(0d1626);
#define AIR(x, y, z) Vector3Add(p, P(x, y, z))
    DrawCylinderEx(AIR(0, 0, -1.76f), AIR(0, 0, 1.45f), .65f, 1.02f, 12, steel);
    DrawSphereEx(AIR(0, .09f, 1.47f), 1, 8, 14, finishCoat(C(284166), 253));
    DrawCylinderEx(AIR(0, .03f, -1.52f), AIR(0, .68f, -6.5f), .51f, .14f, 10, ivory);
    DrawCylinderEx(AIR(0, .64f, -6.37f), AIR(0, 1.98f, -6.73f), .34f, .15f, 5, steel);
    for (int s = -1; s <= 1; s += 2) {
        DrawCylinderEx(AIR(s * .47f, .64f, -1.14f), AIR(s * .47f, .86f, .56f), .36f, .26f, 9,
                       ivory);
        DrawCylinderEx(AIR(s * .85f, -1.36f, -1.6f), AIR(s * .85f, -1.36f, 2), .065, .065, 6,
                       charcoal);
        for (int a = -1; a <= 1; a += 2)
            DrawCylinderEx(AIR(s * .37f, -.3f, a * .95f), AIR(s * .85f, -1.36f, a * .95f), .07, .07,
                           6, ivory);
        DrawCylinderEx(AIR(.88f * s, .3f, -.9f), AIR(.98f * s, .11f, 1.46f), .099, .11, 6, ivory);
        lamp(AIR(.84f * s, -.38f, -.4f), AIR(.96f * s, -.38f, 1.52f), .079f, s < 0 ? ROSE : SEA);
        if ((tick % 26 < 13) == (s == 1))
            DrawSphereEx(AIR(1.03f * s, .25f, 1.17f), .17f, 5, 8, lit(s < 0 ? ROSE : SEA));
    }
    DrawCylinderEx(AIR(0, .58f, 0), AIR(0, 1.64f, 0), .18, .09, 7, charcoal);
    for (int i = 0; i < 4; i++) {
        float a = t * 31 + i * PI * .5f;
        Vector3 d = P(.095f * sinf(a), 0, -.095f * cosf(a));
        Vector3 tip = AIR(5.86f * cosf(a), 1.54f, 5.86f * sinf(a));
        Vector3 hub = AIR(0, 1.64f, 0);
        quad(Vector3Add(hub, d), Vector3Add(tip, d), Vector3Subtract(tip, d),
             Vector3Subtract(hub, d), charcoal);
        lamp(Vector3Lerp(hub, tip, .95f), tip, .04f, SUN);
        DrawCylinderEx(AIR(.23f, 1.19f, -6.46f),
                       AIR(.23f, 1.19f + .8f * cosf(a), -6.46f + .8f * sinf(a)), .056, .04, 4,
                       steel);
    }
    Vector3 source = AIR(0, -.86f, 1.41f), ground = P(spot.x, .05f, spot.y);
    DrawSphereEx(source, .26f, 6, 9, lit(WHITE));
    if (sight(aircraft, spot))
        DrawCylinderEx(source, ground, .14, 4.12, 24, Fade(illuminated ? SUN : C(bdebff), .105f));
#undef AIR
}
