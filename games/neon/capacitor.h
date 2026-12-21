#pragma once
// A fresh trigger press as the pack seats couples the next hit to a
// second drone. Holding fire never spends the one timing attempt.
static struct {
    bool attempted, primed;
    int life, targets;
    Vector3 a, b;
} capacitor;
static void clearCapacitor(void) {
    capacitor.attempted = capacitor.primed = false;
    capacitor.life = capacitor.targets = 0;
}
static int reloadTicks(void) { return banked & 2 ? 33 : 58; }
static bool catchPack(void) {
    int mid = reloadTicks() / 2;
    return abs(reload - mid) <= (difficulty == EASY ? 8 : 6);
}
static void feedPack(void) {
    if (capacitor.life)
        capacitor.life--;
    if (!reload)
        return;
    if (walking && raid >= 0 && remaining() && !capacitor.attempted &&
        (pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V) ||
         pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F))) {
        capacitor.attempted = true;
        if (catchPack()) {
            capacitor.primed = true;
            reload = 0;
            clips = 10;
            cooldown = 0;
            ping(11);
            return;
        }
    }
    if (!--reload)
        clips = 10;
}
static void strikeGuard(int index, int damage) {
    Sentry *g = guards + index;
    g->hp = g->hp > damage ? g->hp - damage : 0;
    if (!g->hp) {
        g->burst = 33;
        score += 150;
        ping(0);
    }
}
static void capacitorHit(int index) {
    if (!capacitor.primed) {
        strikeGuard(index, 1);
        return;
    }
    capacitor.primed = false;
    capacitor.life = 19;
    score += 75;
    capacitor.targets = 1;
    capacitor.a = endpoint;
    strikeGuard(index, 3);
    int other = -1;
    float nearest = 7.f;
    for (int i = 0; i < 5; i++) {
        if (i == index || !guards[i].hp)
            continue;
        float gap = Vector2Distance(guards[i].pos, guards[index].pos);
        if (gap < nearest && sight(guards[i].pos, guards[index].pos)) {
            nearest = gap;
            other = i;
        }
    }
    if (other < 0)
        return;
    Sentry *g = guards + other;
    capacitor.b = P(g->pos.x, g->y, g->pos.y);
    capacitor.targets = 2;
    strikeGuard(other, 3);
    score += 150;
    ping(9);
}
