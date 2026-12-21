#pragma once
// Bubbles rise through a muted marimba chord. Each diver has a distinct
// launch interval, so a ready special can be heard through the music.
static void makeCue(short *out, int note) {
    const float notes[] = {147, 196, 220,     247,     293.66f, 330,
                           392, 440, 493.88f, 587.33f, 659.25f, 783.99f};
    float f = notes[note];
    for (int i = 0; i < 6000; i++) {
        float t = i / 24000.f;
        float p = 2 * PI * f * (t - .018f * (1 - expf(-38 * t)));
        float attack = 1 - expf(-780 * t);
        float body = sinf(p) + .25f * sinf(p * 2.024f) * expf(-30 * t);
        if (note >= 8) {
            float u = fmaxf(0, t - .053f);
            body += .56f * sinf(2 * PI * f * u * 1.5f) * (1 - expf(-180 * u));
        }
        out[i] = 5200 * body * attack * expf(-15 * t) * fminf(1, 32 * (.25f - t));
    }
}
