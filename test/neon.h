#include "collisions.h"
#include "glass.h"
#include "press.h"
#include "gallery.h"
#include "buyer.h"
#include "neon/wire_test.h"
#include "skyjack.h"
#include "dispatch.h"
static void checkTraffic(void) {
    reset();
    assert(blocked(pressVan));
    // Leave clearance for both intersecting lanes past the news truck.
    for (int i = 0; i <= 12; i++) {
        assert(!inVan(V(188.6f, 47 + i), 1.36f));
        assert(!inVan(V(179 + i, 60.6f), 1.36f));
    }
    assert(shouldYield(V(9, -9), V(1, 0), 12, V(0, 12)));
    assert(!shouldYield(V(9, -9), V(1, 0), 12, V(0, -12)));
    walking = false;
    driver = Vector2Add(traffic(4), V(0, -7));
    for (int i = 0; i < 35; i++) {
        elapsed += 1.f / 60;
        trafficStep();
    }
    assert(drivers[4].yieldTicks && !drivers[4].speed);
    assert(cameraLift > 2 && Vector2Distance(driver, traffic(4)) > 3);
    driver = V(0, 0);
    taken = (1u << 28) - 1;
    for (int i = 0; i < 100; i++)
        trafficStep();
    assert(!drivers[4].yieldTicks && drivers[4].speed > 8 && cameraLift < .05f);
}
static void checkGame(void) {
    assert(districtStart == 4);
    galleryRun();
    pressRun();
    checkTraffic();
    checkCrashes();
    mode = PLAY;
    reset();
    assert(onWire() && walking && nearbyRide() == 0);
    taps = 16;
    step();
    assert(roaming && !walking && !job && !wanted);
    taps = 0;
    driver = target;
    step();
    assert(!job);
    taps = 32;
    step();
    assert(job == 1);
    taps = 0;
    reset();
    taps = 16;
    step();
    step();
    taps = 0;
    step();
    assert(walking && onWire() && !wire.age);
    driver = V(157, 51);
    step();
    assert(roaming && gloveAvailable());
    driver = mica;
    step();
    assert(onWire() && !gloveAvailable());
    checkBuyer();
    districtStart = 0;
    FILE *trace = fopen(".work/neon-courier-input.txt", "w");
    assert(trace);
    for (int i = EASY; i <= REMIX; i++) {
        difficulty = i;
        mode = PLAY;
        reset();
        pad = taps = 0;
        for (tick = 1; tick < 240; tick++)
            step();
        assert(mode == PLAY && !job && deadline == 0);
        assert(walking && Vector2Distance(parked, driver) > 2);
        taps = 2;
        step();
        assert(jumpY > 0);
        taps = 16;
        step();
        assert(!walking && Vector2Distance(parked, driver) == 0);
        taps = 0;
        pad = 512;
        for (int j = 0; j < 70; j++)
            step();
        assert(motor < 0 && driver.y > 128);
        reset();
        pad = 0;
        driver = tokens[0];
        step();
        assert(scenic == 1 && score == 300);
        reset();
        walking = false;
        driver = target;
        step();
        assert(job == 1 && deadline > 0);
        for (tick = 1; tick < 1000 && mode == PLAY; tick++)
            step();
        assert(mode == END && !earned && danger >= 1);
        mode = PLAY;
        reset();
        assert(!danger && !job && !score);
        deadline = .001f;
        job = 1;
        step();
        assert(mode == END && !earned && deadline <= 0);
        mode = PLAY;
        reset();
        taps = 16;
        step();
        taps = 0;
        if (i == ARCADE)
            fprintf(trace, "16\n");
        const Vector2 stops[] = {{192, 64},    {192, -64},  {64, -64}, {-128, -64},
                                 {-128, -128}, {-128, 128}, {128, 128}};
        int order = 0;
        for (tick = 1; tick < 7000 && mode == PLAY; tick++) {
            Vector2 destination = stops[order];
            if (i == REMIX && order >= 2)
                destination.x = -destination.x;
            Vector2 to = Vector2Subtract(destination, driver);
            if ((order == 0 && job == 1) || (order == 2 && job == 2) || (order == 4 && job == 3) ||
                (order == 5 && job == 4) || ((order == 1 || order == 3) && Vector2Length(to) < 9)) {
                order++;
                destination = stops[order];
                if (i == REMIX && order >= 2)
                    destination.x = -destination.x;
                to = Vector2Subtract(destination, driver);
            }
            float angle = arc(atan2f(to.x, -to.y) - heading - .116f * steer);
            pad = 1;
            if (fabsf(angle) > .09f)
                pad |= angle > 0 ? 2048 : 1024;
            if (fabsf(angle) > .31f)
                pad |= 2;
            if (i == ARCADE)
                fprintf(trace, "%d\n", pad);
            step();
        }
        assert(mode == END && earned && job == 4 && score >= 4500);
    }
    fclose(trace);
    trace = fopen(".work/neon-input.txt", "w");
    assert(trace);
    for (int i = 0; i < 4; i++) {
        difficulty = i;
        mode = PLAY;
        reset();
        int order = 0;
        Vector2 stops[] = {{192, 0}, {0, 0}, {0, 128}, {128, 128}};
        for (tick = 1; tick < 3000 && mode == PLAY; tick++) {
            taps = 0;
            if (tick <= 181) {
                taps = tick == 44 ? 4 : tick == 82 ? 2 : 0;
                pad = ((tick >= 39 && tick <= 58) ? 0 : 8) | taps;
            } else if (tick <= 279)
                pad = 1;
            else if (tick <= 449)
                pad = 512;
            else if (tick == 450) {
                taps = 16;
                pad = 0;
            } else {
                if (order < 3 && Vector2Distance(driver, stops[order]) < 10)
                    order++;
                Vector2 v = Vector2Subtract(stops[order], driver);
                float a = arc(atan2f(v.x, -v.y) - heading - .116f * steer);
                pad = 1 | (fabsf(a) > .09f ? (a > 0 ? 2048 : 1024) : 0) | (fabsf(a) > .31f ? 2 : 0);
            }
            step();
            if (tick == 54)
                assert(arcLife);
            if (i == ARCADE)
                fprintf(trace, "%d\n", pad | taps);
        }
        assert(mode == END && !strcmp(result, "MONEY BANKED") && cash == 2500 && wanted == 0 &&
               score >= 3300);
        mode = PLAY;
        reset();
        pad = taps = 0;
        beginRaid(0);
        for (tick = 1; tick < 1500 && mode == PLAY; tick++)
            step();
        assert(mode == END && !earned && !armor);
        mode = PLAY;
        reset();
        driver = traffic(9);
        taps = 16;
        step();
        assert(!walking && ride && wanted && taken);
        taps = 0;
    }
    fclose(trace);

    // The tougher vaults need a timed jump before the sentry fires.

    for (int i = 0; i < 4; i++)
        for (int k = 0; k < 3; k++) {
            difficulty = i;
            mode = PLAY;
            districtStart = k;
            banked = 0;
            reset();
            taps = 0;
            for (tick = 1; tick < 650 && mode == PLAY && !cash; tick++) {
                pad = raid < 0 || remaining() ? 8 : 1;
                taps = 0;
                for (int j = 0; j < 5; j++)
                    if (guards[j].hp && guards[j].charge == 11)
                        taps = 2;
                pad |= taps;
                step();
            }
            assert(cash == payouts[k] && armor > 0 && wanted == rankAt(k));
        }

    // A searchlight can reacquire someone who slipped the ground units.
    raid = 0;
    wanted = 2;
    airTicks = 0;
    driver = V(vaults[0].x, vaults[0].y + 17);
    flySearch();
    assert(illuminated);
    driver.x -= 9;
    flySearch();
    assert(!illuminated);
    wanted = 0;
    driver = V(192, 192);
    alertCops(4);
    for (int i = 0; i < wanted; i++) {
        assert(!blocked(patrol[i]) && Vector2Distance(patrol[i], driver) > 44);
        for (int j = 0; j < i; j++)
            assert(Vector2Distance(patrol[i], patrol[j]) > 12);
    }
    // An early pulse misses, a timed catch turns a charged shot back on its sender.
    for (int timing = 0; timing < 2; timing++) {
        mode = PLAY;
        districtStart = 0;
        banked = pad = taps = 0;
        reset();
        beginRaid(0);
        int before = armor;
        for (tick = 1; tick <= 54; tick++) {
            taps = tick == (timing ? 44 : 12) ? 4 : 0;
            step();
        }
        assert(armor == before - 1 + timing);
        assert(guards[0].hp == (timing ? 2 : 6));
        assert(!!arcLife == timing && gloveWait > 0);
        taps = 4;
        step();
        assert(gloveWait < GLOVE_RECOVERY);
    }
    reset();
    assert(!gloveWait && !arcLife);
    checkSkyjack();
    checkWire();
    checkDispatch();
    glassRun();
}
