#pragma once
typedef struct {
    float x, y, z, bank, climb, gas;
    int gate, boost, hits, flash;
    bool drafting, star;
} Pilot;
static Pilot pilots[4];
static int screens, viewer[4], variant;
static RenderTexture2D view[4];
static Vector3 hoop(int k) {
    float sway = difficulty == REMIX ? 2 * sinf(tick * .037f + k) : 0;
    return P(sway + 8 * sinf(k * .97f + variant * .1f) * fminf(k, 1), 6 + 3 * sinf(k * 1.56f),
             -40 - k * 35);
}
static void race_reset(void) {
    screens = 0;
    score = 0;
    variant = GetRandomValue(0, 62);
    for (int i = 0; i < 4; i++) {
        pilots[i] = (Pilot){.x = (i - 1.5f) * 1.5f, .y = 6, .gas = 50};
        if (human(i))
            viewer[screens++] = i;
    }
}
static int rankOf(int i) {
    int n = 1;
    for (int j = 0; j < 4; j++)
        if (pilots[j].z > pilots[i].z || (pilots[j].z == pilots[i].z && j < i))
            n++;
    return n;
}
static void race_step(void) {
    if (tick < 121) {
        if (tick % 40 == 1)
            ping(tick / 40 * 3);
        return;
    }
    int winner = -1;
    // Sample all wakes together so port order cannot give an extra frame of draft.
    for (int i = 0; i < 4; i++) {
        Pilot *p = &pilots[i];
        p->drafting = false;
        for (int j = 0; j < 4; j++) {
            Pilot q = pilots[j];
            float gap = q.z - p->z;
            if (gap > 2 && gap < 23 && hypotf(q.x - p->x, q.y - p->y) < 3.1f)
                p->drafting = true;
        }
    }
    for (int i = 0; i < 4; i++) {
        Pilot *p = pilots + i;
        Vector3 r = hoop(p->gate);
        Vector2 m = direction(i);
        bool boost = primary(i), brake = wcHeld(device(i), B, KEY_X);
        if (!human(i)) {
            float drift = ((difficulty == EASY     ? 6.1f
                            : difficulty == EXPERT ? 3.3f
                                                   : 4.45f) +
                           i * .39f) *
                          sinf(variant * .08f + i * 45 + p->gate * 3.72f);
            m = V(Clamp((r.x + drift - p->x) * .22f, -.79f, .79f),
                  Clamp((p->y - r.y) * .18f, -.8f, .8f));
            boost = p->gas >= (difficulty == EXPERT ? 40 : 65);
        }
        if (p->flash)
            p->flash--;
        if (p->boost)
            p->boost--;
        if (boost && !p->boost && p->gas >= 35) {
            p->boost = 42;
            p->gas -= 35;
            if (human(i))
                ping(6);
        }
        p->gas = fminf(100, p->gas + (p->drafting ? .32f : .045f));
        p->bank = Lerp(p->bank, m.x, .22f);
        p->climb = Lerp(p->climb, -m.y, .19f);
        p->x = Clamp(p->x + .31f * p->bank, -17, 17);
        p->y = Clamp(p->y + .23f * p->climb, 1, 12);
        p->z += (.47f + .003f * p->gate) * (p->boost ? 1.77f : brake ? .6f : 1);
        if (p->z >= -r.z) {
            if (hypotf(r.x - p->x, r.y - p->y) < 3.9f) {
                Vector3 target = bonus(r, p->gate);
                p->star = golden(p->gate) && hypotf(p->x - target.x, p->y - target.y) < 1.04f;
                p->gas = fminf(100, p->gas + (p->star ? 50 : 24));
                p->hits++;
                p->flash = 22;
                if (human(i))
                    ping(10);
            } else {
                p->z -= 6;
                p->boost = 0;
            }
            p->gate++;
            if (p->gate == 30 && (winner < 0 || p->z > pilots[winner].z))
                winner = i;
        }
    }
    if (winner >= 0) {
        static const char *w[] = {"P1 WINS", "P2 WINS", "P3 WINS", "P4 WINS"};
        score = pilots[winner].hits * 100 + fmaxf(0, 3000 - tick);
        finish(w[winner], human(winner));
    }
}
static void aircraft(int k) {
    Pilot p = pilots[k];
    Color c = wcColor(k);
    glider(p.x, p.y, p.z, p.bank, p.climb, c, p.boost > 0);
}
static void prepareViews(void) {
    for (int v = 0; v < screens; v++) {
        int i = viewer[v];
        Pilot p = pilots[i];
        Rectangle box = wcView(v, screens, 800, 450);
        int w = box.width, h = box.height;
        if (view[v].texture.width != pixels(w) || view[v].texture.height != pixels(h)) {
            if (view[v].id)
                UnloadRenderTexture(view[v]);
            view[v] = LoadRenderTexture(pixels(w), pixels(h));
        }
        BeginTextureMode(view[v]);
        ClearBackground(INK);
        beginLayout();
        horizon(w, h, p.z, p.y, p.x);
        Camera3D cam = {P(p.x, p.y + 2, 10 - p.z), P(p.x, p.y - 1, -14 - p.z), P(0, 1, 0),
                        p.boost ? 68 : 60, CAMERA_PERSPECTIVE};
        beginFlight(cam);
        for (int j = 0; j < 10; j++) {
            int k = (int)(p.z / 17) + j;
            island((k % 2 ? -1 : 1) * (20 + k * 7 % 13), -k * 17, 4 + k % 4, k, j < 6);
        }
        for (int j = p.gate; j < 30 && j < p.gate + 5; j++) {
            Vector3 r = hoop(j);
            coin(r, j);
            for (int k = 0; k < 20; k++) {
                float a = k * PI / 10, b = a + PI / 10;
                DrawCylinderEx(P(r.x + 4 * cosf(a), r.y + 4 * sinf(a), r.z),
                               P(r.x + 4 * cosf(b), r.y + 4 * sinf(b), r.z), .28f, .28f, 4,
                               k % 5 == 0    ? WHITE
                               : j == p.gate ? C(ff4933)
                                             : C(533b7e));
            }
        }
        for (int k = 0; k < 4; k++)
            if (k == i || pilots[k].z > p.z + 2)
                aircraft(k);
        EndShaderMode();
        EndMode3D();
        beginLayout();
        Vector3 r = hoop(p.gate);
        Vector2 guide = V(w * .5f + Clamp((r.x - p.x) * 7, -w * .36f, w * .36f),
                          h * .54f + Clamp((p.y - r.y) * 7, -h * .31f, h * .27f));
        DrawCircleLinesV(guide, 9, WHITE);
        DrawCircleV(guide, 4, hypotf(p.x - r.x, p.y - r.y) < 3.9f ? SEA : ROSE);
        pill(8, 7, 128, 28, INK);
        text(TextFormat("P%d   #%d   %02d/30", i + 1, rankOf(i), p.gate), 72, 12, 16, wcColor(i));
        pill(w - 118, 9, 108, 15, INK);
        pill(w - 114, 13, p.gas, 7, p.gas >= 35 ? SUN : GRAY);
        if (tick < 121)
            text(TextFormat("%d", 3 - (tick - 1) / 40), w / 2, h / 2 - 40, 48, WHITE);
        else if (p.flash)
            text(p.star ? "STAR +50" : "+ FUEL", w / 2, 35, 18, INK);
        else if (p.drafting)
            text("DRAFT", w / 2, 35, 18, INK);
        DrawRectangleLinesEx((Rectangle){0, 0, w, h}, 2, wcColor(i));
        EndMode2D();
        EndTextureMode();
    }
}
static void race_render(void) {
    for (int v = 0; v < screens; v++) {
        Rectangle box = wcView(v, screens, 800, 450);
        Texture2D tex = view[v].texture;
        DrawTexturePro(tex, (Rectangle){0, 0, tex.width, -tex.height}, box, V(0, 0), 0, WHITE);
    }
    if (screens == 3) {
        text("STANDINGS", 600, 250, 23, SUN);
        for (int i = 0; i < 4; i++)
            text(TextFormat("P%d     %02d / 30", i + 1, pilots[i].gate), 600, 260 + rankOf(i) * 32, 18,
                 wcColor(i));
    }
}

static void standings(void) {
    for (int i = 0; i < 4; i++) {
        int cx = 193 + 138 * i;
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), cx, 206, 18, wcColor(i));
        text(TextFormat("#%d  /  %d", rankOf(i), pilots[i].hits), cx, 237, 20, MILK);
    }
}
