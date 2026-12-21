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
    side = difficulty == EASY     ? 3 + stage / 4
           : difficulty == EXPERT ? 6 + stage / 6
                                  : 4 + stage / 3;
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
static float pollen(unsigned k) {
    k ^= k >> 16;
    k *= 0x7feb352du;
    k ^= k >> 15;
    k *= 0x846ca68bu;
    k ^= k >> 16;
    return (k >> 8) * (1.f / 16777216.f);
}
// Split petals down the central vein. One side catches the lantern light.
static void petal(Vector2 p, float angle, float reach, float width, Color color) {
    Vector2 dir = V(cosf(angle), sinf(angle));
    Vector2 tip = Vector2Add(p, Vector2Scale(dir, reach));
    Vector2 mid = Vector2Lerp(p, tip, .63f);
    Vector2 offset = V(dir.y * width, -dir.x * width);
    DrawTriangle(p, tip, Vector2Add(mid, offset), color);
    DrawTriangle(p, Vector2Subtract(mid, offset), tip, ColorLerp(color, INK, .27f));
}
static void mothAt(Vector2 p, float t, float scale, Color accent) {
    float wing = (.7f + .28f * cosf(14 * t + .45f * sinf(t * 7))) * scale;
    for (int j = -1; j <= 1; j += 2) {
        float x = p.x + j * 10 * wing;
        DrawEllipse(x, p.y + 5 * scale, 6.9f * wing, 7 * scale, accent);
        DrawEllipse(x, p.y + 4 * scale, 4.4f * wing, 4.2f * scale, C(f98e58));
        Vector2 top = V(x + j * 6 * wing, p.y - 10 * scale);
        line(p, top, 10 * wing, MILK);
        DrawEllipse(x, p.y - 5 * scale, 9 * wing, 7.9f * scale, MILK);
        DrawEllipse(x, p.y - 4 * scale, 5.2f * wing, 5.3f * scale, accent);
        DrawCircle(x, p.y - 4 * scale, 3.3f * wing, INK);
        DrawCircle(x + j * .64f, p.y - 5 * scale, 1.46f * wing, MILK);
        Vector2 end = Vector2Add(p, V(j * 5 * scale, -14 * scale));
        line(p, end, 1.35f * scale, SUN);
        DrawCircleV(end, 1.47f * scale, MILK);
    }
    DrawEllipseV(p, 3.73f * scale, 9 * scale, C(422734));
    DrawEllipseV(p, 2.22f * scale, 7 * scale, SUN);
    DrawCircle(p.x, p.y - 4 * scale, 3.25f * scale, INK);
    for (int j = -1; j <= 1; j += 2)
        DrawCircle(p.x + j * 1.55f * scale, p.y - 5 * scale, .94f * scale, MILK);
}
static void duskGarden(float t) {
    backdrop();
    DrawCircleGradient(V(132, 126), 155, Fade(C(ffb45e), .42f), Fade(SUN, 0));
    DrawCircleGradient(V(695, 187), 132, Fade(C(fb8068), .33f), Fade(ROSE, 0));
    for (int i = 0; i < 165; i++) {
        float depth = pollen(i + 344);
        float x = pollen(i * 23) * 800 + 14 * sinf(.6f * t + i),
              y = 451 - fmodf(pollen(i + 7) * 470 + t * (4 + depth * 11), 470);
        float f = .53f + .42f * sinf(t * 2 + 721 * pollen(i + 985));
        DrawCircleGradient(V(x, y), 5 + depth * 11, Fade(SUN, f * .48f), Fade(SUN, 0));
        DrawCircle(x, y, .41f + depth * 1.43f, Fade(MILK, f));
    }
    for (int i = 1; i < 73; i++) {
        float x = 11 + 197 * pollen(i * 931);
        if (i % 2)
            x = 800 - x;
        float z = pollen(i + 51);
        float y = 408 - 44 * z + 23 * sinf(i * 4.01f);
        Vector2 p = V(x + 3 * sinf(t * .81f + i), y);
        line(V(x - 5, 453), p, 1 + z, C(193951));
        Color c = ColorLerp(C(f37b84), C(ffca78), pollen(i * 139));
        for (int j = 0; j < 5; j++)
            petal(p, j * PI * .4f + i + t * .1f, 3 + z * 6, 1.5f + z * 1.4f, c);
        DrawCircleV(p, 1.9f, MILK);
        if (z > .64f)
            glow(x, y, 13, C(ffb04b));
    }
    for (int i = 0; i < 6; i++) {
        float phase = t * .49f + i * 3.82f;
        Vector2 pt = V((i % 2 ? 684 : 111) + 72 * sinf(phase),
                       214 + 89 * cosf(phase * 1.77f + i) + 14 * sinf(t * 2 + i));
        for (int j = 1; j < 9; j++) {
            float a = phase - j * .057f;
            float x = (i % 2 ? 684 : 111) + 72 * sinf(a);
            float y = 214 + 89 * cosf(a * 1.77f + i) + 14 * sinf((t - j * .116f) * 2 + i);
            DrawCircle(x, y, 2 - .17f * j, Fade(SUN, .73f - .073f * j));
        }
        glow(pt.x, pt.y, 21, SUN);
        mothAt(pt, t + i, .32f + .19f * pollen(i), i % 3 ? SUN : ROSE);
    }
}
static void render(void) {
    emitter(0, pos(cursor), size(), solved, SUN);
    float t = GetTime();
    duskGarden(t);
    int s = size();
    for (int i = 0; i < side * side; i++) {
        Vector2 p = pos(i);
        bool active = lit[i];
        unsigned seedling = stage * 713 + i * 431;
        float variation = pollen(seedling);
        Color color = active ? SUN : C(92c7cc);
        Color tile = active ? ColorLerp(C(49283f), C(643632), variation)
                            : ColorLerp(C(1d374e), C(134546), variation);
        pill(p.x - s / 2, p.y - s / 2 + 4, s, s, Fade(INK, .8f));
        pill(p.x - s / 2 + 2, p.y - s / 2 + 3, s - 4, s - 4, C(10162c));
        pill(p.x - s / 2 + 2, p.y - s / 2, s - 4, s - 5, tile);
        DrawRectangleRoundedLinesEx((Rectangle){p.x - s / 2 + 4, p.y - s / 2 + 2, s - 8, s - 9},
                                    .31f, 5, 1, Fade(color, .47f));
        DrawCircleGradient(p, s * .47f, Fade(active ? SUN : C(6ccbcd), .18f), Fade(INK, 0));
        for (int j = 0; j < 18; j++) {
            Vector2 mote = Vector2Add(p, V((pollen(seedling + 57 * j) - .5f) * s * .73f,
                                           (pollen(seedling + 19 * j) - .5f) * s * .73f));
            DrawCircleV(mote, .32f + .78f * pollen(seedling + j), Fade(color, .41f));
        }
        for (int d = 0; d < 4; d++)
            if (cell[i] & (1 << d)) {
                Vector2 end = V(p.x + dx[d] * s * .5f, p.y + dy[d] * s * .5f);
                line(p, end, 8, INK);
                line(p, end, 4, color);
                Vector2 stem = Vector2Lerp(p, end, .55f);
                Vector2 leaf = Vector2Add(stem, V(9 * dy[d] + 5 * dx[d], -9 * dx[d] + 5 * dy[d]));
                float angle = atan2f(leaf.y - stem.y, leaf.x - stem.x);
                petal(stem, angle, s * .176f, 3.69f, color);
                if (s >= 72)
                    petal(Vector2Lerp(p, end, .68f), angle + 1.94f, s * .135f, 3.1f, color);
                if (active)
                    line(p, end, 1.3f, MILK);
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
            int petals = 5 + (int)(variation * 4);
            float reach = fminf(s * .26f, 10 + 9 * opening);
            Color hue = active ? ColorLerp(C(f56271), C(ffc169), variation) : C(6198aa);
            for (int j = 0; j < petals; j++) {
                float a =
                    j * 2 * PI / petals + .74f * opening + .077f * sinf(t * 2 + i) + variation * PI;
                petal(p, a, reach, reach * .34f, hue);
                petal(p, a + PI / petals, reach * .76f, reach * .22f, color);
                DrawCircle(p.x + .78f * reach * cosf(a), p.y + .78f * reach * sinf(a), 1.17f,
                           active ? MILK : C(afd3db));
            }
            DrawCircleV(p, 5.3f, INK);
            DrawCircleV(p, 3.1f, active ? MILK : C(6194af));
        }
        if (reverseTile(i))
            text("CCW", p.x - s * .28f, p.y - s * .4f, 10, ROSE);
        if (i == cursor) {
            DrawRectangleRoundedLinesEx((Rectangle){p.x - s / 2 + 3, p.y - s / 2 + 1, s - 6, s - 6},
                                        .34, 6, 3, SEA);
        }
    }
    Vector2 perch = Vector2Add(pos(cursor), V(s * .29f, s * -.32f + 1.84f * sinf(t * 4)));
    glow(perch.x, perch.y, 24, SEA);
    mothAt(perch, t, Clamp(s / 76.f, .69f, 1.02f), SEA);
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
