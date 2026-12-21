#pragma once
enum { FLOWERS = 40, PACK = 12, TREES = 460 };
typedef struct {
    Vector2 p, direction;
    int hp, windup, hit;
} Thorn;
typedef struct {
    Vector2 p;
    float radius;
    int key;
} Tree;
static const Vector2 rescue[4] = {{-34, -34}, {34, -34}, {34, 34}, {-34, 34}};
static const Vector2 shrine = {0, 0};
static Vector2 den, speed, origin, flowers[FLOWERS], packTrail[4];
static bool picked[FLOWERS], freed[4];
static int order[4], saved, price, hp, invul, echo, wave, queued, buds, notice, arrival, healing,
    defeated;
static float heading, orbit, height, vy, clockRun;
static const char *toast;
static Thorn wolves[PACK];
// Optional high wisps over the four cross trails.
static const Vector2 wisps[] = {{0, -25}, {25, 0}, {0, 25}, {-25, 0}};
static bool caught[4];
static int petals;
static Vector2 shatter;
static Tree trees[TREES];
static int treeCount;
static float barkRadius(void) { return freed[1] ? 7.2f : 5.15f; }
static float lane(Vector2 p) {
    float x = fabsf(p.x), z = fabsf(p.y);
    return fminf(fminf(x, z), fminf(fabsf(x - 34), fabsf(z - 34)));
}
static void tell(const char *s) {
    toast = s;
    notice = 106;
}
#include "canopy.h"
#include "covenant.h"
// The leader owns the shared movement state. A handoff never teleports
// the player to a follower's position or resets the current jump.
static int leader, handoff, slam;
static bool hopped, diving, gliding;
static Vector2 landing;
static void reset(void) {
    sung=bell=0;
    perch = highest = -1;
    nextPerch = 0;
    feather = false;
    perchView = featherFlash = 0;
    leader = -1;
    handoff = slam = 0;
    hopped = diving = gliding = false;
    pactReset();
    price = (int[]){1, 2, 3, 4}[difficulty];
    hp = (int[]){8, 6, 5, 4}[difficulty];
    invul = echo = wave = queued = buds = saved = arrival = healing = defeated = score = 0;
    heading = orbit = height = vy = clockRun = 0;
    den = V(0, 6);
    speed = origin = V(0, 0);
    tell("FOUR FRIENDS ARE TRAPPED");
    for (int i = 0; i < 4; i++) {
        caught[i] = false;
        petals = 0;
        freed[i] = false;
        packTrail[i] = den;
        Vector2 corner = rescue[i];
        for (int j = 0; j < 10; j++) {
            int k = i * 10 + j;
            float a = j < 4 ? (.18f + .21f * j) : (.29f + .28f * ((j - 4) % 3));
            flowers[k] = j < 4   ? Vector2Scale(corner, a)
                         : j < 7 ? V(a * corner.x, corner.y)
                                 : V(corner.x, a * corner.y);
            picked[k] = false;
        }
        for (int j = 0; j < 3; j++) {
            int index = i * 3 + j;
            Vector2 pt = j == 0   ? Vector2Scale(corner, .49f)
                         : j == 1 ? V(.8f * corner.x, corner.y)
                                  : V(corner.x, .76f * corner.y);
            int life = difficulty == EASY && j == 2 ? 0 : (j == 1 && difficulty >= EXPERT) ? 2 : 1;
            wolves[index] = (Thorn){pt, {0, 0}, life, 0, 0};
        }
    }
    treeCount = 0;
    for (int i = -11; i <= 11; i++)
        for (int j = -11; j <= 11; j++) {
            int k = (i + 12) * 911 + (j + 12) * 77;
            Vector2 p = V(i * 4.64f + rand01(k) * 3 - 1.5f, j * 4.64f + rand01(k + 9) * 3 - 1.5f);
            float x = fabsf(p.x), z = fabsf(p.y);
            bool edge = x > 42 || z > 42;
            if (!edge && (lane(p) < 4.46f || fabsf(x - z) < 5.3f || Vector2Length(p) < 10))
                continue;
            if (!edge && x > 10 && z > 10 && x < 27 && z < 27 && p.x * p.y < 0)
                continue;
            // Clear the windflowers' full sweep, including the drop zones.
            if (p.x > -10 && p.x < 32 && p.y < -24 && p.y > -40)
                continue;
            if (p.x > -19.5f && p.x < -8 && p.y < -4 && p.y > -30)
                continue;
            if (treeCount < TREES)
                trees[treeCount++] = (Tree){p, .39f + .59f * rand01(k + 4), k};
        }
}
static bool freeGround(Vector2 p) {
    // Keep the fox's muzzle clear of the brambles until the rescue.
    for (int i = 0; i < 4; ++i)
        if (!freed[i] && Vector2DistanceSqr(rescue[i], p) < 2.4f * 2.4f)
            return false;
    if (fabsf(p.x) > 42 || fabsf(p.y) > 42)
        return false;
    for (int i = 0; i < treeCount; i++) {
        float r = trees[i].radius + .25f;
        if (Vector2DistanceSqr(p, trees[i].p) < r * r)
            return false;
    }
    return true;
}
static void step(void) {
    if (featherFlash)
        featherFlash--;
    if (invul)
        invul--;
    if (petals)
        petals--;
    if (echo)
        echo--;
    if (wave)
        wave--;
    if (notice)
        notice--;
    if (healing)
        healing--;
    if (arrival) {
        arrival++;
        if (arrival % 14 == 0)
            ping(4 + arrival / 14);
        if (arrival >= 105) {
            score += hp * 200 + buds * 75;
            finish("THE GROVE AWAKES", true);
        }
        return;
    }
    pactStep();
    if (bell)
        bell--;
    if (perch > ROOST) {
        Perch then = platform(perch, tick - 1), now = platform(perch, tick);
        den = Vector2Add(den, Vector2Subtract(now.p, then.p));
        height = now.y;
    }
    if (handoff)
        handoff--;
    if (slam)
        slam--;
    int nextLeader = saved && down(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_F) ? order[captain] : -1;
    if (leader != nextLeader) {
        leader = nextLeader;
        handoff = 19;
        diving = false;
        ping(leader + 6);
    }
    float view = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    orbit += .049f * (IsKeyDown(KEY_E) - IsKeyDown(KEY_Q) + (fabsf(view) > .2f ? view : 0));
    Vector2 input = Vector2Rotate(Vector2ClampValue(V(axis(0), axis(1)), 0, 1), orbit);
    float top = freed[3] ? .205f : .162f;
    if (leader == 3)
        top = .302f;
    speed = Vector2Lerp(speed, Vector2Scale(input, top), .32f);
    if (Vector2LengthSqr(input) > .01f) {
        float diff = atan2f(input.x, -input.y) - heading;
        heading += .31f * atan2f(sinf(diff), cosf(diff));
    }
    bool standing = perch >= 0 || !height;
    if (pressed(A, KEY_SPACE)) {
        if (!standing && leader == 0 && !hopped) {
            hopped = true;
            vy = .206f;
            handoff = 16;
            ping(10);
        } else if (!standing && leader == 1) {
            diving = true;
            queued = 0;
            vy = -.42f;
        } else
            queued = 9;
    }
    if (queued && standing) {
        vy = .212f;
        queued = 0;
        ping(5);
    }
    if (queued)
        queued--;
    gliding = leader == 2 && down(A, KEY_SPACE) && vy < -.021f;
    if (gliding)
        vy = -.021f;
    bool riding = perch > ROOST && vy == 0;
    float previousHeight = height;
    height += vy;
    vy -= .012f;
    if (!riding)
        findLanding(previousHeight);
    if ((height <= 0 || perch >= 0) && vy < 0) {
        height = fmaxf(0, height);
        if (!height)
            nextPerch = 0;
        vy = 0;
        hopped = gliding = false;
        if (diving) {
            diving = false;
            landing = den;
            slam = 23;
            ping(1);
            for (int i = 0; i < PACK; i++)
                if (wolves[i].hp && Vector2Distance(landing, wolves[i].p) < 5)
                    strike(wolves + i, 2);
            if (Vector2Distance(landing, alder) < 6)
                cutRoots(2);
        }
    }
    Vector2 motion = dash ? rush : speed;
    Vector2 next = V(den.x + motion.x, den.y);
    if (freeGround(next))
        den = next;
    next = V(den.x, den.y + motion.y);
    if (freeGround(next))
        den = next;
    if (perch >= 0 && !onBranch(perch, den))
        perch = -1;
    perchView = Lerp(perchView, fmaxf(height - 1.9f, 0), .19f);
    clockRun += Vector2Length(speed) * 1.51f;
    bool bark = !echo && (pressed(B, KEY_X) || down(B, KEY_X));
    if (bark) {
        origin = den;
        echo = freed[2] ? 32 : 51;
        wave = 25;
        ping(3);
    }
    for (int i = 0; i < FLOWERS; i++) {
        if (picked[i])
            continue;
        float dist = Vector2Distance(den, flowers[i]);
        if (dist < (bark ? barkRadius() : 1.44f)) {
            picked[i] = true;
            buds++;
            score += 100;
            ping(6 + buds % 5);
            healing = 32;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (!caught[i] && Vector2Distance(wisps[i], den) < 1.68f && height > 1.11f) {
            caught[i] = true;
            hp = Clamp(hp + 2, 0, 9);
            score += 500;
            tell("MOON WISP   +500");
            ping(11);
            healing = 42;
        }
        float d = Vector2Distance(den, rescue[i]);
        bool song = i == 1 && sung == BLOOMS;
        if (freed[i] || (!song && (d > 4.3f || !bark)))
            continue;
        if (!song && buds < price) {
            tell("GATHER MORE SUNBUDS");
            continue;
        }
        petals = 38;
        shatter = rescue[i];
        if (!song)
            buds -= price;
        freed[i] = true;
        order[saved++] = i;
        packTrail[i] = rescue[i];
        hp = i == 0 ? 9 : Clamp(hp + 1, 1, 9);
        score += 1250;
        ping(11);
        captain = saved - 1;
        tell(song ? "SKY SONG   ASH IS FREE" : introductions[i]);
    }
    for (int i = 0; i < saved; i++) {
        int k = order[i];
        Vector2 lead = i ? packTrail[order[i - 1]] : den;
        float d = Vector2Distance(lead, packTrail[k]);
        if (d > 1.62f)
            packTrail[k] = Vector2Lerp(packTrail[k], lead, (d - 1.62f) * .23f / d);
    }
    for (int i = 0; i < PACK; i++) {
        Thorn *w = wolves + i;
        if (!w->hp)
            continue;
        float d = Vector2Distance(w->p, den);
        if (w->hit)
            w->hit--;
        bool ram = leader == 3 && !height && Vector2LengthSqr(speed) > .27f * .27f && d < 2 &&
                   Vector2DotProduct(speed, Vector2Subtract(w->p, den)) > 0;
        if (ram || (bark && d < barkRadius()) || (dash && d < 2.26f)) {
            strike(w, dash || ram ? 3 : 1);
            continue;
        }
        if (d > 15 || w->hit)
            continue;
        float charge = .049f + .009f * difficulty;
        if (i % 3 == 2) {
            if (!w->windup) {
                w->direction = Vector2Normalize(Vector2Subtract(den, w->p));
                if (d < 13)
                    w->windup = 127;
            } else {
                w->windup--;
                if (w->windup == 91) {
                    shots[i] =
                        (Barb){w->p, Vector2Scale(w->direction, .205f + .018f * difficulty), 85};
                    ping(4);
                }
                if (w->windup >= 91)
                    continue;
                charge = d > 10 ? .036f : 0;
            }
        } else if (!w->windup) {
            w->direction = Vector2Normalize(Vector2Subtract(den, w->p));
            if (d < 5.4f)
                w->windup = 48;
        } else {
            w->windup--;
            charge = w->windup > 22 ? 0 : .275f;
        }
        w->p = Vector2Add(w->p, Vector2Scale(w->direction, charge));
        if (d < 1.18f && height < .78f && !invul && !ward && !dash) {
            w->hit = 68;
            if (hurt())
                return;
        }
    }
    if (barbStep(bark) || elderStep(bark))
        return;
    if (saved == 4 && !binding && !rescued && Vector2Length(den) < 4.75f) {
        leader = -1;
        handoff = 0;
        arrival = 1;
        speed = V(0, 0);
        height = 0;
        heading = orbit = 0;
        tell("TOGETHER AGAIN");
    }
}
