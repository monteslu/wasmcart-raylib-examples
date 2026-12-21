#pragma once

// Coordinates are measured in hull-view pixels, depth increases downwards.
// The four beacons open in order. The pilot can turn back at any time.
static const Vector2 station[] = {{956, 622}, {2180, 850}, {3510, 719}, {4680, 184}};
static const char *const taskName[] = {"SEARCH THE WRECK", "RESCUE THE DIVERS",
                                       "OPEN THE FLOODGATE", "SURFACE"};
static const char *const radio[] = {"SABLE, the wreck is still transmitting. Ping to find it.",
                                    "A distress call. Six divers trapped below the ice.",
                                    "Six aboard. Shut down the gate before it hears us.",
                                    "Escape shaft open! Take everyone to the surface."};
typedef struct {
    Vector2 p, v, echo, beast, lure, dash, camera;
    int stage, hull, maximum, air, tank, parts, darts, facing, voices;
    int pulse, decoy, damage, repair, service, hail, alarm, safety, heading, attack, repelled, leak;
    float noise;
    bool quiet, scanned;
    int charge, lockout;
} Expedition;
static Expedition dive;
static float diveMusicVolume(void) {
    static float level = .37f;
    float target = dive.quiet    ? .12f
                   : dive.attack ? .73f
                   : dive.alarm  ? .59f
                                 : .31f + dive.noise * .0018f;
    level = Lerp(level, target, .043f);
    return level;
}
enum { PING, CREAK, BELLOW, BREACH, VALVE, SONG, BAIT, ALERT, CUES };
static Sound cues[CUES];
static bool audioReady;
static void signalCue(int i) {
    if (audioReady)
        PlaySound(cues[i]);
}
static void underwaterAudio(void) {
    if (audioReady)
        return;
    // One-time dry synthesis. Slower echoes are baked into the buffers so
    // a second ping never cuts off the creature or machinery.
    static short samples[48000];
    unsigned key = 153;
    for (int k = 0; k < CUES; k++) {
        float phase = 0, low = 0, deep = 0;
        int n = k == BELLOW || k == CREAK ? 48000 : k == PING || k == SONG ? 36000 : 18300;
        for (int i = 0; i < n; i++) {
            key = key * 1664525u + 1013904223u;
            float u = i / (float)n, t = i / 24000.f;
            float noise = (key >> 8) / 8388608.f - 1;
            low += .11f * (noise - low);
            deep += .027f * (noise - deep);
            float s;
            if (k == PING) {
                float a = 2 * PI * t * 1088;
                s = (.67f * sinf(a) + .18f * sinf(1.99f * a)) * expf(-6 * t);
                if (i > 6800)
                    s += .33f * samples[i - 6800] / 13800;
            } else if (k == BELLOW) {
                phase += 2 * PI * (76 - 43 * u + 8 * sinf(t * 8) + 3 * sinf(t * 21)) / 24000;
                s = (.41f * sinf(phase) + .37f * sinf(phase * 2.01f) + .19f * sinf(phase * 3.14f) +
                     .86f * deep) *
                    sinf(PI * u);
            } else if (k == CREAK) {
                phase += 2 * PI * (132 + 38 * sinf(u * 7) + 17 * sinf(u * 26)) / 24000;
                s = (.12f * sinf(phase + sin(phase * 2.7f)) + .42f * deep) * sinf(PI * u) *
                    (.67f + .33f * sinf(54 * t));
            } else if (k == BREACH) {
                phase += 2 * PI * (48 + 210 * expf(-28 * t)) / 24000;
                s = (.75f * sinf(phase) + 2.16f * low + .46f * noise) * expf(-6 * t);
            } else if (k == VALVE)
                s = (low * .78f + .33f * sinf(t * 1444) * expf(-9 * t)) * sinf(PI * u);
            else if (k == SONG)
                s = (.29f * sinf(2 * PI * 329 * t) + .21f * sinf(2 * PI * 493 * t)) *
                    expf(-2.5f * t);
            else if (k == BAIT)
                s = (.46f * sinf(t * 3140 + 11 * sinf(t * 72)) + .25f * low) * (1 - u);
            else
                s = .32f * sinf(t * 1830) * sinf(PI * u) * (.51f + .49f * sinf(t * 22));
            samples[i] = Clamp(s, -1, 1) * 13800 * fminf(1, t * 221) * fminf(1, (1 - u) * 49);
        }
        cues[k] = LoadSoundFromWave((Wave){.data = samples,
                                           .frameCount = n,
                                           .sampleRate = 24000,
                                           .sampleSize = 16,
                                           .channels = 1});
    }
    audioReady = true;
}
// Staggered profiles create vertical shafts, a narrow saddle and a deep bowl.
static Vector2 channel(float x) {
    static const Vector2 section[] = {{96, 458},   {142, 630}, {257, 728}, {354, 845},  {488, 903},
                                      {372, 726},  {311, 681}, {492, 843}, {617, 1069}, {739, 1198},
                                      {688, 1162}, {585, 971}, {393, 879}, {487, 937},  {612, 1027},
                                      {484, 876},  {326, 678}, {222, 579}, {23, 420},   {-96, 342}};
    float u = Clamp(x / 254.f, 0, 18.999f);
    int j = (int)u;
    float f = u - j;
    Vector2 span = Vector2Lerp(section[j], section[j + 1], f * f * (3 - 2 * f));
    span.x += 21 * sinf(x * .0143f) + 10 * cosf(x * .024f + 1.7f);
    span.y += 24 * sinf(x * .0117f) + 14 * sinf(x * .029f - .3f);
    return span;
}
static void resetDive(void) {
    score = 0;
    dive = (Expedition){.charge = 260,
                        .p = V(111, 285),
                        .beast = V(802, 202),
                        .heading = -1,
                        .facing = 1,
                        .hail = 188,
                        .parts = 3,
                        .darts = difficulty == EASY ? 5 : 3,
                        .hull = difficulty == EASY     ? 5
                                : difficulty == ARCADE ? 4
                                                       : 3};
    dive.tank = dive.air = difficulty == EASY ? 10680 : difficulty == ARCADE ? 8470 : 6680;
    dive.maximum = dive.hull;
    dive.camera = Vector2Subtract(dive.p, V(302, 223));
}
static bool moored(void) { return Vector2Distance(dive.p, station[dive.stage]) < 85; }
static void hullLoss(void) {
    if (dive.damage)
        return;
    dive.hull--;
    dive.leak = 1;
    dive.damage = 93;
    dive.repair = dive.service = 0;
    signalCue(BREACH);
    if (dive.hull <= 0)
        finish("HULL IMPLODED", false);
}
static void callBeast(void) {
    Expedition *d = &dive;
    d->heading = (d->voices++ % 2 == 0) ? -1 : 1;
    // The first attack always comes from the direction of the first ping.
    d->beast = Vector2Add(d->p, V(-d->heading * 604, 84 * sinf(tick * .016f)));
    d->alarm = 114;
    d->noise = 100;
    signalCue(BELLOW);
}
static void stalk(void) {
    Expedition *d = &dive;
    if (d->safety)
        d->safety--;
    if (d->attack) {
        d->attack--;
        d->beast = Vector2Add(d->beast, d->dash);
        if (Vector2Distance(d->beast, d->p) < 70)
            hullLoss();
        if (!d->attack) {
            d->safety = 140;
            d->alarm = 0;
            d->noise = 5;
        }
    } else if (d->alarm) {
        Vector2 target = d->decoy ? d->lure : d->p;
        d->beast.x += d->heading * 2.28f;
        d->beast.y = Lerp(d->beast.y, target.y, .044f);
        if (d->quiet && !d->decoy)
            d->noise -= 1.82f;
        else
            d->noise = fminf(100, d->noise + .55f);
        if (d->noise < 6) {
            d->alarm = 0;
            d->safety = 168;
            d->repelled = 61;
            score += 150;
            return;
        }
        if (!--d->alarm) {
            if (d->decoy) {
                d->repelled = 63;
                score += 250;
            }
            Vector2 aim = Vector2Subtract(target, d->beast);
            d->dash = Vector2Scale(Vector2Normalize(aim), difficulty == EASY ? 5.8f : 7.6f);
            d->attack = 143;
            signalCue(ALERT);
        }
    } else {
        float rate = difficulty == EASY ? .16f : difficulty == ARCADE ? .25f : .33f;
        if (d->stage == 3)
            rate *= 1.46f;
        float engine = Vector2Length(d->v) > .26f ? 1.34f : .52f;
        d->noise = Clamp(d->noise + (d->quiet ? -.69f : engine * rate), 0, 100);
        if (!d->safety && d->noise >= 99)
            callBeast();
        else if (d->safety) {
            d->beast.x += d->attack ? 0 : d->heading * 2.1f;
            d->beast.y -= 1.36f;
        } else {
            d->beast = Vector2Add(d->p, V(522 - 3.41f * d->noise + 26 * sinf(tick * .017f),
                                          -92 + 31 * sinf(tick * .013f)));
            d->heading = -1;
        }
    }
}
static void stepDive(void) {
    Expedition *d = &dive;
    if (d->pulse)
        d->pulse--;
    if (d->repelled)
        d->repelled--;
    if (d->decoy)
        d->decoy--;
    if (d->hail)
        d->hail--;
    if (d->damage)
        d->damage--;
    if (tick % 340 == 139)
        signalCue(CREAK);
    d->air -= 1 + d->leak;
    if (d->air <= 0) {
        finish("OUT OF AIR", false);
        return;
    }
    if (d->lockout)
        d->lockout--;
    d->quiet = down(B, KEY_X) && !d->lockout;
    if (d->quiet) {
        if (--d->charge <= 0)
            d->lockout = 148;
    } else if (d->charge < 260)
        d->charge++;
    if (d->pulse &&
        Vector2Distance(d->echo, station[d->stage]) < fminf(520, (151 - d->pulse) * 8)) {
        if (!d->scanned)
            signalCue(SONG);
        d->scanned = true;
    }
    if (!d->pulse && pressed(A, KEY_SPACE)) {
        d->echo = d->p;
        d->pulse = 151;
        d->noise = fminf(100, d->noise + 52);
        signalCue(PING);
    }
    if (!d->decoy && d->darts && pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V)) {
        d->lure = Vector2Add(d->p, V(-95 * d->facing, 111));
        d->darts--;
        d->decoy = 192;
        signalCue(BAIT);
    }
    bool work = down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_Z);
    bool dock = moored() && d->scanned;
    bool fixing = work && !dock && d->parts && d->hull < d->maximum;
    float power = d->quiet ? .94f : d->leak ? 1.69f : 2.54f;
    Vector2 steer = Vector2ClampValue(V(axis(0), axis(1)), 0, 1);
    if (steer.x)
        d->facing = steer.x < 0 ? -1 : 1;
    if ((work && dock) || fixing)
        steer = V(0, 0);
    d->v = Vector2Lerp(d->v, Vector2Scale(steer, power), .109f);
    d->p = Vector2Add(d->p, d->v);
    d->p.x = Clamp(d->p.x, 17, 4830);
    Vector2 span = channel(d->p.x);
    if (d->p.y < span.x + 24 || d->p.y > span.y - 28) {
        d->p.y = Clamp(d->p.y, span.x + 25, span.y - 29);
        d->v.y *= -.34f;
        if (!d->quiet && Vector2Length(d->v) > 1.24f)
            d->noise = fminf(100, d->noise + 1.8f);
    }
    if (d->stage < 3 && d->p.x > 3612)
        d->p.x = 3612;
    if (fixing) {
        d->noise = fminf(100, d->noise + .56f);
        if (++d->repair >= 94) {
            signalCue(VALVE);
            d->hull++;
            d->parts--;
            d->leak = 0;
            d->repair = 0;
        }
    } else
        d->repair = 0;
    if (work && dock) {
        if (++d->service >= 66) {
            signalCue(SONG);
            d->service = 0;
            score += 1250;
            if (d->stage == 3) {
                score += d->hull * 460 + d->air / 8;
                finish("CREW SAVED", true);
                return;
            }
            d->stage++;
            d->hail = 174;
            d->scanned = false;
            d->darts++;
            d->parts++;
            d->air = fminf(d->tank, d->air + 460);
            d->noise = 99;
        }
    } else
        d->service = 0;
    stalk();
    Vector2 desired = Vector2Subtract(d->p, V(400 - d->facing * 98, 227));
    if (d->alarm || d->attack) {
        // Turn the viewing port toward the approaching jaws so even a
        // stern attack is visible while the crew still have time to act.
        desired.x = d->p.x - 400 - d->heading * 175;
        desired.y += Clamp((d->beast.y - d->p.y) * .5f, -104, 104);
    }
    d->camera = Vector2Lerp(d->camera, desired, .054f);
}
