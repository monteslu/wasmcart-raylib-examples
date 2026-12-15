#define TIP "Meet par without hints to earn a perfect garden."
#define STYLE 5
#define MOTH_GAME
#define NAME "MOTHLIGHT"
#define RULE "Connect every bloom to the red root."
#define MOVE "Move"
#define PRIMARY "Turn"
#define SECONDARY "Undo / hold for hint"
#define PROMPT "Enter garden"
#include "arcade.h"

enum { N = 49 };
static int side, stage, root, cursor, cell[N], answer[N], lit[N], history[4096], moves, hold, hints,
    solved, lightCount;
static unsigned seed;
static int par;
static bool reverseTile(int i) { return difficulty == REMIX && (i + stage) % 3 == 0; }

static float bloomSize[N];
static const int dx[] = {0, 1, 0, -1}, dy[] = {-1, 0, 1, 0};

static int neighbor(int k, int d) {
    int x = k % side + dx[d], y = k / side + dy[d];
    return x < 0 || x >= side || y < 0 || y >= side ? -1 : y * side + x;
}
static int turn(int m) { return (m * 2 & 15) | (m >> 3); }
static int rotateTile(int i, int m, bool undo) {
    return (reverseTile(i) != undo) ? turn(turn(turn(m))) : turn(m);
}
static void illuminate(void) {
    int queue[N] = {root};
    for (int i = 0; i < side * side; i++)
        lit[i] = 0;
    lit[root] = 1;
    lightCount = 1;
    for (int i = 0; i < lightCount; i++) {
        int k = queue[i];
        for (int d = 0; d < 4; d++) {
            int n = neighbor(k, d);
            if (n >= 0 && !lit[n] && (cell[k] & (1 << d)) && (cell[n] & (1 << (d ^ 2)))) {
                lit[n] = 1;
                queue[lightCount++] = n;
            }
        }
    }
}
static unsigned pick(int n) {
    seed = seed * 1664525u + 1013904223u;
    return (seed >> 8) % n;
}
static void garden(void) {
    side = difficulty == EASY ? 3 + stage / 4 : difficulty == EXPERT ? 6 + stage / 6 : 4 + stage / 3;
    par = 0;
    root = cursor = side / 2 * side + side / 2;
    moves = hold = hints = solved = 0;
    seed = 1123 + stage * 813 + (difficulty - ARCADE) * 9973u;
    for (int i = 0; i < N; i++)
        answer[i] = 0;
    // Grow one tree, then rotate individual tiles so each board has a solution.
    int order[N] = {root};
    for (int i = 1; i < side * side;) {
        int k = order[pick(i)], d = pick(4), n = neighbor(k, d);
        if (n < 0 || n == root || answer[n])
            continue;
        order[i++] = n;
        answer[k] |= 1 << d;
        answer[n] |= 1 << (d ^ 2);
    }
    for (int i = 0; i < side * side; i++) {
        bloomSize[i] = 0;
        cell[i] = answer[i];
        for (int j = pick(4); j; j--)
            cell[i] = turn(cell[i]);
        for (int m = cell[i]; m != answer[i]; m = rotateTile(i, m, false))
            par++;
    }
    // Ensure even the small boards need a turn before they can be completed.
    if (!par) {
        cell[0] = turn(cell[0]);
        for (int m = cell[0]; m != answer[0]; m = rotateTile(0, m, false))
            par++;
    }
    illuminate();
}
static void reset(void) {
    stage = firstGarden;
    garden();
}
static int size(void) { return 350 / side; }
static Vector2 pos(int k) {
    return V(400 + (k % side - (side - 1) * .5f) * size(),
             230 + (k / side - (side - 1) * .5f) * size());
}
static void step(void) {
    for (int i = 0; i < side * side; i++)
        bloomSize[i] = Clamp(bloomSize[i] + (lit[i] ? .065f : -.09f), 0, 1);
    if (solved) {
        if (++solved == 82) {
            if (stage == 11)
                finish("FULL BLOOM", true);
            else {
                stage++;
                garden();
            }
        }
        return;
    }
    int d = pressed(U, KEY_UP)      ? 0
            : pressed(R, KEY_RIGHT) ? 1
            : pressed(D, KEY_DOWN)  ? 2
            : pressed(L, KEY_LEFT)  ? 3
                                    : -1;
    if (d >= 0) {
        int n = neighbor(cursor, d);
        if (n >= 0) {
            cursor = n;
            ping(0);
        }
    }
    if (down(B, KEY_X)) {
        if (++hold == 32) {
            for (int i = 0; i < side * side; i++)
                if (cell[i] != answer[i]) {
                    cursor = i;
                    hints++;
                    ping(9);
                    break;
                }
        }
    } else {
        if (hold && hold < 32 && moves) {
            cursor = history[--moves];
            cell[cursor] = rotateTile(cursor, cell[cursor], true);
            ping(3);
        }
        hold = 0;
    }
    if (pressed(A, KEY_SPACE)) {
        if (moves == 4096) {
            garden();
            return;
        }
        history[moves++] = cursor;
        cell[cursor] = rotateTile(cursor, cell[cursor], false);
        ping(5);
    }
    int old = lightCount;
    illuminate();
    if (lightCount > old) {
        spray(pos(cursor), SUN, 16);
        ping(10);
    }
    if (lightCount == side * side) {
        solved = 1;
        if (stage >= unlocked && stage < 11) {
            unlocked = stage + 1;
            SaveFileData(checkpoints[difficulty], &unlocked, sizeof unlocked);
        }
        if (moves <= par && !hints) {
            perfect |= 1 << stage;
            SaveFileData(starsKey[difficulty], &perfect, sizeof perfect);
            score += 150;
        }
        score += 100 + fmaxf(0, side * side * 6 - moves - 15 * hints);
        for (int i = 0; i < side * side; i++)
            spray(pos(i), SUN, 5);
    }
}
static void render(void) {
    emitter(0, pos(cursor), size(), solved, SUN);
    gardenSky(GetTime());
    float t = GetTime();
    for (int i = 0; i < 120; i++) {
        float x = (i * i * 31 + i * 137) % 800, y = (i * 73) % 450 + 6 * sinf(t + i);
        glow(x, y, 9, SUN);
        DrawCircle(x, y, 1.4f + sinf(i + t), MILK);
    }
    int s = size();
    for (int i = 0; i < side * side; i++) {
        Vector2 p = pos(i);
        bool active = lit[i];
        Color color = active ? SUN : C(75929e);
        pill(p.x - s / 2 + 2, p.y - s / 2 + 3, s - 4, s - 4, C(10162c));
        pill(p.x - s / 2 + 2, p.y - s / 2, s - 4, s - 5, active ? C(584149) : C(274050));
        DrawRectangleRoundedLinesEx((Rectangle){p.x - s / 2 + 4, p.y - s / 2 + 2, s - 8, s - 9}, .31f,
                                    5, 1, Fade(color, .47f));
        for (int d = 0; d < 4; d++)
            if (cell[i] & (1 << d)) {
                Vector2 end = V(p.x + dx[d] * s * .5f, p.y + dy[d] * s * .5f);
                line(p, end, 8, INK);
                line(p, end, 4, color);
                Vector2 stem = Vector2Lerp(p, end, .55f);
                Vector2 leaf = Vector2Add(stem, V(9 * dy[d] + 5 * dx[d], -9 * dx[d] + 5 * dy[d]));
                line(stem, leaf, 3, color);
                DrawCircleV(leaf, 2.7f, color);
            }
        if (active)
            for (int d = 0; d < 4; d++)
                if (cell[i] & (1 << d)) {
                    float a = fmodf(t * .9f + i * .63f, 1) * s * .5f;
                    DrawCircle(p.x + dx[d] * a, p.y + dy[d] * a, 2.3f, MILK);
                }
        DrawCircleV(p, 11, INK);
        if (active)
            glow(p.x, p.y, s * .64f, SUN);
        if (i == root) {
            DrawCircleV(p, 17, ROSE);
            star(p.x, p.y, 13, MILK);
        } else {
            float opening = bloomSize[i];
            float reach = 4 + 5 * opening;
            for (int j = 0; j < 6; j++) {
                float a = j * PI / 3 + .45f * opening + .06f * sinf(t * 2 + i);
                Vector2 tip = V(p.x + reach * cosf(a), p.y + reach * sinf(a));
                Vector2 base = Vector2Lerp(p, tip, .51f);
                DrawCircleV(tip, 3 + opening, active ? C(ff8264) : C(7498aa));
                DrawCircleV(base, 3.3f, color);
                DrawCircleV(tip, 1.3f, active ? MILK : C(b6d1cd));
            }
            DrawCircleV(p, 4.8f, INK);
            DrawCircleV(p, 3.3f, active ? MILK : C(577587));
        }
        if (reverseTile(i))
            text("CCW", p.x - s * .28f, p.y - s * .4f, 10, ROSE);
        if (i == cursor) {
            DrawRectangleRoundedLinesEx((Rectangle){p.x - s / 2 + 3, p.y - s / 2 + 1, s - 6, s - 6},
                                        .34, 6, 3, SEA);
            float x = p.x + s * .31f, y = p.y - s * .32f;
            for (int j = -1; j <= 1; j += 2) {
                float flap = 6 + 2.5f * sinf(16 * t), tx = x + j * flap;
                DrawEllipse(tx, y + 5, flap - 1, 6, SUN);
                DrawEllipse(tx, y - 3, flap, 9, MILK);
                DrawCircle(tx, y - 5, 3, INK);
                DrawCircle(tx, y - 5, 1.6f, SEA);
                line(V(x, y - 3), V(x + j * 6, y - 14), 1.6f, MILK);
            }
            DrawEllipse(x, y, 3, 8, SEA);
        }
    }
    text(TextFormat("GARDEN  %02d / 12", stage + 1), 146, 16, 20, MILK);
    text(TextFormat("%d / %d   LIT", lightCount, side * side), 400, 16, 21, SUN);
    text(TextFormat("TURNS %d   PAR %d", moves, par), 664, 16, 20, MILK);
    if (solved || hold >= 32)
        text(solved ? (moves <= par && !hints ? "PERFECT   +150" : "GARDEN COMPLETE")
                    : "TURN THIS TILE  /  HOLD AGAIN TO CHECK",
             400, 418, 16, SEA);
    else {
        wcHint(280, 427, 26, WC_SOUTH, "", "Turn");
        wcHint(485, 427, 26, WC_EAST, "", "Undo / hold for hint");
    }
}
