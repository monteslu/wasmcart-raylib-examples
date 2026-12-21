// Vega follows the same course and clock, with no speed adjustment for race position.
typedef struct {
    float x, distance, rudder, velocity, height;
    int target, flight, jet;
} Pilot;
static Pilot vega;
static bool cockpit, drafting;
static int tow, sling;
static void grid(void) {
    vega = (Pilot){.x = -3, .distance = 11, .velocity = 16};
    cockpit = drafting = false;
    tow = sling = 0;
}
static void opponent(void) {
    if (vega.jet)
        vega.jet--;
    if (vega.flight)
        vega.flight--;
    if (vega.target < 24) {
        float intent = lane(vega.target) + sinf(vega.target * 2.27f + .52f) * 2.18f;
        float dx = vega.x - lateral;
        // Commit to one side before the two bows overlap. Leave room for a pass.
        if (fabsf(vega.distance - travel) < 7 && fabsf(dx) < 3.65f)
            intent = lateral + (dx > 0 ? 4.1f : -4.1f);
        float aim = Clamp((intent - vega.x) * .64f, -1, 1);
        vega.rudder = Lerp(vega.rudder, aim, .18f);
        vega.x = Clamp(vega.x + .225f * vega.rudder, -14, 14);
    }
    float cruise = (float[]){18, 22, 23.5f, 24}[difficulty];
    vega.velocity = Lerp(vega.velocity, vega.jet ? 35 : cruise, .085f);
    vega.distance += vega.velocity / 60;
    if (vega.target < 24 && vega.distance >= marker(vega.target)) {
        int i = vega.target++;
        float error = fabsf(vega.x - lane(i));
        if (rampGate(i) && error < 2.9f)
            vega.flight = FLIGHT;
        if (error < width() && (i % 2 == 0 || (difficulty >= EXPERT && i % 5 == 1)))
            vega.jet = (int[]){36, 66, 63, 69}[difficulty];
    }
    float f = vega.flight / (float)FLIGHT;
    vega.height = f * (1.3f + (1 - f) * 14);
    if (!vega.flight && rampGate(vega.target))
        vega.height = Clamp((vega.distance - marker(vega.target) + 7) / 7, 0, 1) *
                      Clamp((3.3f - fabsf(vega.x - lane(vega.target))) * 1.25f, 0, 1) * 1.3f;
    float gap = vega.distance - travel;
    if (fabsf(gap) < 4.6f && fabsf(vega.height - lift()) < 1.25f) {
        float side = vega.x > lateral ? 1 : -1;
        float separation = 3.24f * sqrtf(1 - gap * gap / (4.6f * 4.6f));
        if (fabsf(vega.x - lateral) < separation)
            vega.x = lateral + side * separation;
    }
    // Charge a free burst in the wake. Pull out to spend it.
    drafting = gap > 5 && gap < 23 && !air && !vega.flight && fabsf(vega.x - lateral) < 2.9f;
    if (sling)
        sling--;
    if (drafting && !sling) {
        if (tow < 30 && ++tow == 30)
            ping(10);
    } else if (tow == 30 && gap < 24 && fabsf(vega.x - lateral) >= 2.9f && !air) {
        sling = 55;
        turbo = 64;
        tow = 0;
        score += 350;
        ping(11);
    } else if (!drafting && tow)
        tow--;
}
