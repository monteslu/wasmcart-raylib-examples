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
// Each flower has its own orbit. Derive both the platform and rider's
// movement from simulation time so pausing never moves the landing.
static const Perch flowersEast[] = {{{-6, -29.6}, 11.8, 2.14},   {{.75, -33}, 13.2, 2.01},
                                    {{7.9, -35}, 12.2, 2.32},    {{14.7, -32}, 14.1, 1.87},
                                    {{21.5, -34.4}, 13.8, 2.13}, {{28.9, -34}, 12.2, 2.51}};
enum { BLOOMS = sizeof flowersEast / sizeof *flowersEast, LAST = ROOST + BLOOMS };
static int sung, bell;
static Perch platform(int i, int now) {
    if (i <= ROOST)
        return canopy[i];
    int k = i - ROOST - 1;
    Perch b = flowersEast[k];
    float a = now * (.015f + .0024f * k) + k * 2.39f;
    b.p.x += .52f * sinf(a);
    b.p.y += (k == 0 ? .31f : 1.25f) * cosf(a);
    b.y += .39f * sinf(1.39f * a);
    return b;
}
static int perch, highest, nextPerch, featherFlash;
static bool feather;
static float perchView;
static bool onBranch(int i, Vector2 p) {
    Perch b = platform(i, tick);
    return Vector2Distance(b.p, p) <= b.radius;
}
static void findLanding(float previous) {
    perch = -1;
    if (vy >= 0)
        return;
    for (int i = highest == ROOST ? LAST : ROOST; i >= 0; i--) {
        Perch b = platform(i, tick);
        if (previous < platform(i, tick - 1).y || height > b.y || !onBranch(i, den))
            continue;
        perch = i;
        nextPerch = i + 1;
        height = b.y;
        if (i > ROOST) {
            if (i == ROOST + 1 + sung) {
                sung++;
                bell = 45;
                score += sung == BLOOMS ? 1800 : 350;
                ping(5 + sung);
                tell(sung == BLOOMS ? "SKY SONG   +1800" : "WINDFLOWER   +350");
            }
            break;
        }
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
