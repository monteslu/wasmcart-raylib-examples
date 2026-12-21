#pragma once
// Synthesize once. Keep the rapid cannon short and quieter than a danger cue.
static void makeCue(short *out, int n) {
    unsigned seed = 709 + 461 * n;
    float phase = 0, low = 0;
    for (int i = 0; i < 6000; i++) {
        float t = i / 24000.f;
        seed = seed * 1664525u + 1013904223u;
        float noise = (seed >> 8) / 8388608.f - 1;
        low += .19f * (noise - low);
        float s;
        if (n < 2) {
            phase += (49 + 138 * expf(-47 * t)) * 2 * PI / 24000;
            s = (.69f * sinf(phase) + 1.2f * low) * expf(-13 * t) + noise * .35f * expf(-74 * t);
            if (n)
                s *= .76f;
        } else if (n == 3 || n == 8) {
            phase += (119 + (n == 8 ? 942 : 461) * expf(-37 * t)) * 2 * PI / 24000;
            s = (.39f * sinf(phase) + low) * expf(-26 * t);
            if (n == 8)
                s *= .38f;
        } else if (n == 5 || n == 9) {
            phase += (76 + 720 * t) * 2 * PI / 24000;
            s = (.44f * sinf(phase) + low + .15f * noise) * sinf(PI * 4 * t);
            if (n == 5)
                s += .25f * sinf(phase * 2.04f);
        } else if (n == 10) {
            phase += (260 + 1580 * t) * 2 * PI / 24000;
            s = .6f * sinf(phase + 1.3f * sinf(phase * 2)) * expf(-10 * t);
        } else {
            float p = 2 * PI * 293.66f * powf(2, n / 12.f) * t;
            s = .55f * sinf(p) * expf(-16 * t) + .18f * sinf(2.005f * p) * expf(-25 * t);
        }
        out[i] = 9800 * s * fminf(1, t * 600) * fminf(1, (.25f - t) * 80);
    }
}
