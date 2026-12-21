// Each room is a lake, joined to its neighbors by flooded channels.
// Coordinates are in the camera's horizontal and receding axes.
enum { ROOMS = 8, CHANNELS = 10, PACK = 12, SHOTS = 80, HYDRA = 7 };
static const Vector2 lake[ROOMS] = {{0, 0},   {-18, -16}, {18, -16}, {-19, 15},
                                    {20, 15}, {-39, 0},   {39, 0},   {0, -36}};
static const float radius[ROOMS] = {10.8f, 10, 10.3f, 10.2f, 9.9f, 8, 8.5f, 14};
static const int routes[CHANNELS][2] = {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {1, 5},
                                        {3, 5}, {2, 6}, {4, 6}, {1, 7}, {2, 7}};
static const char *names[ROOMS] = {"STARWELL",   "LANTERN FALLS", "VIOLET HALL",  "TIDAL GARDEN",
                                   "EMBER POOL", "ECHO SHRINE",   "SHELL SHRINE", "HYDRA VAULT"};
typedef struct {
    Vector2 p, v;
    int ttl;
} Shard;
typedef struct {
    Vector2 p;
    int life, kind, hit;
} Hunter;
static Shard shots[SHOTS];
static Hunter creatures[PACK];
static Vector2 hull, velocity, source, dashDir, burst;
static float yaw, footPhase, actualPace;
typedef struct {
    Vector2 print;
    int time, side;
    float heading;
} Footfall;
static Footfall steps[9];
static int nextStep;
static int treasures, harvest, shield, grace, pulse, flash, turbo, boostWait, room, message, combo;
static int heads[3], fight, remaining, victory;
static const char *caption;
static float fraction(unsigned k);
static float range(void);
static void announce(const char *s);
static void explosion(Vector2 p);
#include "lens.h"
static Vector2 delta(int route) {
    return Vector2Subtract(lake[routes[route][1]], lake[routes[route][0]]);
}
static float river(int route, Vector2 p) {
    Vector2 relative = Vector2Subtract(p, lake[routes[route][0]]);
    Vector2 v = delta(route);
    float along = Clamp(Vector2DotProduct(relative, v) / Vector2LengthSqr(v), 0, 1);
    return Vector2Distance(relative, Vector2Scale(v, along)) - (route < 4 ? 3.02f : 2.6f);
}
static float coast(Vector2 p, bool open) {
    float closest = 100;
    for (int i = 0; i < (open ? ROOMS : HYDRA); i++)
        closest = fminf(closest, Vector2Distance(p, lake[i]) - radius[i]);
    for (int i = 0; i < (open ? CHANNELS : CHANNELS - 2); i++)
        closest = fminf(closest, river(i, p));
    return closest;
}
static Vector2 headPos(int i);
#include "thread.h"
#include "gear.h"
static float range(void) { return resonant() ? 7.2f : 5.7f; }
static void reset(void) {
    clearGear();
    thread = (struct LightThread){0};
    shore = 1;
    dawn = 0;
    for (int i = 0; i < 3; i++) {
        vane[i] = (((int[]){1, 1, 3})[i] + (difficulty == REMIX ? 2 : 0)) % 4;
        turnAge[i] = 0;
    }
    hull = V(0, 1);
    yaw = footPhase = actualPace = 0;
    nextStep = 0;
    for (int i = 0; i < 9; i++)
        steps[i].time = -100;
    velocity = source = burst = V(0, 0);
    dashDir = V(0, -1);
    shield = (int[]){9, 7, 5, 4}[difficulty];
    treasures = harvest = grace = pulse = flash = turbo = boostWait = room = message = combo =
        score = fight = remaining = victory = 0;
    caption = "THE LAST FERRY SANK HERE";
    message = 92;
    for (int i = 0; i < PACK; i++) {
        int kind = (i + (difficulty == REMIX)) % 5;
        int home = 1 + i % 6;
        float a = i * .78f;
        creatures[i] = (Hunter){Vector2Add(lake[home], V(4 * cosf(a), 4 * sinf(a))),
                                difficulty == EASY && i >= 6 ? 0
                                : kind == 1 || kind == 3     ? 2
                                                             : 1,
                                kind, 0};
    }
    for (int i = 0; i < SHOTS; i++)
        shots[i].ttl = 0;
    for (int i = 0; i < 3; i++) {
        heads[i] = (int[]){2, 3, 4, 5}[difficulty];
        remaining += heads[i];
    }
}
static void announce(const char *s) {
    caption = s;
    message = 98;
}
static void explosion(Vector2 p) {
    burst = p;
    flash = 38;
}
static int phase(int i) { return (fight + 73 * i) % 176; }
// One head surfaces at a time. Pick the next living head in each cycle.
static int exposed(void) {
    int head = ((fight - 1) / 132) % 3;
    for (int j = 0; j < 3; j++) {
        int k = (head + j) % 3;
        if (heads[k])
            return k;
    }
    return -1;
}
static int breath(void) { return (fight - 1) % 132; }
static Vector2 neck(int i) { return Vector2Add(lake[HYDRA], V((i - 1) * 6.2f, -2)); }
static Vector2 headPos(int i) {
    float a = (fight + 93 * i) * .028f;
    float reach = phase(i) > 126 ? 3 * sinf((phase(i) - 126) * PI / 50) : 0;
    return Vector2Add(neck(i),
                      V(1.53f * sinf(a), 2.1f + 1.45f * cosf(a) + reach + (i == 1 ? -2 : 2)));
}
static void fire(Vector2 p, float fan) {
    Vector2 d = Vector2Normalize(Vector2Subtract(hull, p));
    for (int i = 0; i < SHOTS; i++)
        if (!shots[i].ttl) {
            shots[i] =
                (Shard){p, Vector2Scale(Vector2Rotate(d, fan), .105f + .018f * difficulty), 154};
            return;
        }
}
static void hurt(void) {
    if (grace || turbo || victory || !shield)
        return;
    shield--;
    grace = 76;
    combo = 0;
    ping(0);
    if (!shield)
        finish("THE DEEP CLAIMS YOU", false);
}
static void collect(int i) {
    treasures |= 1 << i;
    score += 900;
    explosion(lake[i]);
    ping(10);
    if (i <= 4) {
        if (!harvest)
            shore = lake[i].x < 0 ? 1 : -1;
        harvest++;
        shield = Clamp(shield + (harvest == 4 ? 3 : 1), 0, 10);
        announce(harvest == 2   ? "STARWELL HAS POWER"
                 : harvest == 4 ? "FULL SET   +3 HP"
                                : "SUN PEARL   +1 HP");
    } else if (i == 5) {
        charm = ECHO;
        announce("ECHO   BELL KEY");
    } else {
        charm = SHELL;
        shield = 10;
        announce("SHELL   RAM KEY");
    }
}
static void step(void) {
    if (flash)
        flash--;
    if (victory) {
        if (thread.arc)
            thread.arc--;
        else
            thread.planted = false;
        if (victory % 12 == 0) {
            explosion(Vector2Add(lake[7], V(6 * sinf(victory), 5 * cosf(victory))));
            ping(11 - victory / 12);
        }
        if (!--victory) {
            score += shield * 500;
            finish("HYDRA VANQUISHED", true);
        }
        return;
    }
    animateGear();
    turnVanes();
    if (pulse)
        pulse--;
    if (grace)
        grace--;
    if (message)
        message--;
    if (turbo)
        turbo--;
    if (boostWait)
        boostWait--;
    Vector2 stick = Vector2ClampValue(V(axis(0), axis(1)), 0, 1);
    if (Vector2LengthSqr(stick) > .02f && !turbo) {
        dashDir = Vector2Normalize(stick);
        float turn = atan2f(stick.x, -stick.y) - yaw;
        yaw += atan2f(sinf(turn), cosf(turn)) * .33f;
    }
    if (!boostWait && pressed(B, KEY_X)) {
        turbo = 12;
        boostWait = 56;
        ping(6);
    }
    velocity = turbo ? Vector2Scale(dashDir, .432f)
                     : Vector2Lerp(velocity, Vector2Scale(stick, .172f), .32f);
    // Resolve each axis separately to preserve movement along walls.
    Vector2 previousPosition = hull;
    Vector2 next = V(hull.x + velocity.x, hull.y);
    if (coast(next, unlocked()) <= 0)
        hull = next;
    next = V(hull.x, hull.y + velocity.y);
    if (coast(next, unlocked()) <= 0)
        hull = next;
    actualPace = Vector2Distance(hull, previousPosition);
    float lastPhase = footPhase;
    footPhase = fmodf(footPhase + actualPace * 1.36f, 2 * PI);
    if ((!turbo && cosf(footPhase) * cosf(lastPhase) <= 0) || (turbo && !(turbo % 2))) {
        int s = turbo ? 1 - 2 * (nextStep % 2) : sinf(footPhase) > 0 ? 1 : -1;
        Vector2 p = Vector2Add(hull, V(.29f * s * cosf(yaw) + .44f * sinf(yaw),
                                       .29f * s * sinf(yaw) - .44f * cosf(yaw)));
        steps[nextStep] = (Footfall){p, tick, s, yaw};
        nextStep = (nextStep + 1) % 9;
    }
    for (int i = 0; i < ROOMS; i++) {
        float d = Vector2Distance(hull, lake[i]);
        if (d < radius[i] && room != i) {
            room = i;
            static const char *memories[] = {"THE FERRY BELL IS MISSING", "RING THE FERRY BELL",
                                             "THE LOCK STILL HOLDS",      "THE GARDEN REMEMBERS",
                                             "THE FORGE LIES COLD",       "THE BELL KEEPER SLEEPS",
                                             "THE ARMORER LEFT A KEY",    "THE GUARD WAKES"};
            announce(!i && powered() ? (unlocked() ? "BOTH GATES ARE OPEN" : "TURN THE AMBER PRISM") : memories[i]);
        }
    }
    if (fight || (unlocked() && Vector2Distance(hull, lake[HYDRA]) < 14)) {
        if (!fight)
            announce("THE GUARD WAKES");
        fight++;
    }
    spool();
    bool fired = !cooldown && (down(A, KEY_SPACE) || pressed(A, KEY_SPACE));
    bool blast = fired && weapon == SONAR;
    puzzle(fired);
    if (fired) {
        cooldown = weaponDelay();
        if (blast) {
            source = hull;
            pulse = 36;
            ping(3);
        } else if (weapon == HARPOON) {
            launchSpear();
            ping(5);
        } else {
            orbitTime = 54;
            ping(7);
        }
        for (int i = 1; i < HYDRA; i++)
            if (!has(i) && unsealed(i) && Vector2Distance(hull, lake[i]) < 3.7f)
                collect(i);
    }
    for (int i = 0; i < PACK; i++) {
        Hunter *mob = creatures + i;
        if (!mob->life)
            continue;
        if (mob->hit)
            mob->hit--;
        Vector2 diff = Vector2Subtract(hull, mob->p);
        float d = Vector2Length(diff);
        if (d > 19)
            continue;
        int damage = strike(i, mob->p, blast);
        if (damage) {
            mob->hit = 17;
            mob->life -= damage;
            if (mob->life <= 0) {
                mob->life = 0;
                rankKills++;
                if (rankKills == 4)
                    announce("RANK II   TWIN SAWS");
                if (rankKills == 8)
                    announce("RANK III   RAPID FIRE");
                score += 175 + 50 * combo++;
                ping(7);
                explosion(mob->p);
                continue;
            }
        }
        if (mob->hit)
            continue;
        if (mob->kind == 3) {
            if ((tick + i * 31) % 152 == 0) {
                for (int j = -1; j <= 1; j++)
                    fire(mob->p, j * .44f);
            }
            Vector2 lead = Vector2Rotate(Vector2Normalize(diff), 1.34f);
            Vector2 pos = Vector2Add(mob->p, Vector2Scale(lead, .069f));
            if (coast(pos, unlocked()) < 0)
                mob->p = pos;
        } else if (mob->kind == 4) {
            float charge = (tick + i * 17) % 104;
            float speed = charge < 28 ? .223f : charge > 75 ? 0 : .034f;
            Vector2 pos = Vector2Add(mob->p, Vector2Scale(Vector2Normalize(diff), speed));
            if (coast(pos, unlocked()) < 0)
                mob->p = pos;
        } else if (mob->kind == 1) {
            if ((tick + i * 17) % (124 - 13 * difficulty) == 0)
                fire(mob->p, 0);
        } else {
            float swirl = mob->kind ? .82f * sinf(tick * .05f + i) : 0;
            Vector2 pos =
                Vector2Add(mob->p, Vector2Scale(Vector2Rotate(Vector2Normalize(diff), swirl),
                                                .044f + .011f * difficulty));
            if (coast(pos, unlocked()) <= 0)
                mob->p = pos;
        }
        if (d < 1.64f)
            hurt();
    }
    int vulnerable = exposed();
    for (int i = 0; i < 3 && fight; i++) {
        if (!heads[i])
            continue;
        Vector2 m = headPos(i);
        float d = Vector2Distance(hull, m);
        if (i == vulnerable && breath() == 17) {
            for (int j = -2; j <= 2; j++)
                fire(m, .29f * j);
        }
        bool open = i == vulnerable && breath() >= 32 && breath() < 111;
        bool cut = open && splitCrown(m);
        if (open && (cut || strike(PACK + i, m, blast))) {
            int hits = cut && heads[i] >= 2 ? 2 : 1;
            heads[i] -= hits;
            remaining -= hits;
            score += 300 * hits;
            ping(8 + i);
            explosion(m);
            if (!remaining) {
                victory = 81;
                score += 3000;
                announce("THE TIDE IS FREE");
                return;
            }
            if (!heads[i])
                continue;
        }
        if (d < 2.24f)
            hurt();
        if (phase(i) == 126 || (difficulty >= EXPERT && phase(i) == 23)) {
            int fan = difficulty == EASY ? 1 : 2;
            for (int k = -fan; k <= fan; k++)
                fire(m, .26f * k);
        }
    }
    for (int i = 0; i < SHOTS; i++) {
        Shard *b = shots + i;
        if (!b->ttl)
            continue;
        b->p = Vector2Add(b->p, b->v);
        b->ttl--;
        if (coast(b->p, unlocked()) > .4f)
            b->ttl = 0;
        else if (spans(b->p, .64f, 0)) {
            b->ttl = 0;
            thread.deflected++;
            score += 50;
            if (thread.deflected % 3 == 1)
                ping(7);
        } else if ((blast && Vector2Distance(b->p, hull) < range()) || bladesAt(b->p)) {
            b->ttl = 0;
            score += 50;
            ping(5);
        } else if (Vector2Distance(b->p, hull) < 1.14f) {
            b->ttl = 0;
            hurt();
        }
    }
}
