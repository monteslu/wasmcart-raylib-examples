#pragma once

// The Wire takes place in the seafront plaza. Both contacts and the thieves
// have world positions. No cutscene moves the player or the witness.
enum { TIPOFF, LOOKOUT, SPLICE, WITNESS, PRESS, FENCE, EXTRACTION };
static const Vector2 mica = {181, 49}, kade = {145, 59}, relay = {155, 16}, broadcast = {186, 59},
                     dealer = {137, 33}, hideout = {184, 9};
static const Vector2 poles[] = {{149, 27}, {167, 20}};
typedef struct {
    int phase, fee, pins, clock, caught, alert, exposure, age, lure, charges, stamp, greet, notice;
    float wheel;
    bool insider, seen, separated;
    Vector2 jun, agents[2], bait;
    float pace[3], turn[3];
} Wire;
static Wire wire;
static bool onWire(void) { return districtStart == 4 && !roaming && mode != TITLE; }
static bool wireNear(Vector2 q) { return Vector2Distance(driver, q) < 3.35f; }
static float scanner(int i) {
    return (i ? -1.39f : .54f) + 1.39f * sinf(wire.clock * (i ? .019f : .024f) + 2.7f * i);
}
static float pinCenter(void) { return ((float[]){.26f, .73f, .46f, .81f})[wire.pins % 4]; }
static float pinSize(void) {
    return difficulty == EASY ? .15f : difficulty == ARCADE ? .108f : .077f;
}
static int wireTake(void) { return (wire.phase == PRESS ? 7700 : 9600) - wire.fee; }
static void startWire(void) {
    wire = (Wire){.jun = V(156.6, 16.5), .agents = {{135, 22}, {155, 24}}, .charges = 3};
    if (!onWire())
        return;
    driver = V(181, 56);
    parked = V(177, 58);
    target = mica;
    pitchView = -.09f;
}
static void wireFinish(void) {
    score += wireTake();
    banked |= 16;
    SaveFileData("vaults", &banked, sizeof banked);
    streetWin(wire.phase == PRESS ? "STORY PUBLISHED" : "SOLD THE WIRE", wireTake());
}
static void wireMove(Vector2 *p, Vector2 to, float speed, int index) {
    Vector2 prev = *p;
    *p = Vector2MoveTowards(prev, to, speed / 60);
    if (blocked(*p))
        *p = prev;
    Vector2 delta = Vector2Subtract(*p, prev);
    float d = Vector2Length(delta);
    if (d > .001f) {
        wire.turn[index] = atan2f(delta.x, -delta.y);
        wire.pace[index] += 4.7f * d;
    }
}
static void wireStep(void) {
    Wire *w = &wire;
    if (w->notice)
        w->notice--;
    if (w->greet)
        w->greet--;
    if (w->stamp)
        w->stamp--;
    if (w->lure)
        w->lure--;
    w->clock++;
    bool act = pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V);
    bool alt = pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F);
    bool near = wireNear(target);
    if (!w->phase) {
        if (near && (act || alt)) {
            w->insider = act;
            w->phase = act ? LOOKOUT : SPLICE;
            target = act ? kade : relay;
            w->greet = 144;
            w->stamp = 30;
            ping(6);
        }
        return;
    }
    if (++w->age > (difficulty == EASY ? 8400 : difficulty == EXPERT ? 4800 : 6300)) {
        finish("EVIDENCE ERASED", false);
        return;
    }
    if (w->phase == LOOKOUT && near && act) {
        w->fee += 1200;
        w->phase = SPLICE;
        w->greet = 180;
        w->stamp = 35;
        target = relay;
        ping(7);
    } else if (w->phase == SPLICE) {
        w->seen = false;
        if (!w->insider)
            for (int i = 0; i < 2; i++) {
                Vector2 d = Vector2Subtract(driver, poles[i]);
                if (Vector2Length(d) < 17 &&
                    Vector2DotProduct(Vector2Normalize(d), facing(scanner(i))) > .928f)
                    w->seen = true;
            }
        w->exposure = Clamp(w->exposure + (w->seen ? 2 : -1), 0, 120);
        w->wheel = .5f + .46f * sinf(w->clock * (difficulty == EASY ? .038f : .055f));
        if (near && act) {
            if (w->insider || fabsf(w->wheel - pinCenter()) <= pinSize()) {
                w->pins++;
                w->stamp = 24;
                ping(6 + w->pins);
                if (w->insider || w->pins >= 3) {
                    w->phase = WITNESS;
                    target = w->jun;
                    w->greet = 0;
                    w->seen = false;
                }
            } else {
                w->exposure = fminf(120, w->exposure + 42);
                w->notice = 46;
                ping(1);
            }
        }
        if (w->exposure >= 120 && !w->alert) {
            w->alert = 1;
            w->fee += 650;
            ping(0);
        }
    } else if (w->phase == WITNESS && near && (act || alt)) {
        w->phase = act ? PRESS : FENCE;
        target = act ? broadcast : dealer;
        w->greet = 161;
        w->stamp = 28;
        ping(8);
    } else if (w->phase == PRESS) {
        float gap = Vector2Distance(w->jun, driver);
        w->separated = gap > 11;
        if (!w->separated && gap > 1.62f)
            wireMove(&w->jun, driver, 7.8f, 2);
        if (near && act && Vector2Distance(w->jun, broadcast) < 5) {
            wireFinish();
            return;
        }
    } else if (w->phase == FENCE && near && act) {
        w->phase = EXTRACTION;
        target = hideout;
        w->alert = 2;
        w->greet = 140;
        w->stamp = 35;
        ping(0);
    } else if (w->phase == EXTRACTION && near && act) {
        wireFinish();
        return;
    }
    if ((w->phase >= PRESS || (w->phase == SPLICE && w->alert)) && alt && w->stamp == 0 &&
        w->charges && !w->lure) {
        w->lure = 154;
        w->charges--;
        w->bait = driver;
        ping(11);
    }
    bool grabbed = false;
    for (int i = 0; i < w->alert; i++) {
        Vector2 quarry = w->lure ? w->bait : driver;
        if (!w->lure && w->phase == PRESS &&
            Vector2Distance(w->agents[i], w->jun) < Vector2Distance(w->agents[i], driver))
            quarry = w->jun;
        wireMove(&w->agents[i], quarry,
                 (difficulty == EASY     ? 4.2f
                  : difficulty == ARCADE ? 5.6f
                                         : 6.7f) +
                     i * .26f,
                 i);
        if (!w->lure && Vector2Distance(w->agents[i], quarry) < 1.85f)
            grabbed = true;
    }
    w->caught = Clamp(w->caught + (grabbed ? 2 : -1), 0, 150);
    danger = w->caught / 150.f;
    heat = w->alert * .32f;
    if (w->caught >= 150)
        finish("EVIDENCE SEIZED", false);
}
