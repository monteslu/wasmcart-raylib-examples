#define TIP "Dash into rivals to shove them. Jump to evade a shove."
#define PARTY
#define CIRCUIT_GAME
#define NAME "CIRCUIT PANIC"
#define RULE "Stay alive. Jump over moving lines. Win three rounds. Start for help in play."
#define MOVE "Move"
#define PRIMARY "Jump"
#define SECONDARY "Dash"
#define PROMPT "Play"
#define STYLE 4
#include "arcade.h"

typedef struct {
    Vector2 p, v;
    int life, jump, dash, inv, won, pushed;
} Node;
typedef struct {
    float pos, speed;
    int warn;
    bool vertical, returning;
} Rail;
static Node nodes[4];
static Rail rails[8];
static int elapsed, breakTime, victor;
static float inset;
static bool charged, freeze;
static int slow, roundNo;
static Vector2 pickup;
static bool airborne(Node n) { return n.jump > 32; }
static void shove(int i) {
    Node *a = &nodes[i];
    if (a->dash <= 89 || airborne(*a))
        return;
    for (int j = 0; j < 4; j++) {
        Node *b = &nodes[j];
        if (i == j || !b->life || airborne(*b) || b->inv || b->pushed || b->dash > 89)
            continue;
        Vector2 delta = Vector2Subtract(b->p, a->p);
        if (Vector2Length(delta) > 47 || Vector2DotProduct(delta, a->v) <= 0)
            continue;
        b->v = Vector2Scale(Vector2Normalize(delta), 11);
        b->pushed = 10;
        spray(b->p, wcColor(i), 18);
        ping(7);
    }
}
static void newRound(void) {
    for (int i = 0; i < 4; i++)
        nodes[i] = (Node){.p = V(i % 2 ? 608 : 192, i < 2 ? 152 : 318), .life = 3, .won = nodes[i].won};
    for (int i = 0; i < 8; i++)
        rails[i] = (Rail){0};
    inset = elapsed = breakTime = 0;
    charged = false;
    slow = 0;
    roundNo++;
}
static void reset(void) {
    for (int i = 0; i < 4; i++)
        nodes[i].won = 0;
    score = roundNo = 0;
    newRound();
}
static void step(void) {
    if (breakTime) {
        if (!--breakTime)
            newRound();
        return;
    }
    elapsed++;
    if (slow)
        slow--;
    inset = Clamp((elapsed - 300) * .064f, 0, 139);
    int interval = elapsed < 420 ? 106 : elapsed < 840 ? 78 : elapsed < 1200 ? 59 : 43;
    interval += difficulty == EASY ? 22 : difficulty == EXPERT ? -7 : 0;
    if (elapsed % interval == 1) {
        for (int k = 0; k < 8; k++)
            if (!rails[k].speed) {
                bool vert = GetRandomValue(0, 1), rev = GetRandomValue(0, 1);
                if (difficulty == REMIX)
                    vert = (elapsed / interval) % 2;
                rails[k] = (Rail){rev ? (vert ? 800 : 450) : 0,
                                  (rev ? -1 : 1) * (4 + fminf(3, elapsed * .0021f)), 39, vert};
                ping(2);
                break;
            }
    }
    for (int k = 0; k < 8; k++) {
        Rail *r = &rails[k];
        if (!r->speed)
            continue;
        if (r->warn) {
            r->warn--;
            continue;
        }
        r->pos += r->speed * (slow ? .4f : 1);
        if (r->pos < 0 || r->pos > (r->vertical ? 800 : 450)) {
            if (difficulty == REMIX && !r->returning) {
                r->pos = Clamp(r->pos, 0, r->vertical ? 800 : 450);
                r->returning = true;
                r->speed *= -1;
                r->warn = 30;
                ping(3);
            } else
                r->speed = 0;
        }
    }
    if (elapsed % 395 == 200) {
        charged = true;
        int wave = elapsed / 395 + roundNo - 1;
        freeze = wave % 2;
        pickup = V(400 + (wave % 3 - 1) * (145 - inset), 238 + ((wave / 2) % 3 - 1) * 36);
    }
    int alive = 0;
    for (int i = 0; i < 4; i++) {
        Node *n = nodes + i;
        if (!n->life)
            continue;
        bool jump = primary(i), dash = secondary(i);
        Vector2 move = direction(i);
        if (!human(i)) {
            move = V(sinf(elapsed * .026f + i * 2), cosf(elapsed * .034f + i * 3));
            if (charged && difficulty != EASY)
                move = Vector2Normalize(Vector2Subtract(pickup, n->p));
            if (difficulty == EXPERT && !n->dash)
                for (int j = 0; j < 4; j++) {
                    Vector2 delta = Vector2Subtract(nodes[j].p, n->p);
                    if (i != j && nodes[j].life && !airborne(nodes[j]) && Vector2Length(delta) < 87) {
                        move = Vector2Normalize(delta);
                        dash = true;
                        break;
                    }
                }
            for (int k = 0; k < 8; k++) {
                Rail r = rails[k];
                if (!r.speed || r.warn)
                    continue;
                float eta = ((r.vertical ? n->p.x : n->p.y) - r.pos) / (r.speed * (slow ? .4f : 1));
                if (eta > 0 && eta < 10 + i &&
                    elapsed % (difficulty == EASY     ? 15
                               : difficulty == EXPERT ? 5
                                                      : 7) ==
                        i) {
                    jump = true;
                    dash = n->jump > 0;
                }
            }
        }
        if (n->pushed) {
            n->pushed--;
            move = V(0, 0);
            jump = dash = false;
        }
        if (n->inv)
            n->inv--;
        if (n->jump)
            n->jump--;
        if (n->dash)
            n->dash--;
        if (jump && !n->jump) {
            n->jump = 57;
            ping(6);
        }
        if (dash && !n->dash) {
            n->dash = 102;
            n->v = Vector2Scale(Vector2Normalize(move), 16);
            ping(9);
            spray(n->p, wcColor(i), 19);
        }
        n->v = n->pushed ? Vector2Scale(n->v, .94f)
                         : Vector2Lerp(n->v, Vector2Scale(Vector2ClampValue(move, 0, 1), 4.4f), .17f);
        n->p = Vector2Add(n->p, n->v);
        n->p.x = Clamp(n->p.x, 44 + inset * 2, 756 - inset * 2);
        n->p.y = Clamp(n->p.y, 84 + inset, 395 - inset);
        for (int k = 0; k < 8; k++) {
            Rail r = rails[k];
            if (!r.speed || r.warn || n->inv || n->jump > 32 || n->dash > 89)
                continue;
            if (fabsf((r.vertical ? n->p.x : n->p.y) - r.pos) < 17) {
                n->life--;
                n->inv = 66;
                ping(0);
                spray(n->p, wcColor(i), 32);
            }
        }
        if (n->life && charged && Vector2Distance(n->p, pickup) < 30) {
            charged = false;
            if (freeze)
                slow = 144;
            else
                n->inv = 152;
            n->dash = n->jump = 0;
            ping(11);
            spray(n->p, SUN, 30);
        }
        if (n->life) {
            alive++;
            victor = i;
        }
    }
    for (int i = 0; i < 4; i++)
        if (nodes[i].life)
            shove(i);
    if (alive <= 1 || elapsed >= 1800) {
        if (alive > 1) {
            int high = 0;
            for (int i = 0; i < 4; i++)
                if (nodes[i].life > high) {
                    high = nodes[i].life;
                    victor = i;
                }
            for (int i = 0; i < 4; i++)
                if (i != victor && nodes[i].life == high)
                    alive = 0;
        }
        breakTime = 92;
        if (!alive)
            victor = -1;
        else {
            nodes[victor].won++;
            score += elapsed / 6;
            ping(11);
            static const char *w[] = {"P1 WINS", "P2 WINS", "P3 WINS", "P4 WINS"};
            if (nodes[victor].won == 3)
                finish(w[victor], human(victor));
        }
    }
}
static void render(void) {
    float t = GetTime();
    for (int i = 0; i < 4; i++)
        emitter(i, nodes[i].p, nodes[i].jump, nodes[i].life, wcColor(i));
    backdrop();
    int x = 27 + 2 * inset, y = 67 + inset, w = 800 - 2 * x, h = 412 - y - inset;
    for (int i = 0; i < 18; i++) {
        float col = 18 + (i % 9) * 96;
        DrawRectangle(col, 57, 54, 3, Fade(ROSE, .5f + .45f * sinf(i + t * 3)));
        DrawRectangle(col, 414, 54, 3, Fade(SEA, .5f + .45f * sinf(i + t * 3)));
    }
    pill(x, y, w, h, C(10122c));
    BeginScissorMode(pixels(x), pixels(y), pixels(x + w) - pixels(x), pixels(y + h) - pixels(y));
    for (int i = 0; i < 26; i++)
        for (int j = 0; j < 15; j++) {
            float phase = .5f + .5f * sinf(i * .6f + j * .44f - t * 2);
            DrawRectangle(i * 32, j * 32, 30, 30, ColorLerp(C(131433), C(24285c), phase));
            DrawCircle(i * 32, j * 32, 1.5f, C(675da6));
            line(V(i * 32 + 2, j * 32 + 1), V(i * 32 + 29, j * 32 + 1), 1, Fade(SEA, .14f));
            if ((i * 13 + j * 11) % 6 == 0)
                DrawPolyLines(V(i * 32 + 15, j * 32 + 15), 6, 9, 0, Fade(SEA, .19f));
        }
    for (int i = 0; i < 8; i++) {
        Rail r = rails[i];
        if (!r.speed)
            continue;
        Color c = r.returning ? C(a780ff) : r.vertical ? ROSE : SUN;
        if (r.warn) {
            int n = (r.speed > 0 ? 1 : -1);
            for (int k = 0; k < 13; k++) {
                Vector2 a = r.vertical ? V(n == 1 ? x + 24 : x + w - 24, y + k * 32)
                                       : V(x + k * 65, n == 1 ? y + 24 : y + h - 24);
                Vector2 f = r.vertical ? V(11 * n, 0) : V(0, 11 * n), s = V(-f.y, f.x);
                line(Vector2Add(a, s), Vector2Add(a, f), 4, c);
                line(Vector2Subtract(a, s), Vector2Add(a, f), 4, c);
            }
            continue;
        }
        Vector2 a = r.vertical ? V(r.pos, 0) : V(0, r.pos),
                b = r.vertical ? V(r.pos, 450) : V(800, r.pos);
        line(a, b, 34, Fade(c, .16f));
        line(a, b, 12, Fade(c, .42f));
        line(a, b, 7, c);
        line(a, b, 2, WHITE);
        Vector2 prev = a;
        for (int j = 1; j <= 48; j++) {
            Vector2 mark = Vector2Lerp(a, b, j / 48.f);
            float noise = 8 * sinf(t * 51 + j * 12.33f) * sinf(j * 2.8f + t * 40);
            if (r.vertical)
                mark.x += noise;
            else
                mark.y += noise;
            line(prev, mark, 1.8f, MILK);
            prev = mark;
            if (j % 7 == 0)
                glow(mark.x, mark.y, 25, c);
        }
    }
    if (charged) {
        Color color = freeze ? SEA : SUN;
        glow(pickup.x, pickup.y, 57, color);
        DrawPoly(pickup, 4, 21, tick * 2, color);
        DrawPoly(pickup, 4, 17, tick * 2, INK);
        text(freeze ? "II" : "+", pickup.x, pickup.y - 12, 21, color);
    }
    EndScissorMode();
    DrawRectangleLinesEx((Rectangle){x, y, w, h}, 3, SEA);
    for (int i = 0; i < 4; i++) {
        Node n = nodes[i];
        Color c = wcColor(i);
        int cx = 100 + 200 * i;
        pill(cx - 91, 8, 182, 46, INK);
        text(TextFormat("P%d", i + 1), cx - 65, 20, 20, c);
        for (int k = 0; k < 3; k++) {
            DrawCircle(cx - 28 + k * 17, 23, 6, n.life > k ? c : GRAY);
            star(cx + 31 + k * 18, 23, 7, n.won > k ? SUN : C(454058));
        }
        pill(cx - 35, 39, 54 * (57 - n.jump) / 57, 4, c);
        pill(cx + 21, 39, 54 * (102 - n.dash) / 102, 4, MILK);
        if (!n.life)
            continue;
        // Teach the first jump when the rail is actually near this player.
        // A line takes roughly 8 frames to reach the center at this cue.
        if (human(i) && !breakTime && roundNo == 1 && elapsed < 600) {
            bool cue = false;
            for (int k = 0; k < 8; k++) {
                Rail r = rails[k];
                if (!r.speed || r.warn || n.jump || n.inv || n.dash > 89)
                    continue;
                float eta = ((r.vertical ? n.p.x : n.p.y) - r.pos) / (r.speed * (slow ? .4f : 1));
                if (eta > 3 && eta < 19)
                    cue = true;
            }
            if (cue || elapsed < 90) {
                int cx = Clamp(n.p.x, 55, 745), cy = n.p.y < 139 ? n.p.y + 48 : n.p.y - 51;
                pill(cx - 44, cy - 14, 88, 28, INK);
                if (cue)
                    wcHint(cx, cy, 21, WC_SOUTH, "", "Jump");
                else
                    text(wcHumans(&party) == 1 ? "YOU" : TextFormat("P%d", i + 1), cx, cy - 10, 18, c);
            }
        }
        float z = n.jump > 32 ? 33 * sinf(PI * (58 - n.jump) / 26) : 0;
        DrawEllipse(n.p.x, n.p.y + 9, 18, 6, BLACK);
        n.p.y -= z;
        glow(n.p.x, n.p.y, 44, c);
        for (int k = 0; k < 3; k++) {
            float a = tick * .054f + k * PI * 2 / 3;
            Vector2 tail = V(n.p.x + cosf(a) * 26, n.p.y + sinf(a) * 26);
            DrawCircleV(tail, 2.6f, c);
        }
        DrawPoly(n.p, 6, 22, tick, INK);
        for (int k = 0; k < 6; k++) {
            float angle = (tick + 60 * k) * DEG2RAD;
            Vector2 end = V(n.p.x + cosf(angle) * 21, n.p.y + sinf(angle) * 21);
            DrawPoly(end, 4, 5, angle * RAD2DEG, c);
        }
        enamel(n.p.x, n.p.y, 16, 16, ColorLerp(c, INK, .55f));
        DrawPolyLinesEx(n.p, 6, 21, tick, 3, n.inv && tick % 14 < 7 ? WHITE : c);
        text(TextFormat("%d", i + 1), n.p.x, n.p.y - 11, 20, c);
        if (n.dash > 89 || n.jump > 32)
            DrawCircleLinesV(n.p, 25, MILK);
        if (n.inv > 66)
            DrawRing(n.p, 28, 32, 0, 360, 30, SUN);
    }
    if (roundNo == 1 && !breakTime && elapsed < 720) {
        const char *tips[] = {"Arrows warn where the line starts. Jump as it reaches you.",
                              "Three hits knock you out. The last player standing wins.",
                              "Gold shields you. Mint slows every line.",
                              "Dash into rivals to push them. Jump to dodge a push."};
        label(tips[elapsed / 180], 340, 419, 650, 18, MILK);
        text(TextFormat("%02d", (1859 - elapsed) / 60), 742, 417, 22, SUN);
    } else
        text(slow && !breakTime ? "SLOW TIME"
             : breakTime        ? (victor < 0 ? "DRAW" : TextFormat("P%d TAKES THE ROUND", victor + 1))
                                : TextFormat("LOCKDOWN   /   %02d", (1859 - elapsed) / 60),
             400, 419, 19, MILK);
}

static void standings(void) {
    for (int i = 0; i < 4; i++) {
        int cx = 193 + 138 * i;
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), cx, 206, 18, wcColor(i));
        text(TextFormat("%d WINS", nodes[i].won), cx, 237, 20, MILK);
    }
}
