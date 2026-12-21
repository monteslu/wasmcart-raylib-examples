#pragma once
// One sample per four logical pixels. Ownership and the visible pigment
// texture share this grid. A repaint always debits the previous owner.
enum { COLS = 200, ROWS = 98, INK_TIME = 1800, RELOAD = 510 };
typedef struct {
    Vector2 p, v;
    int age, owner;
    float spin;
    float size;
} Spore;
static unsigned char pigment[ROWS][COLS];
static Spore spores[64];
static Vector2 goal[4], bearing[4];
static unsigned matchVariation;
static int special[4], bloom[4], rethink[4], sprayClock;
static const char *moves[] = {"TRIDENT", "PINCERS", "BURST", "SPIRAL"};
static float dyeRand(unsigned n) {
    n ^= n >> 16;
    n *= 0x7feb352dU;
    n ^= n >> 15;
    n *= 0x846ca68bU;
    n ^= n >> 16;
    return (n >> 8) / 16777216.f;
}
static void inkReset(void) {
    timeLeft = INK_TIME;
    if (mode == PLAY)
        matchVariation++;
    sprayClock = 0;
    __builtin_memset(pigment, 0, sizeof pigment);
    __builtin_memset(spores, 0, sizeof spores);
    for (int i = 0; i < 4; i++) {
        bearing[i] = Vector2Normalize(Vector2Subtract(V(400, 245), dock(i)));
        special[i] = 120;
        bloom[i] = rethink[i] = 0;
    }
}
static void paint(int id, Vector2 p, float radius) {
    int l = fmaxf(0, (p.x - radius) / 4), r = fminf(COLS - 1, (p.x + radius) / 4);
    int top = fmaxf(0, (p.y - 58 - radius) / 4), bottom = fminf(ROWS - 1, (p.y - 58 + radius) / 4);
    for (int y = top; y <= bottom; y++) {
        float dy = y * 4 + 60 - p.y;
        for (int x = l; x <= r; x++) {
            float dx = x * 4 + 2 - p.x;
            if (dx * dx + dy * dy > radius * radius)
                continue;
            int was = pigment[y][x] - 1;
            if (was == id)
                continue;
            if (was >= 0)
                divers[was].bank--;
            pigment[y][x] = id + 1;
            divers[id].bank++;
        }
    }
}
static void castInk(int id) {
    // Three long jets, twin curved pincers, radial burst, or spinning arms.
    int count = (int[]){3, 6, 12, 8}[id];
    for (int j = 0; j < count; j++) {
        float a = id == 0   ? (j - 1) * .49f
                  : id == 1 ? (j % 2 ? 1 : -1) * (.13f + .34f * (j / 2))
                            : j * 2 * PI / count;
        float speed = (float[]){7.6f, 6.9f, 4.2f, 5.5f}[id];
        spores[sprayClock++ % 64] = (Spore){divers[id].p,
                                            Vector2Scale(Vector2Rotate(bearing[id], a), speed),
                                            40,
                                            id,
                                            (j % 2 ? -.016f : .016f),
                                            (float[]){18, 16, 10, 14}[id]};
    }
    special[id] = RELOAD;
    bloom[id] = 55;
    spray(divers[id].p, wcColor(id), 22);
    ping(8 + id);
}
static void driftInk(void) {
    for (int k = 0; k < 64; k++) {
        Spore *s = &spores[k];
        if (!s->age)
            continue;
        int id = s->owner;
        if (id == 1 || id == 3)
            s->v = Vector2Rotate(s->v, id == 3 ? .056f : s->spin);
        s->p = Vector2Add(s->p, s->v);
        if (s->p.x < 4 || s->p.x > 796)
            s->v.x *= -1;
        if (s->p.y < 62 || s->p.y > 446)
            s->v.y *= -1;
        s->p.x = Clamp(s->p.x, 4, 796);
        s->p.y = Clamp(s->p.y, 62, 446);
        paint(id, s->p, s->size * (.69f + .31f * sinf(s->age * .41f)));
        if (!--s->age)
            paint(id, s->p, s->size * 1.88f);
    }
}
static Vector2 forage(int id) {
    Diver *d = divers + id;
    if (rethink[id] <= 0 || Vector2Distance(d->p, goal[id]) < 30) {
        float best = -500;
        int tries = difficulty == EASY ? 2 : difficulty == ARCADE ? 6 : 14;
        for (int j = 0; j < tries; j++) {
            unsigned key = (matchVariation - 1) * 17917u + tick * 371u + id * 523u + j * 77u;
            Vector2 p = V(39 + 722 * dyeRand(key), 92 + 324 * dyeRand(key + 1));
            float distance = Vector2Distance(d->p, p);
            float value = -distance * .024f;
            for (int k = 0; k < 10; k++) {
                Vector2 sample = Vector2Lerp(d->p, p, (k + 1) * .1f);
                int owner = pigment[(int)(sample.y - 58) / 4][(int)sample.x / 4] - 1;
                value += owner == id ? -2 : owner < 0 ? 1 : 2;
            }
            if (value > best) {
                best = value;
                goal[id] = p;
            }
        }
        rethink[id] = difficulty == EASY ? 108 : 68;
    }
    rethink[id]--;
    return Vector2Scale(Vector2Normalize(Vector2Subtract(goal[id], d->p)), difficulty == EASY ? .55f
                                                                           : difficulty == ARCADE
                                                                               ? .75f
                                                                               : .95f);
}
static void inkStep(void) {
    bool push[4] = {0}, cast[4] = {0};
    for (int i = 0; i < 4; i++) {
        Diver *d = divers + i;
        if (special[i])
            special[i]--;
        if (bloom[i])
            bloom[i]--;
        if (d->charge)
            d->charge--;
        if (d->dash)
            d->dash--;
        if (d->parry)
            d->parry--;
        if (d->stun) {
            d->stun--;
            d->v = Vector2Scale(d->v, .88f);
        } else {
            Vector2 m = direction(i);
            bool dash = primary(i), pulse = secondary(i),
                 fire = wcPress(device(i), GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C);
            if (!human(i)) {
                m = forage(i);
                bool close = false;
                for (int j = 0; j < 4; j++)
                    if (j != i && Vector2Distance(divers[j].p, d->p) < 73)
                        close = true;
                dash = difficulty != EASY && Vector2Distance(d->p, goal[i]) > 212;
                pulse = close || (difficulty != EASY && (tick + 31 * i) % 143 == 0);
                fire = (tick + 59 * i) % (difficulty == EASY ? 407 : 111) == 0;
            }
            if (Vector2LengthSqr(m) > .02f)
                bearing[i] = Vector2Normalize(m);
            if (dash && !d->dash) {
                d->dash = 81;
                d->v = Vector2Scale(bearing[i], 13);
                spray(d->p, wcColor(i), 11);
                ping(4);
            }
            push[i] = pulse && !d->charge;
            cast[i] = fire && !special[i];
            d->v = Vector2Add(Vector2Scale(d->v, .873f),
                              Vector2Scale(Vector2ClampValue(m, 0, 1), .54f));
        }
        d->p = Vector2Add(d->p, d->v);
        d->p.x = Clamp(d->p.x, 22, 778);
        d->p.y = Clamp(d->p.y, 78, 427);
    }
    // Resolve every accepted input. Rotate the paint order so a high
    // controller number does not win every contested patch.
    for (int k = 0; k < 4; k++) {
        int i = (tick + k) % 4;
        Diver *d = divers + i;
        if (push[i]) {
            d->origin = d->p;
            d->charge = 174;
            paint(i, d->p, 74);
            for (int j = 0; j < 4; j++)
                steal(i, j);
            ping(1);
        }
        if (cast[i])
            castInk(i);
        if (!d->stun) {
            float w = (d->dash > 69 ? 36 : 19) + (difficulty == REMIX ? 6 : 0);
            paint(i, d->p, w + 1.7f * sinf(tick * .29f + i));
            float a = dyeRand(tick * 43u + i) * 2 * PI;
            paint(i, Vector2Add(d->p, V(w * 1.34f * cosf(a), w * 1.34f * sinf(a))),
                  4 + dyeRand(tick + 713 * i) * 5);
        }
    }
    driftInk();
    if (!--timeLeft) {
        int win = 0, tie = 0;
        for (int i = 1; i < 4; i++)
            if (divers[i].bank > divers[win].bank)
                win = i;
        score = divers[win].bank;
        for (int i = 0; i < 4; i++)
            tie += divers[i].bank == score;
        static const char *names[] = {"P1 WINS", "P2 WINS", "P3 WINS", "P4 WINS"};
        finish(tie > 1 ? "TIED TIDE" : names[win], tie == 1 && human(win));
    }
}
