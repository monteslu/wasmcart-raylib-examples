// Compile against the actual game state machines, stubbing only the host boundary.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define RAYMATH_STATIC_INLINE
#define main cart_main
#include GAME
#undef main

static int button, saved;
#if defined(CIRCUIT) || defined(REEF)
static int wing[4];
#endif
#if defined(BRINE) || defined(SUNSKIP) || defined(CIRCUIT) || defined(MOTH) || defined(REEF) || defined(COURT)
static int pad;
#endif
bool IsGamepadAvailable(int pad) { return true; }
int GetRandomValue(int min, int max) { return min + rand() % (max - min + 1); }
bool IsKeyPressed(int key) { return false; }
bool IsKeyDown(int key) { return false; }
bool IsGamepadButtonPressed(int port, int key) {
#if defined(BRINE) || defined(SUNSKIP) || defined(CIRCUIT) || defined(MOTH) || defined(REEF) || defined(COURT)
    int flag = key == A ? 1 : key == GAMEPAD_BUTTON_RIGHT_FACE_LEFT ? 4 :
               key == GAMEPAD_BUTTON_RIGHT_FACE_UP ? 8 :
               key == GAMEPAD_BUTTON_LEFT_TRIGGER_1 ? 16 :
               key == GAMEPAD_BUTTON_RIGHT_TRIGGER_1 ? 32 : key == B ? 2 : key == U ? 256 : key == D ? 512 : key == L ? 1024 : key == R ? 2048 : 0;
#if defined(CIRCUIT) || defined(REEF)
    if (port > 0 && port < 4 && (wing[port] & flag))
        return true;
#endif
    if (!port && (pad & flag))
        return true;
#endif
    return !port && key == button;
}
bool IsGamepadButtonDown(int pad, int key) { return IsGamepadButtonPressed(pad, key); }
float GetGamepadAxisMovement(int pad, int axis) { return 0; }
void PlaySound(Sound sound) {}
bool SaveFileData(const char *file, const void *data, int n) {
    assert(n == sizeof(int));
    if (!strcmp(file, "record") || !strcmp(file, "match-record") || !strcmp(file,"story-record"))
        saved = *(const int *)data;
    return true;
}
Color GetColor(unsigned int c) { return WHITE; }
bool CheckCollisionCircleRec(Vector2 p, float radius, Rectangle r) {
    return Vector2Distance(p, V(Clamp(p.x, r.x, r.x + r.width), Clamp(p.y, r.y, r.y + r.height))) <=
           radius;
}
#ifdef BRINE
// Fly the actual sub with digital inputs and its normal physics.
// After sweeping each depth return up through the gap on the right.
static void navigate(void) {
    static const int route[][2] = {
        {400, 127}, {96, 127},  {685, 127}, {400, 127}, {400, 82},  {400, 205}, {361, 209},
        {400, 225}, {620, 225}, {723, 251}, {655, 305}, {110, 305}, {400, 305}, {400, 395},
        {45, 395},  {400, 395}, {400, 305}, {620, 305}, {620, 225}, {400, 225}, {400, 82}};
    int waypoint = 0;
    FILE *log = fopen(".work/dive-input.txt", "w");
    assert(log);
    for (tick = 1; tick <= 12000 && mode == PLAY; tick++) {
        int oldLevel = level;
        Vector2 target = V(route[waypoint][0], route[waypoint][1]);
        Vector2 error = Vector2Subtract(target, Vector2Add(boat, Vector2Scale(vel, 6)));
        pad = (error.x > 3    ? 2048
               : error.x < -3 ? 1024
                              : 0) |
              (error.y > 3    ? 512
               : error.y < -3 ? 256
                              : 0);
        for (int j = 0; j < jellies(); j++)
            if (!sonar && Vector2Distance(jelly(j), boat) < 57)
                pad |= 2;
        if (rayActive() && !sonar && Vector2Distance(rayPos(), boat) < 84)
            pad |= 2;
        fprintf(log, "%d\n", pad);
        step();
        if (oldLevel != level)
            waypoint = 0;
        else if (Vector2Distance(boat, target) < 10 &&
                 waypoint + 1 < (int)(sizeof route / sizeof *route))
            waypoint++;
        if (tick % 500 == 0)
            printf("dive %d L%d #%d %g %g bank%d cargo%d lives%d\n", tick, level, waypoint, boat.x,
                   boat.y, bank, cargo, lives);
    }
    fclose(log);
    assert(mode == END && level == 4 && lives > 0);
    printf("Five reefs cleared with directional inputs in %d ticks\n", tick - 1);
    pad = 0;
}
#endif

