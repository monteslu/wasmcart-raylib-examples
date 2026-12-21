#pragma once
// Droplets leave the same ballistic arc as the stream, then spread as
// they hit the deck. The moving pump intake trails behind the aircraft.
static Vector3 waterArc(Vector3 start, Vector3 end, float f) {
    Vector3 q = Vector3Lerp(start, end, f);
    q.y += 3.2f * f * (1 - f);
    return q;
}
static void waterRig(float t) {
    Vector3 mount = body3(0, -1.03f, -1.44f);
    Vector3 tip = Vector3Add(mount, P(0, -.6f, 0));
    Vector3 target = spraying >= 0 ? nozzleTarget(spraying) : body3(0, -1.81f, -2.9f);
    Vector3 muzzle = Vector3MoveTowards(tip, target, .84f);
    tube3(mount, tip, .19f, INK);
    tube3(tip, muzzle, .145f, C(617589));
    tube3(Vector3Lerp(tip, muzzle, .68f), muzzle, .18f, SUN);
    if (spraying < 0 && !filling)
        return;
    if (filling) {
        muzzle = body3(-.84f, -.99f, .95f);
        target = Vector3Subtract(muzzle, Vector3Scale(speed3, .25f));
        target.y = 0;
        tube3(muzzle, target, .15f, C(293947));
        tube3(target, Vector3Add(target, P(0, .68f, 0)), .28f, SUN);
    } else {
        Vector3 prev = muzzle;
        for (int j = 1; j <= 14; j++) {
            float f = j / 14.f;
            Vector3 next = waterArc(muzzle, target, f);
            tube3(prev, next, .073f + .17f * f, finish3(MILK, 247));
            prev = next;
        }
    }
    for (int j = 0; j < 136; j++) {
        float f = fmodf(coastalNoise(j * 91) + t * (1.8f + coastalNoise(j * 47)), 1);
        float a = 6.28f * coastalNoise(j * 11 + 57);
        float r = (.42f + coastalNoise(j + 19)) * f;
        Vector3 dir = P(cosf(a), 0, sinf(a)), p, q;
        if (filling || j > 60) {
            p = Vector3Add(target, Vector3Scale(dir, 3.12f * r));
            p.y += f * (1 - f) * (3 + 6 * coastalNoise(j * 27));
            q = Vector3Add(p, Vector3Scale(dir, .26f));
            q.y += .25f - .5f * f;
        } else {
            p = Vector3Add(waterArc(muzzle, target, f), Vector3Scale(dir, .54f * r));
            q = Vector3Add(p, Vector3Scale(Vector3Subtract(target, muzzle), .033f));
        }
        tube3(p, q, .028f + .043f * coastalNoise(j * 78), lamp3(j % 3 ? C(8eddfa) : MILK));
    }
}
static void pumpDisplay(void) {
    int i = cannonTarget();
    pill(595, 77, 189, 44, Fade(INK, .91f));
    const char *label = filling ? "FILLING" : i >= 0 && water ? "SPRAY"
                        : water == CAPACITY ? "WATER"
                        : !openWater() ? "OPEN SEA"
                        : heli.y > 12 ? "DESCEND" : "REFILL";
    if (reward)
        text("FIRE OUT  +600", 689, 85, 14, SEA);
    else
        wcHint(689, 94, 21, WC_WEST, "", label);
    for (int j = 0; j < 2; j++) {
        pill(606 + j * 84, 108, 80, 6, C(28435a));
        int width = 80 * Clamp((float)water / SOAK - j, 0, 1);
        if (width)
            pill(606 + j * 84, 108, width, 6, C(54d9ff));
    }
}
