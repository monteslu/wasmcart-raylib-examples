#include <stdbool.h>
static bool hunt = true;
#define TIP hunt ? "Hold West or C to fire. Dash into gold. Jump over red." : "Dash into a line to reverse it. Dash into rivals to shove them."
#define PARTY
#define CIRCUIT_GAME
#define NAME "CIRCUIT PANIC"
#define RULE "Stay alive. Jump over moving lines. Win three rounds. Start for help in play."
#define MOVE "Move"
#define PRIMARY "Jump"
#define SECONDARY "Dash"
#define PROMPT "Play"
#define STYLE 4
static void circuitLobby(float t);
static void circuitPortrait(int i, float x, float y, float t);
#include "arcade.h"

typedef struct {
    Vector2 p, v;
    Vector2 parry;
    float bearing;
    int rebound, wake, buffer;
    int life, jump, dash, inv, won, pushed;
} Node;
typedef struct {
    float pos, speed;
    int warn;
    bool vertical, returning;
    int reflectedBy;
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
// Only the opening frames of an intentional head-on dash reverse a rail.
// A reflection is claimed once, then all players see the same direction.
static void counter(int id, Rail *r) {
    Node *n = &nodes[id];
    if (r->warn || !r->speed || r->reflectedBy || airborne(*n) || n->dash < 94)
        return;
    float gap = (r->vertical ? n->p.x : n->p.y) - r->pos;
    float speed = r->vertical ? n->v.x : n->v.y;
    if (fabsf(gap) > 24 || speed * r->speed >= 0 || fabsf(speed) < 2)
        return;
    r->speed = -r->speed;
    r->reflectedBy = id + 1;
    n->parry = n->p;
    n->wake = 22;
    n->rebound = 39;
    n->jump = 0;
    n->dash = 92;
    n->inv = n->inv > 24 ? n->inv : 24;
    ping(11);
    spray(n->p, wcColor(id), 21);
}
static void newRound(void) {
    for (int i = 0; i < 4; i++)
        nodes[i] = (Node){.p = V(i % 2 ? 608 : 192, i < 2 ? 152 : 318),
                          .bearing = atan2f(i < 2 ? 87 : -87, i % 2 ? -208 : 208),
                          .life = 3,
                          .won = nodes[i].won};
    for (int i = 0; i < 8; i++)
        rails[i] = (Rail){0};
    inset = elapsed = breakTime = 0;
    charged = false;
    slow = 0;
    roundNo++;
}
#include "circuit/mantis.h"
static void reset(void) {
    for (int i = 0; i < 4; i++)
        nodes[i].won = 0;
    score = roundNo = 0;
    newRound();
    if (hunt)
        wakeMantis();
}
static void step(void) {
    if (hunt) {
        mantisStep();
        return;
    }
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
                    if (i != j && nodes[j].life && !airborne(nodes[j]) &&
                        Vector2Length(delta) < 87) {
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
        if (n->wake)
            n->wake--;
        if (n->rebound)
            n->rebound--;
        if (n->buffer)
            n->buffer--;
        if (jump && n->jump < 7)
            n->buffer = 7;
        if ((jump || n->buffer) && !n->jump && !n->pushed) {
            n->buffer = 0;
            n->jump = 57;
            ping(6);
        }
        if (dash && !n->dash) {
            if (Vector2LengthSqr(move) < .01f) {
                move = V(cosf(n->bearing), sinf(n->bearing));
                float closest = 42;
                for (int j = 0; j < 8; j++) {
                    Rail r = rails[j];
                    float gap = (r.vertical ? n->p.x : n->p.y) - r.pos;
                    if (r.warn || r.reflectedBy || gap * r.speed <= 0 || fabsf(gap) >= closest)
                        continue;
                    closest = fabsf(gap);
                    move = r.vertical ? V(-r.speed, 0) : V(0, -r.speed);
                }
                move = Vector2Normalize(move);
            }
            n->dash = 102;
            n->v = Vector2Scale(Vector2Normalize(move), 16);
            ping(9);
            spray(n->p, wcColor(i), 19);
        }
        n->v = n->pushed
                   ? Vector2Scale(n->v, .94f)
                   : Vector2Lerp(n->v, Vector2Scale(Vector2ClampValue(move, 0, 1), 4.4f), .17f);
        if (Vector2LengthSqr(n->v) > .6f) {
            float turn = atan2f(n->v.y, n->v.x) - n->bearing;
            n->bearing += atan2f(sinf(turn), cosf(turn)) * (n->dash > 89 ? .71f : .24f);
        }
        n->p = Vector2Add(n->p, n->v);
        n->p.x = Clamp(n->p.x, 44 + inset * 2, 756 - inset * 2);
        n->p.y = Clamp(n->p.y, 84 + inset, 395 - inset);
        for (int k = 0; k < 8; k++) {
            counter(i, &rails[k]);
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
static float altitude(Node n) { return airborne(n) ? 33 * sinf(PI * (58 - n.jump) / 26) : 0; }
static void accelerator(int x, int y, int width, int height, float t) {
    static Shader glass;
    if (!glass.id)
        glass = LoadShader(NULL, "arc.fs");
    Vector4 bounds = {x, y, width, height}, phase = {t, roundNo, slow / 144.f, breakTime};
    Vector4 pilots[4], colors[4], sweeps[8];
    for (int i = 0; i < 4; i++) {
        Node n = nodes[i];
        pilots[i] = (Vector4){n.p.x, n.p.y, altitude(n), n.life};
        colors[i] = ColorNormalize(wcColor(i));
    }
    for (int i = 0; i < 8; i++) {
        Rail r = rails[i];
        sweeps[i] = (Vector4){r.pos, r.speed, r.vertical + 2 * r.returning, r.warn};
    }
    Vector4 sentinel = {bug.eye.x, bug.eye.y, hunt ? 1 + bug.stage : 0, bug.stun};
    SetShaderValue(glass, GetShaderLocation(glass, "sentinel"), &sentinel, SHADER_UNIFORM_VEC4);
    SetShaderValue(glass, GetShaderLocation(glass, "phase"), &phase, SHADER_UNIFORM_VEC4);
    SetShaderValue(glass, GetShaderLocation(glass, "bounds"), &bounds, SHADER_UNIFORM_VEC4);
    SetShaderValueV(glass, GetShaderLocation(glass, "pilots[0]"), pilots, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueV(glass, GetShaderLocation(glass, "neon[0]"), colors, SHADER_UNIFORM_VEC4, 4);
    SetShaderValueV(glass, GetShaderLocation(glass, "sweeps[0]"), sweeps, SHADER_UNIFORM_VEC4, 8);
    BeginShaderMode(glass);
    DrawRectangle(0, 0, 800, 450, WHITE);
    EndShaderMode();
}
// Rail gantries throw sparks in the direction opposite their motion.
static void carriage(Vector2 p, Vector2 travel, Color c, float t, int side) {
    Vector2 normal = V(-travel.y * side, travel.x * side);
    glow(p.x, p.y, 32, c);
    DrawPoly(p, 6, 11, 30, INK);
    DrawPolyLinesEx(p, 6, 10, 30, 2, c);
    enamel(p.x, p.y, 5, 5, c);
    for (int j = 0; j < 11; j++) {
        float f = fmodf(t * (1.8f + j * .037f) + j * .3819f, 1);
        float speed = 18 + 14 * sinf(j * 4.43f);
        Vector2 dir =
            Vector2Add(Vector2Scale(travel, -speed), Vector2Scale(normal, 12 + 9 * sinf(j * 1.7f)));
        Vector2 a = Vector2Add(p, Vector2Scale(dir, f * 1.65f));
        line(a, Vector2Add(a, Vector2Scale(dir, .19f)), 1.45f, Fade(j % 3 ? c : MILK, 1 - f));
    }
}
#include "circuit/skimmers.h"
#include "circuit/mantis_art.h"
static void circuitPortrait(int i, float x, float y, float t) {
    Node model = {.life = 3, .p = V(x, y), .bearing = -PI * .5f + .31f * sinf(t * 2 + i)};
    skimmer(i, model, wcColor(i), t);
}
static void render(void) {
    if (hunt) {
        mantisView();
        return;
    }
    float t = mode == TITLE ? age / 60.f : tick / 60.f;
    int x = 27 + 2 * inset, y = 67 + inset, w = 800 - 2 * x, h = 412 - y - inset;
    accelerator(x, y, w, h, t);
    BeginScissorMode(pixels(x), pixels(y), pixels(x + w) - pixels(x), pixels(y + h) - pixels(y));
    for (int i = 0; i < 8; i++) {
        Rail r = rails[i];
        if (!r.speed)
            continue;
        Color c = r.reflectedBy ? wcColor(r.reflectedBy - 1)
                  : r.returning ? C(a780ff)
                  : r.vertical  ? ROSE
                                : SUN;
        if (r.warn) {
            float sign = r.speed > 0 ? 1 : -1;
            Vector2 direction = r.vertical ? V(sign, 0) : V(0, sign);
            Vector2 normal = V(-direction.y, direction.x);
            Vector2 root = V(x + w * .5f, y + h * .5f);
            root = Vector2Subtract(root, Vector2Scale(direction, (r.vertical ? w : h) * .5f));
            Vector2 half = Vector2Scale(normal, (r.vertical ? h : w) * .5f);
            line(Vector2Subtract(root, half), Vector2Add(root, half), 13, Fade(c, .67f));
            for (int k = -1; k <= 1; k++) {
                Vector2 base = Vector2Add(root, Vector2Scale(half, .68f * k));
                for (int j = 0; j < 2; j++) {
                    float phase = fmodf(t * 3.2f + .5f * j, 1);
                    Vector2 a = Vector2Add(base, Vector2Scale(direction, 8 + 26 * phase));
                    Vector2 apex = Vector2Add(a, Vector2Scale(direction, 10));
                    for (int m = -1; m <= 1; m += 2)
                        line(Vector2Add(a, Vector2Scale(normal, m * 10)), apex, 4,
                             Fade(c, 1 - phase * .88f));
                }
            }
            continue;
        }
        Vector2 a = r.vertical ? V(r.pos, 0) : V(0, r.pos),
                b = r.vertical ? V(r.pos, 450) : V(800, r.pos);
        if (r.reflectedBy) {
            Vector2 dir = r.vertical ? V(copysignf(1, r.speed), 0) : V(0, copysignf(1, r.speed));
            Vector2 wing = V(dir.y, -dir.x);
            for (int k = 0; k < 3; k++) {
                Vector2 base = Vector2Add(Vector2Lerp(a, b, .24f + .26f * k), Vector2Scale(dir, 8));
                for (int j = -1; j <= 1; j += 2)
                    line(Vector2Add(base, Vector2Scale(wing, j * 6)),
                         Vector2Add(base, Vector2Scale(dir, 8)), 2, c);
            }
        }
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
        for (int j = 0; j < 2; j++)
            DrawRing(pickup, 27, 28.4f, t * 154 + 180 * j, t * 154 + 110 + 180 * j, 18, color);
        glow(pickup.x, pickup.y, 57, color);
        DrawPoly(pickup, 4, 21, tick * 2, color);
        DrawPoly(pickup, 4, 17, tick * 2, INK);
        text(freeze ? "II" : "+", pickup.x, pickup.y - 12, 21, color);
    }
    EndScissorMode();
    DrawRectangleLinesEx((Rectangle){x, y, w, h}, 2, slow ? SEA : C(a7a8ff));
    for (int j = 0; j < 8; j++) {
        Rail r = rails[j];
        if (!r.speed || r.warn)
            continue;
        if (r.vertical ? (r.pos < x || r.pos > x + w) : (r.pos < y || r.pos > y + h))
            continue;
        Color c = r.reflectedBy ? wcColor(r.reflectedBy - 1)
                  : r.returning ? C(a780ff)
                  : r.vertical  ? ROSE
                                : SUN;
        float sign = r.speed > 0 ? 1 : -1;
        for (int i = 0; i < 2; i++) {
            Vector2 p = r.vertical ? V(r.pos, y + h * i) : V(x + w * i, r.pos);
            carriage(p, r.vertical ? V(sign, 0) : V(0, sign), c, t,
                     (i ? -1 : 1) * sign * (r.vertical ? 1 : -1));
        }
    }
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
                    text(wcHumans(&party) == 1 ? "YOU" : TextFormat("P%d", i + 1), cx, cy - 10, 18,
                         c);
            }
        }
        skimmer(i, n, c, t);
    }
    if (roundNo == 1 && !breakTime && elapsed < 720) {
        const char *tips[] = {"Arrows warn where the line starts. Jump as it reaches you.",
                              "Three hits knock you out. The last player standing wins.",
                              "Gold shields you. Mint slows every line.",
                              "Dash toward a line just before contact to reverse it."};
        label(tips[elapsed / 180], 340, 419, 650, 18, MILK);
        text(TextFormat("%02d", (1859 - elapsed) / 60), 742, 417, 22, SUN);
    } else
        text(slow && !breakTime ? "SLOW TIME"
             : breakTime ? (victor < 0 ? "DRAW" : TextFormat("P%d TAKES THE ROUND", victor + 1))
                         : TextFormat("LOCKDOWN   /   %02d", (1859 - elapsed) / 60),
             400, 419, 19, MILK);
}

static void standings(void) {
    if (hunt) {
        text(TextFormat("SCORE   %d       BEST   %d", score, best), 400, 204, 20, MILK);
        text(TextFormat("PLASMA RETURNS    %d", bug.returns), 400, 237, 16, SUN);
        return;
    }
    for (int i = 0; i < 4; i++) {
        int cx = 193 + 138 * i;
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), cx, 206, 18, wcColor(i));
        text(TextFormat("%d WINS", nodes[i].won), cx, 237, 20, MILK);
    }
}