#ifdef MOTH
#include "moth-upgrade.h"
#include "silk.h"
#elif defined(REEF)
#include "reef-upgrade.h"
#include "ink.h"
#elif defined(CIRCUIT)
#include "mantis.h"
#elif defined(COURT)
#include "court-upgrade.h"
#endif

static void mechanics(void) {
    mode = PLAY;
    reset();
#if defined(REEF)
    checkInk();
    checkReef();
    for (int i = 0; i < 4; i++)
        party.device[i] = i;
    crownWait = 0;
    carrier = 1;
    divers[0].p = V(340, 225);
    divers[1].p = V(400, 225);
    button = B;
    step();
    assert(carrier == 0 && divers[1].stun);
    button = 0;
    divers[0].p = dock(0);
    step();
    assert(carrier == -1 && divers[0].bank >= 50 && crownWait > 0);
#elif defined(CIRCUIT)
    mantisTests();
    hunt = false;
    reset();
    nodes[0].dash = 100;
    nodes[0].v = V(10, 0);
    nodes[1].p = Vector2Add(nodes[0].p, V(40, 0));
    nodes[1].jump = 50;
    shove(0);
    assert(!nodes[1].pushed);
    nodes[1].jump = 0;
    shove(0);
    assert(nodes[1].pushed && nodes[1].v.x > 0);
    Rail beam = {.pos = nodes[0].p.x + 17, .speed = 4, .vertical = true};
    counter(0, &beam); // Dashing in the same direction is a dodge.
    assert(!beam.reflectedBy && beam.speed == 4);
    beam.speed = -4;
    nodes[0].jump = 47;
    counter(0, &beam);
    assert(!beam.reflectedBy);
    nodes[0].jump = 0;
    counter(0, &beam);
    assert(beam.reflectedBy == 1 && beam.speed == 4 && nodes[0].inv);
    nodes[0].dash = 102;
    nodes[0].v.x = -10;
    counter(0, &beam);
    assert(beam.speed == 4); // One reversal per beam.
    difficulty = REMIX;
    rails[0] = (Rail){799, 6, 0, true};
    step();
    assert(rails[0].returning && rails[0].speed < 0 && rails[0].warn);
#elif defined(RACE)
    tick = 150;
    pilots[1].z = 12;
    pilots[2].x = 15;
    step();
    assert(pilots[0].drafting && !pilots[1].drafting && !pilots[2].drafting);
    assert(pilots[0].gas > pilots[2].gas);
#elif defined(SUNSKIP)
    gate = 1;
    Vector3 target = bonus(ring(gate), gate);
    x = target.x;
    y = target.y;
    path = -target.z;
    fuel = 10;
    step();
    assert(bonusHit && score == 500 && fuel > 50);
#elif defined(COURT) || defined(DOUBLES)
#ifdef COURT
    checkRally();
    testStarfall();
#endif
    Vector2 regular = V(5, -9);
    Vector2 lob = shot(regular, -1, 0, V(235, 230));
    Vector2 drop = shot(regular, 1, 1, V(565, 200));
    assert(lob.y < regular.y && drop.y > regular.y && drop.x < 0);
#elif defined(BRINE)
    boat = vent();
    air = 300;
    step();
    assert(air > 700 && ventCool);
    boat = treasure();
    step();
    assert(relic == 1);
    air = 1;
    step();
    assert(!relic && lives == 2);
    boat = treasure();
    step();
    boat = V(400, 80);
    step();
    assert(relic == 2 && lives == 3 && score >= 750);
#elif defined(MOTH)
    checkSilk();
    checkHarvest();
    for (difficulty = 0; difficulty <= REMIX; difficulty++) {
        for (stage = 0; stage < 12; stage++) {
            garden();
            int count = 0;
            for (int i = 0; i < side * side; i++) {
                int m = rotateTile(i, cell[i], false);
                assert(rotateTile(i, m, true) == cell[i]);
                while (cell[i] != answer[i]) {
                    cell[i] = rotateTile(i, cell[i], false);
                    count++;
                }
            }
            illuminate();
            assert(count == par && lightCount == side * side);
        }
    }
#endif
#ifdef PARTY
    wcPartyReset(&party, 4);
#endif
    difficulty = ARCADE;
    score = tick = 0;
    mode = TITLE;
}

