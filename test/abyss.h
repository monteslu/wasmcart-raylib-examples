#include "wreck.h"
static void checkAbyss(void) {
    mode = PLAY;
    difficulty = ARCADE;
    tick = button = 0;
    reset();
    testBoarding();
    dive.p = station[0];
    pad = 4;
    for (int i = 0; i < 70; i++) {
        tick++;
        step();
    }
    assert(!dive.stage && !dive.scanned && !dive.service);
    hullLoss();
    assert(dive.leak && dive.hull == dive.maximum - 1);
    for (int i = 0; i < 94; i++) {
        tick++;
        step();
    }
    assert(dive.hull == dive.maximum && !dive.leak && dive.parts == 2);
    pad = 2;
    for (int i = 0; i < 261; i++) {
        tick++;
        step();
    }
    assert(dive.lockout && !dive.quiet);
    pad = 0;
    for (int i = 0; i < 148; i++) {
        tick++;
        step();
    }
    assert(!dive.lockout && dive.charge > 140);
    for (int tier = EASY; tier <= REMIX; tier++) {
        mode = PLAY;
        difficulty = tier;
        tick = pad = button = 0;
        reset();
        assert(!dive.stage && dive.hull == dive.maximum);
        while (tick < 12000 && mode == PLAY) {
            tick++;
            step();
        }
        assert(mode == END && (dive.hull == 0 || dive.air <= 0));
        mode = PLAY;
        tick = pad = button = 0;
        reset();
        FILE *trace = tier == ARCADE ? fopen(".work/brine-input.txt", "w") : NULL;
        if (tier == ARCADE)
            assert(trace);
        bool quiet = false, decoy = false, sonarUsed = false;
        int waypoint = 0, interiors = 0;
        while (mode == PLAY && tick < 10500) {
            if (suit.inside) {
                if (!suit.time && trace)
                    printf("Entered %d at %d\n", dive.stage, tick);
                pad = suitPilot(&waypoint);
                if (trace)
                    fprintf(trace, "%d\n", pad);
                tick++;
                step();
                if (!suit.inside) {
                    if (trace)
                        printf("Exited %d at %d\n", dive.stage - 1, tick);
                    waypoint = 0;
                    interiors++;
                }
                continue;
            }
            Vector2 target = station[dive.stage];
            float dist = Vector2Distance(target, dive.p);
            if (target.x - dive.p.x > 122) {
                Vector2 span = channel(dive.p.x + 91);
                target.y = .5f * (span.x + span.y);
            }
            Vector2 error = Vector2Subtract(target, Vector2Add(dive.p, Vector2Scale(dive.v, 7)));
            pad = (error.x > 3    ? 2048
                   : error.x < -3 ? 1024
                                  : 0) |
                  (error.y > 7    ? 512
                   : error.y < -7 ? 256
                                  : 0);
            if (!dive.scanned && !dive.pulse && dist < 420) {
                pad |= 1;
                sonarUsed = true;
            }
            if (moored() && dive.scanned)
                pad = 4;
            else if (dive.leak && dive.parts)
                pad = 4;
            if (dive.alarm) {
                if (dive.voices % 2 == 0 && dive.darts) {
                    if (!dive.decoy)
                        pad |= 8;
                    decoy = true;
                } else if (!dive.decoy) {
                    pad |= 2;
                    quiet = true;
                }
            }
            if (trace)
                fprintf(trace, "%d\n", pad);
            tick++;
            step();
        }
        if (trace)
            fclose(trace);
        printf("Journey %d, tick %d, stage %d, waypoint %d, air %d, suit %.0f %.0f\n", tier, tick,
               dive.stage, waypoint, dive.air, suit.p.x, suit.p.y);
        assert(interiors == 3);
        assert(mode == END && dive.stage == 3 && dive.hull > 0 && dive.air > 0 && quiet && decoy &&
               sonarUsed);
    }
}
