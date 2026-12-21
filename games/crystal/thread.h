#pragma once
// The delver carries the other end of Starwell's light. Only the interior
// of the line can split a crown. Dropping a prism onto a head won't work.
enum { THREAD_LIMIT = 13, REFRACT = 76 };
static struct LightThread {
    Vector2 origin, impact;
    int recharge, hits, deflected, arc;
    bool planted;
} thread;
static bool inVault(void) {
    return fight && !victory && Vector2Distance(hull, lake[HYDRA]) < radius[HYDRA];
}
static void spool(void) {
    if (thread.recharge)
        thread.recharge--;
    if (thread.arc)
        thread.arc--;
    if (!inVault()) {
        thread.planted = false;
        return;
    }
    if (thread.planted && Vector2Distance(hull, thread.origin) > THREAD_LIMIT) {
        thread.planted = false;
        announce("LIGHT BROKE   REPLANT");
        message = 39;
    }
    if (pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F)) {
        if (!thread.planted)
            message = 0;
        thread.origin = hull;
        thread.planted = true;
        ping(6);
    }
}
static bool spans(Vector2 p, float radius, float margin) {
    if (!thread.planted)
        return false;
    Vector2 delta = Vector2Subtract(hull, thread.origin);
    float length = Vector2Length(delta);
    if (length < 1)
        return false;
    Vector2 dir = Vector2Scale(delta, 1 / length);
    Vector2 gap = Vector2Subtract(p, thread.origin);
    float along = Vector2DotProduct(dir, gap);
    return along >= margin && along <= length - margin &&
           fabsf(gap.x * dir.y - gap.y * dir.x) < radius;
}
static bool splitCrown(Vector2 p) {
    if (thread.recharge || !spans(p, 1.57f, 1.35f))
        return false;
    thread.impact = p;
    thread.hits++;
    thread.arc = 23;
    thread.recharge = REFRACT;
    score += 450;
    announce("PRISM CUT   +450");
    message = 45;
    return true;
}
