#pragma once
// One-shot synthesis at load time. The noise filter and phase reset per cue
// so effects are reproducible and never consume gameplay's random numbers.
static void makeCue(short *out, int n) {
    unsigned seed = 14701 + 719 * n;
    float low = 0, phase = 0;
    const float root = (float[]){0, 294, 220, 392, 330, 196, 165}[SHOWCASE];
    float freq = root * powf(2, n / 12.f);
    bool impact = !n || (SHOWCASE == 5 && (n == 8 || n == 11)) ||
                  (SHOWCASE == 6 && (n == 1 || n == 4 || n == 9));
    bool boost =
        (SHOWCASE == 1 && n == 9) || (SHOWCASE == 2 && n == 8) || (SHOWCASE == 5 && n == 10);
    for (int i = 0; i < 6000; i++) {
        float t = i / 24000.f;
        seed = seed * 1664525u + 1013904223u;
        float white = (seed >> 8) / 8388608.f - 1;
        low += .23f * (white - low);
        float s;
        if (SHOWCASE==2 && n==3) {
            phase+=(79+660*expf(-57*t))*2*PI/24000;
            s=.72f*white*expf(-86*t)+(.56f*sinf(phase)+.77f*low)*expf(-26*t);
            if(t>.074f) s+=.19f*white*expf(-42*(t-.074f));
        } else if (impact) {
            phase += (54 + freq * .46f * expf(-42 * t)) * 2 * PI / 24000;
            s = (.68f * sinf(phase) + 1.3f * low) * expf(-15 * t) + white * .42f * expf(-80 * t);
        } else if (boost) {
            phase += (75 + 810 * t) * 2 * PI / 24000;
            s = (.38f * sinf(phase) + .85f * low + .18f * white) * sinf(PI * t * 4);
        } else if (SHOWCASE == 3 && n == 2) {
            phase += (235 + 435 * expf(-20 * t)) * 2 * PI / 24000;
            s = (.53f * sinf(phase + 1.3f * sinf(phase * 2)) + .55f * low) * expf(-12 * t);
        } else if (SHOWCASE == 5 && n == 3) {
            phase += (120 + 850 * expf(-54 * t)) * 2 * PI / 24000;
            s = (.32f * sinf(phase) + low) * expf(-35 * t);
        } else {
            float p = 2 * PI * freq * t * (n == 5 && SHOWCASE == 3 ? .64f + 2 * t : 1);
            s = .62f * sinf(p) * expf(-17 * t) + .21f * sinf(p * 2.005f) * expf(-23 * t);
            if (SHOWCASE == 4 || SHOWCASE == 6)
                s += .19f * sinf(p * 2.73f) * expf(-12 * t);
        }
        out[i] = 11500 * s * fminf(1, t * 600) * fminf(1, (.25f - t) * 80);
    }
}
