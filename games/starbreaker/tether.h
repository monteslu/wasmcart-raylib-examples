// Approach the disabled carrier in the same world and with the same flight
// controls. Salvage is optional. Releasing a tether leaves the ship in place.
typedef struct {
    bool active, rescued[2], armed;
    Vector3 pod[2], wing;
    int age, fuel, tow, latch, notice;
} Retrieval;
static Retrieval retrieval;
static int rescued(void) { return retrieval.rescued[0] + retrieval.rescued[1]; }
static Vector3 wreck(void) { return bots[0].p; }
static void openBay(void) {
    Retrieval *r = &retrieval;
    *r = (Retrieval){.active = true,
                     .fuel = difficulty == EASY     ? 1500
                             : difficulty == EXPERT ? 720
                                                    : 1080,
                     .tow = -1};
    Vector3 offset = sub(ship, wreck());
    Vector3 away = hypotf(offset.x, offset.z) < .1f ? P(0, 0, 1) : unit(P(offset.x, 0, offset.z));
    r->wing = P(away.z, 0, -away.x);
    for (int i = 0; i < 2; i++) {
        r->pod[i] =
            add(wreck(), add(mul(r->wing, i ? 16 : -15), add(mul(away, 5), P(0, i ? -4 : 6, 0))));
    }
    wait = beam = hit = kick = surge = overdrive = flux = counter = recovery = 0;
    repairLive = false;
    missile.life = 0;
    lock = -1;
    for (int i = 0; i < 64; i++)
        bolts[i].life = 0;
    ping(6);
}
static bool canReach(Vector3 point, float cone) {
    Vector3 delta = sub(point, ship);
    float distance = Vector3Length(delta);
    return distance < 55 && (distance < 3 || dot3(unit(delta), sight) > cone) &&
           !covered(ship, point);
}
static int nearestPod(void) {
    int best = -1;
    float angle = -2;
    for (int i = 0; i < 2; i++) {
        Vector3 pod = retrieval.pod[i];
        if (!retrieval.fuel || retrieval.rescued[i] || !canReach(pod, .961f))
            continue;
        float d = dot3(unit(sub(pod, ship)), sight);
        if (d > angle) {
            angle = d;
            best = i;
        }
    }
    return best;
}
static void retrieve(void) {
    Retrieval *r = &retrieval;
    r->age++;
    if (r->notice)
        r->notice--;
    if (r->fuel && rescued() < 2)
        r->fuel--;
    bool dock = down(A, KEY_SPACE), pull = down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_Z);
    if (!dock && !pull)
        r->armed = true;
    // Keep the pilot outside the hull even on a full-throttle approach.
    Vector3 axis = sub(ship, wreck());
    float range = Vector3Length(axis);
    if (range < 13) {
        ship = add(wreck(), mul(range > .05f ? unit(axis) : mul(sight, -1), 13));
        motion = P(0, 0, 0);
    }
    // Hold East to align with the bay after following a drifting pod.
    // Throttle remains manual. This assist won't fly through a tower.
    if (down(B, KEY_X)) {
        Vector3 delta = sub(wreck(), ship);
        float a = atan2f(delta.x, -delta.z) - yaw;
        yaw += Clamp(atan2f(sinf(a), cosf(a)), -.063f, .063f);
        float aim = atan2f(delta.y, hypotf(delta.x, delta.z));
        pitch = Clamp(pitch + Clamp(aim - pitch, -.046f, .046f), -1.39f, 1.39f);
        turn = climb = 0;
        axes();
    }
    if (!r->fuel || !pull)
        r->tow = -1;
    if (r->armed && pull && r->tow < 0)
        r->tow = nearestPod();
    for (int i = 0; i < 2; i++) {
        if (r->rescued[i] || !r->fuel)
            continue;
        if (r->tow == i) {
            r->pod[i] = Vector3MoveTowards(r->pod[i], ship, .63f);
            if (Vector3Distance(r->pod[i], ship) < 3.15f) {
                r->rescued[i] = true;
                r->tow = -1;
                score += 750;
                ping(11);
                r->notice = 52;
            }
        } else {
            r->pod[i].y += .027f * sinf(.041f * r->age + 2 * i);
            if (r->age < 210)
                r->pod[i] = add(r->pod[i], mul(r->wing, i ? .028f : -.022f));
        }
    }
    if (!r->armed || !dock || pull || !canReach(wreck(), .938f)) {
        r->latch = 0;
        return;
    }
    if (!r->latch)
        ping(7);
    r->latch++;
    float reel = fminf(.79f, (range - 13) * .14f);
    ship = add(ship, mul(unit(sub(wreck(), ship)), fmaxf(0, reel)));
    motion = P(0, 0, 0);
    if (range <= 13.35f && r->latch >= 46) {
        r->active = false;
        board();
        raid.suit += rescued();
        raid.capacity = raid.suit;
    }
}
