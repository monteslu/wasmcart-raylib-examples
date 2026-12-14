// Compile against the actual game state machines, stubbing only the host boundary.
#include <assert.h>
#include <stdio.h>
#define RAYMATH_STATIC_INLINE
#define main cart_main
#include GAME
#undef main

static int button, saved;
bool IsGamepadAvailable(int pad) { return true; }
int GetRandomValue(int min, int max) { return min + rand() % (max - min + 1); }
bool IsKeyPressed(int key) { return false; }
bool IsKeyDown(int key) { return false; }
bool IsGamepadButtonPressed(int pad, int key) { return !pad && key == button; }
bool IsGamepadButtonDown(int pad, int key) { return IsGamepadButtonPressed(pad, key); }
float GetGamepadAxisMovement(int pad, int axis) { return 0; }
void PlaySound(Sound sound) {}
bool SaveFileData(const char *file, const void *data, int n) {
    assert(n == sizeof(int));
    saved = *(const int *)data;
    return true;
}
Color GetColor(unsigned int c) { return WHITE; }
bool CheckCollisionCircleRec(Vector2 p, float radius, Rectangle r) {
    return Vector2Distance(p, V(Clamp(p.x, r.x, r.x + r.width), Clamp(p.y, r.y, r.y + r.height))) <=
           radius;
}
int main(void) {
#ifdef PARTY
    wcPartyReset(&party, 4);
#endif
#if defined(RACE) || defined(DOUBLES)
    matchMode = true;
#endif
    reset();
    mode = PLAY;
#if defined(PARTY) && !defined(SUNSKIP) && !defined(COURT)
    // CPU-only simulations keep controller input out of the outcome.
    for (int run = 0; run < 12; run++) {
        reset();
        mode = PLAY;
        for (tick = 1; tick < 18000 && mode == PLAY; tick++)
            step();
        printf("%s round %d in %d ticks, score %d\n", NAME, run, tick, score);
        assert(mode == END && score > 0);
    }
#ifdef MODE_PICKER
    assert(saved == matchBest);
#else
    assert(saved == best);
#endif
    return 0;
#elif defined(MOTH)
    for (int level = 0; level < 12; level++) {
        assert(stage == level);
        for (int i = 0; i < side * side; i++) {
            cursor = i;
            for (int n = 0; n < 4 && cell[i] != answer[i]; n++) {
                button = A;
                step();
            }
            assert(cell[i] == answer[i]);
        }
        assert(lightCount == side * side);
        button = 0;
        for (int i = 0; i < 81; i++)
            step();
    }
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
    assert(mode == END && score > 0 && saved == score);
    printf("%s win and save passed\n", NAME);
}
