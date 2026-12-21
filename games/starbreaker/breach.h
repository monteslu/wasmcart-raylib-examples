// Fired shots and camera share the same horizontal sight line. Shoulder
// strafing lets the pilot stay trained on a sentry while evading plasma.
typedef struct {
    Vector3 p;
    int hp, delay, flash, blast;
} Warden;
typedef struct {
    bool active;
    Vector3 p, forward, right, impact;
    float heading, walk;
    int opening[2];
    int cycle, feedback, overload, jam, blastAge, salvo, reflected, ambush;
    Vector3 strike, feedbackPoint;
    int suit, deck, clock, cool, guard, cell, bomb, fire, wound, boom, target, flash;
    Warden guardBot[7];
    Mote plasma[32];
} Boarding;
static Boarding raid;
static const Vector3 emplacements[] = {{-3, 1.6, -7},  {3.8, 1.6, -10}, {4.1, 1.6, -20},
                                       {-2, 1.6, -24}, {-4, 1.6, -36},  {3.6, 1.6, -39},
                                       {0, 1.6, -44}};
static const float doors[] = {-13, -28, -42};
static void board(void) {
    raid = (Boarding){.active = true,
                      .p = P(0, 1.6, 2),
                      .forward = P(0, 0, -1),
                      .right = P(1, 0, 0),
                      .suit = difficulty == EASY     ? 10
                              : difficulty == ARCADE ? 7
                                                     : 5,
                      .target = -1};
    for (int i = 0; i < 7; i++)
        raid.guardBot[i] = (Warden){emplacements[i], i == 6 ? 31 : 6 + difficulty + i / 2,
                                    72 + (i % 2) * 43, 0, 0};
    ping(8);
}
static bool passable(Vector3 p) {
    if (fabsf(p.x) > 6.45f || p.z > 3.38f || p.z < -41)
        return false;
    for (int i = 0; i < 2; i++)
        if (fabsf(p.z - doors[i]) < .84f && (raid.deck <= i || fabsf(p.x) > 2.48f))
            return false;
    for (int i = 0; i < 6; i++)
        if (raid.guardBot[i].hp && Vector3Distance(p, raid.guardBot[i].p) < 1.4f)
            return false;
    return true;
}
static bool laneClear(Vector3 p, Vector3 q) {
    for (int j = 0; j < 2; j++)
        if ((q.z - doors[j]) * (p.z - doors[j]) < 0) {
            float f = (doors[j] - p.z) / (q.z - p.z);
            if (raid.deck <= j || fabsf(Lerp(p.x, q.x, f)) > 2.8f)
                return false;
        }
    return true;
}
static void dent(int i, int n) {
    Warden *w = raid.guardBot + i;
    w->flash = 5;
    w->hp = fmaxf(0, w->hp - n);
    score += 25;
    if (!w->hp) {
        w->blast = 53;
        score += 400;
        ping(10);
    }
}
// The induction line runs down the second deck. The lock sweeps back
// and forth, so a mistimed tap always leaves another window.
static int period(void) { return difficulty == EASY ? 136 : difficulty == ARCADE ? 116 : 98; }
static float phaseError(void) {
    float u = (raid.cycle % period()) / (float)period();
    return 1 - 4 * fabsf(u - .5f);
}
static float tolerance(void) {
    return difficulty == EASY ? .54f : difficulty == ARCADE ? .39f : .31f;
}
static bool onLine(void) {
    return raid.deck == 1 && raid.p.z < -14 && raid.p.z > -27 && fabsf(raid.p.x) <= 2.65f;
}
static void woundSuit(void) {
    if (raid.wound)
        return;
    raid.wound = 43;
    ping(0);
    if (!--raid.suit)
        finish("SUIT BREACHED", false);
}
static int warningTime(void) { return difficulty == EASY ? 104 : difficulty == ARCADE ? 80 : 64; }
static const float strikeRadius = 2.16f;
static int trapped(void) {
    for (int i = 4; i < 6; i++)
        if (raid.guardBot[i].hp &&
            Vector3Distance(raid.strike, emplacements[i]) < strikeRadius + .83f)
            return i;
    return -1;
}
static void machines(void) {
    Boarding *r = &raid;
    if (r->feedback)
        r->feedback--;
    if (r->jam)
        r->jam--;
    if (r->reflected)
        r->reflected--;
    if (r->ambush)
        r->ambush--;
    if (r->deck == 1 && r->p.z < -13) {
        if (onLine() && !r->jam && pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V)) {
            if (fabsf(phaseError()) <= tolerance()) {
                int k = r->guardBot[2].hp ? 2 : 3;
                r->feedbackPoint = r->p;
                r->overload = k;
                r->feedback = 32;
                r->jam = 24;
                r->flash = 12;
                r->impact = emplacements[k];
                r->cell = 0;
                score += 350;
                dent(k, 99);
            } else {
                r->jam = 22;
                ping(0);
            }
        }
        r->cycle++;
    }
    // The cannon fixes its aim at the start of each salvo. Retreating behind
    // a bulkhead pauses new locks but never moves a marked impact point.
    if (r->deck >= 2) {
        if (r->blastAge)
            r->blastAge--;
        if (r->salvo) {
            if (!--r->salvo) {
                r->blastAge = 34;
                float d = Vector3Distance(r->p, r->strike);
                if (d < strikeRadius && !r->guard)
                    woundSuit();
                else {
                    score += d < strikeRadius ? 175 : 100;
                    ping(6);
                }
                if (mode == END)
                    return;
                int k = trapped();
                if (k >= 0) {
                    dent(k, 99);
                    score += 600;
                    r->ambush = 74;
                }
                r->cycle = difficulty == EASY ? 125 : 84;
            }
        } else if (r->p.z < -29 && !r->cycle) {
            r->strike = r->p;
            r->salvo = warningTime();
            ping(3);
        } else if (r->cycle && r->p.z < -29)
            r->cycle--;
    }
}
static void raidStep(void) {
    Boarding *r = &raid;
    r->clock++;
    for (int i = 0; i < 2; i++)
        if (r->opening[i])
            r->opening[i]--;
    if (!r->guardBot[6].hp) {
        r->fire = r->wound = r->guard = r->salvo = r->blastAge = r->reflected = 0;
        if (++r->boom == 94) {
            score += r->suit * 330;
            finish("CORE DESTROYED", true);
        }
        return;
    }
    if (r->cool)
        r->cool--;
    if (r->guard)
        r->guard--;
    if (r->cell)
        r->cell--;
    if (r->wound)
        r->wound--;
    if (r->fire)
        r->fire--;
    if (r->bomb)
        r->bomb--;
    if (r->flash)
        r->flash--;
    if (!r->cell && pressed(B, KEY_X)) {
        r->guard = 50;
        r->cell = 180;
        ping(8);
    }
    float turnInput = axis(0);
    float right = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    if (fabsf(right) > .16f)
        turnInput = right;
    r->heading += turnInput * .041f;
    r->forward = P(sinf(r->heading), 0, -cosf(r->heading));
    r->right = P(cosf(r->heading), 0, sinf(r->heading));
    float forward = Clamp(-axis(1) + IsKeyDown(KEY_W) - IsKeyDown(KEY_S), -1, 1);
    float side =
        down(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_D) - down(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_A);
    Vector3 motion = mul(add(mul(r->forward, forward), mul(r->right, side)),
                         .112f / fmaxf(1, hypotf(side, forward)));
    r->walk += Vector3Length(motion) * 1.75f;
    Vector3 next = add(r->p, P(motion.x, 0, 0));
    if (passable(next))
        r->p = next;
    next = add(r->p, P(0, 0, motion.z));
    if (passable(next))
        r->p = next;
    machines();
    if (mode == END)
        return;
    r->target = -1;
    float nearest = 60;
    for (int i = 0; i < 7; i++) {
        Warden *w = r->guardBot + i;
        if (w->blast)
            w->blast--;
        if (w->flash)
            w->flash--;
        if (!w->hp || i / 2 > r->deck)
            continue;
        Vector3 delta = sub(w->p, r->p);
        float d = Vector3Length(delta);
        if (!laneClear(r->p, w->p) || d > 15.9f)
            continue;
        if (r->deck != 1 && d < nearest && dot3(delta, r->forward) > 0 &&
            fabsf(dot3(delta, r->right)) < (i == 6 ? 1.8f : .82f) + d * .049f) {
            nearest = d;
            r->target = i;
        }

        if (--w->delay <= 0) {
            w->delay = (difficulty == EASY ? 135 : difficulty == ARCADE ? 107 : 83) - i * 5;
            int spread = i == 6 ? 1 : 0;
            for (int k = -spread; k <= spread; k++)
                for (int j = 0; j < 32; j++)
                    if (!r->plasma[j].life) {
                        r->plasma[j] =
                            (Mote){w->p,
                                   mul(Vector3RotateByAxisAngle(unit(delta), P(0, 1, 0), k * .155f),
                                       -(.133f + difficulty * .019f)),
                                   116, ROSE};
                        break;
                    }
            ping(2);
        }
    }
    for (int i = 0; i < 32; i++) {
        Mote *b = r->plasma + i;
        if (!b->life)
            continue;
        Vector3 next = add(b->p, b->v);
        if (!laneClear(b->p, next)) {
            b->life = 0;
            continue;
        }
        b->p = next;
        b->life--;
        if (Vector3Distance(r->p, b->p) < (r->guard ? 1.9f : .57f)) {
            b->life = 0;
            if (r->guard) {
                score += 90;
                ping(7);
                // The first fifth of a barrier can redirect one bolt.
                if (r->guard > 40 && r->deck == 3 && !r->reflected && r->guardBot[6].hp &&
                    laneClear(r->p, emplacements[6])) {
                    r->reflected = 30;
                    score += 250;
                    dent(6, 6);
                }
            } else {
                woundSuit();
                if (mode == END)
                    return;
            }
        }
    }
    if (!r->guardBot[6].hp)
        return;
    bool grenade = !r->bomb && pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_Z);
    if (r->deck != 1 && (grenade || (!r->cool && down(A, KEY_SPACE)))) {
        r->cool = grenade ? 17 : 7;
        r->fire = 5;
        r->impact = add(r->p, mul(r->forward, 28));
        if (r->target >= 0) {
            int i = r->target;
            r->impact = r->guardBot[i].p;
            dent(i, grenade ? 7 : 1);
            if (grenade && i < 6 && r->guardBot[i ^ 1].hp)
                dent(i ^ 1, 3);
        }
        if (grenade) {
            r->bomb = 168;
            r->flash = 18;
        }
        ping(grenade ? 9 : 5);
    }
    if (r->deck < 3 && !r->guardBot[2 * r->deck].hp && !r->guardBot[2 * r->deck + 1].hp) {
        if (r->deck < 2)
            r->opening[r->deck] = 20;
        r->deck++;
        if (r->deck < 3)
            r->cycle = r->deck == 2 ? 65 : 0;
        r->suit = fminf(r->suit + 1, difficulty == EASY ? 10 : difficulty == ARCADE ? 7 : 5);
        ping(11);
    }
}
