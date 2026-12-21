#pragma once
// Keep an individual clock per lane. Braking changes the time a car reaches
// a junction without moving it sideways or snapping it back to its schedule.
typedef struct {
    float delay, speed;
    int yieldTicks, stun;
    Vector2 offset, kick;
    float spin, yaw;
} Motorist;
static Motorist drivers[28];
static float cameraLift;
static float cruise(int i) { return 8 + 7 * seed(i + 25); }
static Vector2 laneVector(int i) {
    float s = i % 2 ? -1 : 1;
    return i < 14 ? V(0, -s) : V(s, 0);
}
static Vector2 traffic(int i) {
    if (taken & (1u << i))
        return V(600, 600);
    float side = i % 2 ? -1 : 1;
    float road = (i % 7) * 64 - 192 + side * 3.4f;
    float f = fmodf(seed(i + 94) * 396 + (elapsed - drivers[i].delay) * cruise(i), 396) - 198;
    Vector2 p = i < 14 ? V(road, -side * f) : V(side * f, road);
    return Vector2Add(p, drivers[i].offset);
}
static float laneYaw(int i) { return (i < 14 ? 0 : PI * .5f) + (i % 2 ? PI : 0) + drivers[i].yaw; }
static void resetTraffic(void) {
    cameraLift = 0;
    for (int i = 0; i < 28; i++)
        drivers[i] = (Motorist){.speed = cruise(i)};
}
// Compare the closest points of the two predicted paths over the next second.
static bool shouldYield(Vector2 gap, Vector2 lane, float speed, Vector2 velocity) {
    float ahead = Vector2DotProduct(gap, lane);
    if (ahead < 2 || ahead > 21)
        return false;
    Vector2 relative = Vector2Subtract(Vector2Scale(lane, speed), velocity);
    float time =
        Clamp(Vector2DotProduct(gap, relative) / fmaxf(1, Vector2LengthSqr(relative)), 0, 1);
    return Vector2DistanceSqr(gap, Vector2Scale(relative, time)) < 26;
}
static void trafficStep(void) {
    Vector2 forward = facing(chase), velocity = Vector2Scale(facing(course), motor);
    float lift = 0;
    for (int i = 0; i < 28 + squad(); i++) {
        bool civilian = i < 28;
        Vector2 p = civilian ? traffic(i) : patrol[i - 28];
        Vector2 gap = Vector2Subtract(driver, p);
        float d = Vector2LengthSqr(gap);
        if (civilian) {
            Motorist *m = &drivers[i];
            float freeSpeed = cruise(i);
            if (m->stun) {
                m->stun--;
                m->delay += 1.f / 60;
                Vector2 step = Vector2Scale(m->kick, 1.f / 60);
                if (!blocked(Vector2Add(p, step)))
                    m->offset = Vector2Add(m->offset, step);
                else
                    m->kick = Vector2Scale(m->kick, -.23f);
                m->kick = Vector2Scale(m->kick, .944f);
                m->yaw = arc(m->yaw + m->spin);
                m->spin *= .946f;
                continue;
            }
            m->yaw *= .948f;
            m->offset = Vector2MoveTowards(m->offset, V(0, 0), .082f);
            if (wear[i + 1] >= 100) {
                m->delay += 1.f / 60;
                continue;
            }
            if (!walking && d < 1600 && shouldYield(gap, laneVector(i), freeSpeed, velocity))
                m->yieldTicks = 14;
            else if (m->yieldTicks)
                m->yieldTicks--;
            m->speed = Clamp(m->speed + (m->yieldTicks ? -.56f : .15f), 0, freeSpeed);
            m->delay += (1 - m->speed / freeSpeed) / 60;
        }
        if (walking || d > 225)
            continue;
        float behind = Vector2DotProduct(gap, forward);
        float across = fabsf(gap.x * forward.y - gap.y * forward.x);
        float cover = Clamp((5.4f - across) * .44f, 0, 1) * Clamp(behind * .4f, 0, 1) *
                      Clamp((12 - behind) * .25f, 0, 1);
        lift = fmaxf(lift, cover * (civilian && i % 3 == 1 ? 3.5f : 2.2f));
    }
    cameraLift = Lerp(cameraLift, lift, lift > cameraLift ? .23f : .046f);
}
