#pragma once
// Tuned glass and muted plucks. Cursor travel stays behind the blooms.
static void makeCue(short *out, int note) {
    const float pitch[] = {293.66f, 146.83f, 220,     329.63f, 392,     440,
                           493.88f, 587.33f, 659.25f, 587.33f, 783.99f, 880};
    float f = pitch[note];
    for (int i = 0; i < 6000; i++) {
        float t = i / 24000.f;
        float p = 2 * PI * f * t;
        float bell = sinf(p) + .32f * sinf(2.008f * p) * expf(-16 * t) +
                     .16f * sinf(3.95f * p) * expf(-39 * t);
        float amp = note == 0 ? .095f : note == 5 ? .17f : .29f;
        float envelope =
            (1 - expf(-600 * t)) * expf(-(note == 0 ? 44 : 14) * t) * fminf(1, (.25f - t) * 35);
        if (note >= 8)
            bell += .36f * sinf(1.501f * p);
        out[i] = 27000 * amp * envelope * bell;
    }
}