#ifdef BRINE
#include "abyss.h"
#elif defined(SUNSKIP)
#include "rescue.h"
#endif
int main(void) {
#ifdef BRINE
    abyssMode=false;
#elif defined(RACE_GAME)
    rescueMode=false;
#endif
#ifdef PARTY
    wcPartyReset(&party, 4);
#endif
#if defined(RACE) || defined(DOUBLES)
    matchMode = true;
#endif
    mechanics();
    reset();
    mode = PLAY;
#if defined(PARTY) && !defined(SUNSKIP) && !defined(COURT)
    // CPU-only simulations keep controller input out of the outcome.
    for (int run = 0; run < 48; run++) {
        difficulty = run / 12;
        if (run % 12 == 0)
            best = 0;
#ifdef MODE_PICKER
        if (run % 12 == 0)
            matchBest = 0;
#endif
        reset();
        mode = PLAY;
        for (tick = 1; tick < 18000 && mode == PLAY; tick++)
            step();
        printf("%s round %d in %d ticks, score %d\n", NAME, run, tick, score);
        assert(mode == END && score > 0 && medals == 0);
        if (run == 23) {
#ifdef MODE_PICKER
            assert(saved == matchBest);
#else
            assert(saved == best);
#endif
        }
    }
    return 0;
#elif defined(MOTH)
    FILE *trace = fopen(".work/moth-gardens-input.txt", "w");
    assert(trace);
    for (int level = 0; level < 12; level++) {
        assert(stage == level);
        for (int i = 0; i < side * side; i++) {
            while (cell[i] != answer[i] && !solved) {
                int x = i % side - cursor % side, y = i / side - cursor / side;
                pad = x ? (x > 0 ? 2048 : 1024) : y ? (y > 0 ? 512 : 256) : 1;
                tick += 2;
                fprintf(trace, "%d\n0\n", pad);
                step();
                pad = 0;
                step();
            }
        }
        assert(lightCount == side * side && moves == par);
        fprintf(stderr, "Garden %d solved at %d\n", level + 1, tick);
        while (solved && mode == PLAY) {
            tick++;
            fprintf(trace, "0\n");
            step();
        }
    }
    fclose(trace);
#elif defined(BRINE)
    boat = pearl[0];
    step();
    assert(cargo == 1);
    boat = V(400, 80);
    step();
    assert(bank == 1 && cargo == 0);
    boat = pearl[1];
    step();
    assert(cargo == 1);
    air = 1;
    step();
    assert(lives == 2 && found[0] && !found[1] && bank == 1);
    for (int k = 0; k < 5; k++) {
        assert(level == k);
        for (int i = bank; i < goal(); i++) {
            boat = pearl[i];
            vel = V(0, 0);
            step();
        }
        boat = V(400, 80);
        vel = V(0, 0);
        step();
    }
#elif defined(SUNSKIP)
    for (int i = 0; i < 36; i++) {
        Vector3 r = ring(i);
        x = r.x;
        y = r.y;
        path = -r.z - .01f;
        step();
        assert(gate == i + 1 && combo == gate);
    }
    assert(hull == 5);
#elif defined(COURT)
    for (int i = 0; i < 7; i++) {
        wait = 0;
        ball = V(500, 370);
        v = V(0, 1);
        step();
        assert(side[0].points == i + 1);
    }
#endif
    assert(mode == END && score > 0 && saved == score && medals == 2);
#ifdef BRINE
    mode = PLAY;
    reset();
    navigate();
    abyssMode=true;
#elif defined(SUNSKIP)
    rescueMode=true;
#endif
#if defined(BRINE) || defined(SUNSKIP)
    pad = button = saved = best = medals = score = tick = age = 0;
    mode=PLAY;
    difficulty=ARCADE;
    reset();
#ifdef BRINE
    checkAbyss();
#else
    checkRescue();
#endif
#endif
    printf("%s win and save passed\n", NAME);
}
