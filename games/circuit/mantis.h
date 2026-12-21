#pragma once
// Mantis attacks from above the glass. The pilot can return the gold plasma
// balls even when the cannons are cooling. A claw hits the floor at age 72.
typedef struct {
    Vector2 p, v;
    int owner, age;
    bool plasma;
} Bolt;
typedef struct {
    Vector2 eye, impact[2];
    int clock[2], hp, hull, stage, stun, flash, nextShot, nextClaw, volley, strike;
    int cells, heat[4], jam[4], repairs[4], chain, returns, death;
    Bolt bolts[96];
} Mantis;
static Mantis bug;
static void wakeMantis(void) {
    int crew = wcHumans(&party);
    int hull = (int[]){306, 456, 561, 642}[difficulty] * (3 + 2 * crew) / 5;
    bug = (Mantis){.eye = V(400, 124), .hull = hull, .hp = hull, .nextShot = 48, .nextClaw = 134};
    int seat = 0;
    for (int i = 0; i < 4; i++) {
        nodes[i] = (Node){0};
        if (!human(i))
            continue;
        float x = 400 + (seat++ - (crew - 1) * .5f) * 156;
        nodes[i] = (Node){.p = V(x, 348),
                          .bearing = -PI / 2,
                          .life = difficulty == EASY     ? 6
                                  : difficulty == ARCADE ? 5
                                                         : 4};
        bug.repairs[i] = 1;
    }
}
static void emitBolt(Vector2 p, Vector2 v, int owner, bool plasma) {
    for (int j = 0; j < 96; j++)
        if (!bug.bolts[j].age) {
            bug.bolts[j] = (Bolt){p, v, owner, 1, plasma};
            return;
        }
}
static int quarry(int index) {
    for (int j = 0; j < 4; j++)
        if (nodes[(index + j) % 4].life)
            return (index + j) % 4;
    return 0;
}
static void hitPilot(int i) {
    Node *n = &nodes[i];
    if (!n->life || n->inv || n->dash > 89 || airborne(*n))
        return;
    n->life--;
    n->inv = 66;
    bug.chain = 0;
    spray(n->p, wcColor(i), 24);
    ping(0);
}
static const Vector2 cells[] = {{110, 315}, {688, 238}, {173, 373}};
static void hitCore(Bolt *b) {
    if (bug.cells) {
        b->age = 0;
        return;
    }
    int power = bug.stun ? 3 : 1;
    if (b->plasma) {
        power = 21 + 4 * (bug.chain < 4 ? bug.chain : 4);
        bug.chain++;
        bug.returns++;
        bug.stun = 49;
        bug.heat[b->owner] = bug.jam[b->owner] = 0;
        spray(bug.eye, SUN, 40);
        ping(11);
    }
    bug.flash = b->plasma ? 15 : 3;
    int floorHP = (2 - bug.stage) * bug.hull / 3;
    if (bug.hp - power <= floorHP && bug.stage < 2) {
        power = bug.hp - floorHP;
        bug.cells = bug.stage == 0 ? 1 : 6;
        bug.stun = 0;
        spray(bug.eye, SEA, 42);
        ping(7);
    }
    score += power * 10;
    bug.hp -= power;
    if (bug.hp <= 0) {
        bug.hp = 0;
        bug.death = 90;
        ping(0);
    }
    b->age = 0;
}
static void pilotStep(int i, bool *fired) {
    Node *n = &nodes[i];
    if (!n->life)
        return;
    int *clocks[] = {&n->inv, &n->jump, &n->dash, &n->wake, &n->rebound, &n->buffer, &bug.jam[i]};
    for (int k = 0; k < 7; k++)
        if (*clocks[k])
            --*clocks[k];
    Vector2 move = Vector2ClampValue(direction(i), 0, 1);
    bool jump = primary(i), dash = secondary(i);
    // An abandoned human seat has a wingman until the next lobby.
    if (!human(i)) {
        move =
            Vector2Normalize(Vector2Subtract(V(395 + 232 * sinf(elapsed * .027f + i), 320), n->p));
        for (int k = 0; k < 3; k++)
            if (bug.cells & (1 << k))
                move = Vector2Normalize(Vector2Subtract(cells[k], n->p));
        jump = elapsed % 83 == i;
    }
    if (jump && n->jump < 8)
        n->buffer = 8;
    if (n->buffer && !n->jump) {
        n->buffer = 0;
        n->jump = 57;
        ping(6);
    }
    if (dash && !n->dash) {
        n->dash = 102;
        Vector2 thrust = Vector2LengthSqr(move) > .05f ? move : Vector2Subtract(bug.eye, n->p);
        n->v = Vector2Scale(Vector2Normalize(thrust), 14);
        spray(n->p, wcColor(i), 10);
        ping(9);
    }
    n->v = Vector2Lerp(n->v, Vector2Scale(move, 4.2f), .2f);
    n->p = Vector2Add(n->p, n->v);
    n->p.x = Clamp(n->p.x, 46, 754);
    n->p.y = Clamp(n->p.y, 198, 390);
    Vector2 aim = Vector2Normalize(Vector2Subtract(bug.eye, n->p));
    n->bearing = atan2f(aim.y, aim.x);
    bool fire = !human(i) || wcHeld(device(i), GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C);
    if (!fire || bug.jam[i] || bug.cells)
        bug.heat[i] = (int)fmaxf(0, bug.heat[i] - 2);
    else if (elapsed % 7 == 1) {
        emitBolt(Vector2Add(n->p, Vector2Scale(aim, 21)), Vector2Scale(aim, 12), i, false);
        *fired = true;
        bug.heat[i] += 5;
        if (bug.heat[i] >= 100) {
            bug.jam[i] = 75;
            ping(2);
        }
    }
}
static void mantisStep(void) {
    if (bug.death) {
        if (bug.death % 8 == 0) {
            Vector2 p = Vector2Add(bug.eye, V(sinf(bug.death) * 81, cosf(bug.death * 3) * 52));
            spray(p, bug.death % 16 ? SUN : SEA, 38);
            ping(1);
        }
        if (!--bug.death) {
            score += 1000 + (3600 - elapsed);
            finish("MANTIS DOWN", true);
        }
        return;
    }
    elapsed++;
    if (bug.flash)
        bug.flash--;
    if (bug.stun)
        bug.stun--;

    if (!bug.stun) {
        bug.eye.x = Lerp(bug.eye.x, 400 + (138 + 28 * bug.stage) * sinf(elapsed * .016f), .064f);
        bug.eye.y = 119 + 16 * sinf(elapsed * .044f);
    }
    bool fired = false;
    for (int i = 0; i < 4; i++)
        pilotStep(i, &fired);
    if (fired)
        ping(8);
    for (int k = 0; k < 3; k++)
        for (int i = 0; i < 4; i++) {
            Node *n = nodes + i;
            if (!(bug.cells & (1 << k)) || !n->life || Vector2Distance(n->p, cells[k]) > 37)
                continue;
            bug.cells &= ~(1 << k);
            spray(cells[k], SEA, 32);
            n->inv = 51;
            n->dash = n->jump = 0;
            ping(11);
            score += 250;
            if (!bug.cells) {
                bug.stage++;
                bug.stun = 36;
                bug.chain = 0;
            }
        }
    if (!bug.stun && !--bug.nextShot) {
        Vector2 to = Vector2Normalize(Vector2Subtract(nodes[quarry(bug.volley++)].p, bug.eye));
        float speed = 3.2f + difficulty * .44f + bug.stage * .48f;
        int fan = bug.stage + (difficulty == REMIX);
        for (int j = -fan; j <= fan; j++)
            emitBolt(bug.eye, Vector2Scale(Vector2Rotate(to, j * .31f), speed), -1, !j);
        bug.nextShot = 134 - bug.stage * 17 - difficulty * 9;
        ping(3);
    }
    if (!bug.stun && !--bug.nextClaw) {
        int side = bug.strike++ % 2;
        bug.impact[side] = nodes[quarry(bug.strike)].p;
        bug.clock[side] = 1;
        bug.nextClaw = 202 - bug.stage * 32 - difficulty * 15;
        ping(5);
    }
    for (int k = 0; k < 2; k++) {
        if (!bug.clock[k])
            continue;
        int age = ++bug.clock[k];
        if (age == 72) {
            spray(bug.impact[k], ROSE, 37);
            ping(0);
        }
        if (age >= 72)
            for (int i = 0; i < 4; i++) {
                float d = Vector2Distance(nodes[i].p, bug.impact[k]);
                if (fabsf(d - (age - 72) * 4.25f) < 16 && d < 257)
                    hitPilot(i);
            }
        if (age >= 134)
            bug.clock[k] = 0;
    }
    for (int j = 0; j < 96 && bug.hp; j++) {
        Bolt *b = &bug.bolts[j];
        if (!b->age)
            continue;
        if (b->owner >= 0)
            b->v =
                Vector2Scale(Vector2Normalize(Vector2Subtract(bug.eye, b->p)), b->plasma ? 10 : 12);
        b->p = Vector2Add(b->p, b->v);
        if (++b->age > 280 || b->p.y > 437 || b->p.x < -14 || b->p.x > 814) {
            b->age = 0;
            continue;
        }
        if (b->owner >= 0) {
            if (Vector2Distance(b->p, bug.eye) < 25)
                hitCore(b);
            continue;
        }
        for (int i = 0; i < 4; i++) {
            Node *n = &nodes[i];
            if (!n->life || airborne(*n))
                continue;
            float d = Vector2Distance(b->p, n->p);
            if (b->plasma && n->dash > 89 && d < 46) {
                b->owner = i;
                n->wake = 22;
                n->parry = n->p;
                n->rebound = 36;
                n->inv = 32;
                n->dash = 44;
                spray(n->p, SUN, 28);
                ping(10);
                break;
            }
            if (d < (b->plasma ? 26 : 20)) {
                hitPilot(i);
                b->age = 0;
                break;
            }
        }
    }
    int living = 0;
    for (int i = 0; i < 4; i++) {
        Node *n = &nodes[i];
        if (n->life)
            living++;
        else if (bug.repairs[i])
            for (int j = 0; j < 4; j++)
                if (nodes[j].life && Vector2Distance(nodes[j].p, n->p) < 44) {
                    bug.repairs[i] = 0;
                    n->life = 2;
                    n->inv = 96;
                    living++;
                    ping(7);
                    spray(n->p, SEA, 20);
                    break;
                }
    }
    if (!bug.death && (!living || elapsed >= 3600))
        finish(living ? "CORE OVERLOAD" : "SQUAD LOST", false);
}
