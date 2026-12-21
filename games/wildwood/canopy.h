#pragma once
// One-way landings. Run under a branch, or catch it on the descending
// part of a leap. The leaf edges extend a little beyond the solid crown.
typedef struct {
    Vector2 p;
    float y, radius;
} Perch;
static const Perch canopy[] = {{{-15, -9}, 2.55f, 2.55f},
                               {{-12, -14.4f}, 5.23f, 2.21f},
                               {{-15, -20}, 7.85f, 2.48f},
                               {{-12.4f, -26}, 10.47f, 2.86f}};
enum { ROOST = 3 };
static int perch, highest, nextPerch, featherFlash;
static bool feather;
static float perchView;
static bool onBranch(int i, Vector2 p) {
    return Vector2Distance(canopy[i].p, p) <= canopy[i].radius;
}
static void findLanding(float previous) {
    perch = -1;
    if (vy >= 0)
        return;
    for (int i = ROOST; i >= 0; i--) {
        if (previous < canopy[i].y || height > canopy[i].y || !onBranch(i, den))
            continue;
        perch = i;
        nextPerch = i + 1;
        height = canopy[i].y;
        if (i > highest) {
            highest = i;
            score += i == ROOST ? 1500 : 200;
            if (i == ROOST) {
                feather = true;
                featherFlash = 85;
                tell("FIREBIRD   SECOND LIFE");
            } else
                tell("CANOPY   +200");
            ping(i == ROOST ? 11 : 6 + i);
        }
        break;
    }
}
