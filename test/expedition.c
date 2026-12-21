// Exercise the actual cart simulation with a pad and an in-memory save boundary.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define RAYMATH_STATIC_INLINE
#define main cart_main
#include GAME
#undef main

static int pad, taps;
static int flag(int key) {
    if (key == GAMEPAD_BUTTON_LEFT_TRIGGER_1)
        return 16;
    if (key == GAMEPAD_BUTTON_RIGHT_TRIGGER_1)
        return 32;
    if (key == GAMEPAD_BUTTON_RIGHT_FACE_LEFT)
        return 4;
    if (key == GAMEPAD_BUTTON_RIGHT_FACE_UP)
        return 8;
    return key == A   ? 1
           : key == B ? 2
           : key == U ? 256
           : key == D ? 512
           : key == L ? 1024
           : key == R ? 2048
                      : 0;
}
bool IsGamepadAvailable(int i) { return i == 0; }
bool IsGamepadButtonPressed(int i, int key) { return i == 0 && (taps & flag(key)); }
bool IsGamepadButtonDown(int i, int key) { return i == 0 && (pad & flag(key)); }
bool IsKeyPressed(int key) { return false; }
bool IsKeyDown(int key) { return false; }
float GetGamepadAxisMovement(int i, int a) { return 0; }
bool SaveFileData(const char *name, const void *data, int n) { return n == sizeof(int); }
void PlaySound(Sound s) {}
int GetRandomValue(int first, int last) { return first + rand() % (last - first + 1); }
Color GetColor(unsigned int c) { return WHITE; }
#include CHECK
int main(void) {
    mode = PLAY;
    reset();
    checkGame();
    printf("%s simulation passed\n", NAME);
}
