#pragma once

typedef struct {
    Vector2 hatch, device[3];
    Rectangle ribs[3];
    int count;
} Compartment;
static const Compartment rooms[] = {
    {{74, 158}, {{676, 145}}, {{252, 60, 32, 181}, {506, 221, 32, 169}}, 1},
    {{75, 320},
     {{125, 116}, {400, 324}, {670, 124}},
     {{38, 196, 170, 24}, {318, 216, 174, 24}, {596, 200, 166, 24}},
     3},
    {{76, 133},
     {{119, 319}, {405, 132}, {677, 315}},
     {{239, 60, 32, 186}, {526, 199, 32, 191}},
     3}};
typedef struct {
    Vector2 p, v;
    int time, facing, work[3], active, guard, battery, shock, kick, cleared, stun;
    Vector2 pods[3];
    int waypoint[3], rescued;
    bool inside;
} Salvage;
static Salvage suit;
enum { TOOL_TIME = 52, CELL = 136 };
static bool divingOutside(void) { return suit.inside; }
static void boardWreck(void) {
    suit = (Salvage){
        .inside = true, .p = rooms[dive.stage].hatch, .facing = 1, .active = -1, .battery = CELL};
    for (int i = 0; i < 3; i++)
        suit.pods[i] = rooms[dive.stage].device[i];
    dive.v = V(0, 0);
    dive.quiet = false;
    signalCue(VALVE);
}
static Vector2 siphon(int i) {
    float t = suit.time / 60.f * (difficulty == EASY ? .72f : difficulty >= EXPERT ? 1.22f : 1);
    if (dive.stage == 1)
        return i ? V(543 + 19 * sinf(2 * t), 221 + 97 * sinf(t * 1.47f + 1.5f))
                 : V(263 + 20 * sinf(t), 223 + 115 * sinf(t * 1.61f));
    if (i)
        return V(613 + 38 * cosf(1.8f * t), 152 + 53 * sinf(2 * t));
    return V(372 + 72 * sinf(t * 1.68f), 240 + 94 * cosf(1.52f * t));
}
static bool suitBlocked(Vector2 p) {
    const Compartment *r = rooms + dive.stage;
    for (int i = 0; i < 3; i++)
        if (r->ribs[i].width && CheckCollisionCircleRec(p, 15, r->ribs[i]))
            return true;
    return false;
}
// The pods follow overhead guide rails to the gaps between the shelves,
// then follow the lower rail to the airlock. They keep moving as you swim.
static void evacuate(void) {
    for (int i = 0; i < 3; i++) {
        if (suit.work[i] != TOOL_TIME || suit.waypoint[i] == 3)
            continue;
        Vector2 *p = suit.pods + i;
        const float x = i == 0 ? 261 : i == 1 ? 400 : 543;
        Vector2 dest = suit.waypoint[i] == 0   ? V(x, p->y)
                       : suit.waypoint[i] == 1 ? V(x, 320)
                                               : rooms[1].hatch;
        *p = Vector2MoveTowards(*p, dest, 3.7f);
        if (Vector2Distance(*p, dest) < .1f && ++suit.waypoint[i] == 3) {
            suit.rescued += 2;
            signalCue(VALVE);
        }
    }
}
static bool hatchOpen(void) {
    return dive.stage == 1 ? suit.rescued == 6 : suit.cleared == rooms[dive.stage].count;
}
// Local pressure jets die as their valves are closed. The magnetic tool
// anchors the operator and the suit shield acts as a drag chute.
static float jetSpeed(int i) {
    float u = sinf(suit.time * .058f + i * 2.31f);
    return suit.work[i] == TOOL_TIME
               ? 0
               : (1 - suit.work[i] / (float)TOOL_TIME) * (.28f + 1.5f * fmaxf(0, u));
}
static void leaveWreck(void) {
    suit.inside = false;
    dive.stage++;
    dive.hail = 174;
    dive.scanned = false;
    dive.darts++;
    dive.parts++;
    dive.air = fminf(dive.tank, dive.air + 460);
    dive.noise = 99;
    dive.pulse = dive.attack = dive.alarm = dive.decoy = 0;
    dive.safety = 90;
    score += 1250;
    signalCue(SONG);
}
static void swim(void) {
    Salvage *s = &suit;
    const Compartment *r = rooms + dive.stage;
    s->time++;
    if (dive.stage == 1)
        evacuate();
    if (s->shock)
        s->shock--;
    if (s->kick)
        s->kick--;
    if (s->stun)
        s->stun--;
    s->guard = down(B, KEY_X) && s->battery > 0;
    if (s->guard)
        s->battery--;
    else if (!down(B, KEY_X) && s->battery < CELL)
        s->battery++;
    Vector2 move = Vector2ClampValue(V(axis(0), axis(1)), 0, 1);
    if (move.x)
        s->facing = move.x > 0 ? 1 : -1;
    if (!s->kick && !s->stun && pressed(A, KEY_SPACE)) {
        s->kick = 57;
        s->v =
            Vector2Scale(Vector2Length(move) < .1f ? V(s->facing, 0) : Vector2Normalize(move), 8);
        signalCue(BAIT);
    }
    if (!s->stun)
        s->v = Vector2Lerp(s->v, Vector2Scale(move, s->guard ? 1.85f : 3.4f),
                           s->kick > 48 ? .072f : .225f);
    Vector2 p = s->p;
    p.x = Clamp(p.x + s->v.x, 49, 751);
    if (suitBlocked(p)) {
        p.x = s->p.x;
        s->v.x = 0;
    }
    float flow = 0;
    if (dive.stage == 2 && !s->guard) {
        for (int i = 0; i < 3; i++) {
            Vector2 delta = Vector2Subtract(p, r->device[i]);
            if (fabsf(delta.x) < 47 &&
                !(Vector2Length(delta) < 48 && down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_Z)))
                flow += jetSpeed(i) * (i == 1 ? 1 : -1);
        }
    }
    p.y = Clamp(p.y + s->v.y + flow, 79, 370);
    if (suitBlocked(p)) {
        p.y = s->p.y;
        s->v.y = 0;
    }
    s->p = p;
    for (int i = 0; i < (dive.stage ? 2 : 1); i++) {
        Vector2 diff = Vector2Subtract(p, siphon(i));
        if (!s->guard && !s->shock && Vector2Length(diff) < 32) {
            s->shock = 88;
            s->stun = 9;
            s->v = Vector2Scale(Vector2Normalize(diff), 3.6f);
            dive.air -= difficulty == EASY ? 90 : 210;
            signalCue(BREACH);
            if (dive.air <= 0) {
                finish("OUT OF AIR", false);
                return;
            }
        }
    }
    s->active = -1;
    if (s->stun)
        return;
    for (int i = 0; i < r->count; i++) {
        if (s->work[i] >= TOOL_TIME || Vector2Distance(p, r->device[i]) > 48)
            continue;
        s->active = i;
        if (down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_Z)) {
            s->facing = p.x < r->device[i].x ? 1 : -1;
            if (++s->work[i] == TOOL_TIME) {
                s->cleared++;
                score += 350;
                signalCue(SONG);
                s->active = -1;
            }
        }
    }
    if (hatchOpen() && Vector2Distance(p, r->hatch) < 39)
        leaveWreck();
}
