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
static int par, peakLit, bestChain, chainFlash, hintTurns;
static int nectar(void) { return bestChain > 1 ? 10 * (bestChain - 1) : 0; }

// Only advancing the garden's high-water mark can win nectar.
// Reconnecting an intentionally broken branch or undoing gives no repeat credit.
static void harvest(bool forward) {
    int growth = lightCount - peakLit;
    if (growth <= 0)
        return;
    peakLit = lightCount;
    if (forward && growth > bestChain) {
        bestChain = growth;
        if (growth >= 2)
            chainFlash = 90;
    }
}
static bool reverseTile(int i) { return difficulty == REMIX && (i + stage) % 3 == 0; }

static float bloomSize[N], spin[N];
static Vector2 flight;
static int repeatDir, repeatAge;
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
        bloomSize[i] = spin[i] = 0;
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
    peakLit = lightCount;
    bestChain = chainFlash = hintTurns = 0;
    repeatDir = -1;
    repeatAge = 0;
    flight = V(0, 0);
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
static void landOn(int n) {
    flight = Vector2Add(flight, Vector2Subtract(pos(cursor), pos(n)));
    cursor = n;
    hintTurns = 0;
}

static void twist(bool undo) {
    cell[cursor] = rotateTile(cursor, cell[cursor], undo);
    spin[cursor] += reverseTile(cursor) != undo ? PI * .5f : -PI * .5f;
}
static void step(void) {
    flight = Vector2Scale(flight, .64f);
    if (Vector2LengthSqr(flight) < .5f)
        flight = V(0, 0);
    for (int i = 0; i < side * side; i++) {
        spin[i] *= .64f;
        if (fabsf(spin[i]) < .015f)
            spin[i] = 0;
    }
    if (chainFlash)
        --chainFlash;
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
        repeatDir = d;
        repeatAge = 0;
    } else if (repeatDir >= 0) {
        int dirs[] = {U, R, D, L}, keys[] = {KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT};
        if (!down(dirs[repeatDir], keys[repeatDir]))
            repeatDir = -1;
        else if (++repeatAge >= 18 && repeatAge % 6 == 0)
            d = repeatDir;
    }
    if (d >= 0) {
        int n = neighbor(cursor, d);
        if (n >= 0) {
            landOn(n);
            ping(0);
        }
    }
    if (down(B, KEY_X)) {
        if (++hold == 32) {
            for (int i = 0; i < side * side; i++)
                if (cell[i] != answer[i]) {
                    landOn(i);
                    hints++;
                    hintTurns = 0;
                    for (int m = cell[i]; m != answer[i]; m = rotateTile(i, m, false))
                        hintTurns++;
                    ping(9);
                    break;
                }
        }
    } else {
        if (hold && hold < 32 && moves) {
            landOn(history[--moves]);
            twist(true);
            ping(3);
        }
        hold = 0;
    }
    bool forward = pressed(A, KEY_SPACE);
    if (forward) {
        hintTurns = 0;
        if (moves == 4096) {
            garden();
            return;
        }
        history[moves++] = cursor;
        twist(false);
        ping(5);
    }
    int old = lightCount;
    illuminate();
    harvest(forward);
    if (lightCount > old) {
        spray(pos(cursor), SUN, 16);
        ping(lightCount - old >= 3 ? 11 : 10);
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
        score += 100 + nectar() + fmaxf(0, side * side * 6 - moves - 15 * hints);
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
#include "moth/botany.h"
static void duskGarden(float t) {
    backdrop();
    Color season = cultivar();
    DrawRectangle(0, 0, 800, 450, Fade(ColorLerp(INK, season, .55f), .22f));
    DrawCircleGradient(V(96, 190), 236, Fade(season, .28f), Fade(season, 0));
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
    for (int k = 0; k < 46; k++) {
        int i = k + stage * 269 + 17;
        float x = 11 + 197 * pollen(i * 931);
        if (i % 2)
            x = 800 - x;
        float z = pollen(i + 51);
        float y = 433 - 76 * z + 25 * sinf(i * 4.01f);
        Vector2 p = V(x + 3 * sinf(t * .81f + i), y);
        Vector2 base = V(x + 19 * cosf(i), 456), elbow = Vector2Lerp(base, p, .54f);
        elbow.x += sinf(i * 5.2f) * 9;
        line(base, elbow, 2, C(155460));
        line(elbow, p, 1.6f, C(328678));
        petal(elbow, -.57f, 22 * z + 9, 5 * z + 1, C(369a86));
        petal(Vector2Lerp(elbow, p, .49f), -2.55f, 13 * z + 7, 4 * z + 1, C(59ae90));
        float drift = .5f + .5f * sinf(x * .057f + stage * 1.72f + z * 1.64f);
        Color blush = ColorLerp(C(d24396), C(9662df), pollen(i * 177));
        Color c = ColorLerp(season, drift < .56f ? blush : SUN, .85f * fabsf(2 * drift - 1));
        if (z > .4f)
            glow(p.x, y, 21, season);
        blossom(p, i, 4 + 13 * z, .23f * sinf(t + i) + i, true, c);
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
        mothAt(pt, t + i, .32f + .19f * pollen(i), i % 3 ? season : SUN);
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
        tile = ColorLerp(tile, cultivar(), active ? .13f : .064f);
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
                Vector2 dir = Vector2Rotate(V(dx[d], dy[d]), spin[i]);
                Vector2 end = Vector2Add(p, Vector2Scale(dir, s * .5f));
                line(p, end, 8, INK);
                line(p, end, 4, color);
                Vector2 stem = Vector2Lerp(p, end, .55f);
                Vector2 leaf = Vector2Add(stem, V(9 * dir.y + 5 * dir.x, -9 * dir.x + 5 * dir.y));
                float angle = atan2f(leaf.y - stem.y, leaf.x - stem.x);
                petal(stem, angle, s * .176f, 3.69f, color);
                if (s >= 72)
                    petal(Vector2Lerp(p, end, .68f), angle + 1.94f, s * .135f, 3.1f, color);
                if (active)
                    line(p, end, 1.3f, MILK);
            }
        if (active && !spin[i])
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
            float pulse = sinf(opening * PI);
            float wave =
                solved ? fmaxf(0, 1 - fabsf(solved * .13f - Vector2Distance(pos(root), p) / s - 2) *
                                          .5f)
                       : 0;
            float reach = fminf(s * .317f, 11 + 12 * opening) + 4 * pulse + 6 * wave;
            Color hue = active ? ColorLerp(cultivar(), variation < .43f ? C(e7497e) : C(ffc169),
                                           fabsf(variation - .5f) * 1.5f)
                               : C(54869d);
            blossom(p, seedling, reach,
                    spin[i] + opening * .54f + .068f * sinf(t * 2 + i) + variation * PI, active,
                    hue);
            if (wave > 0)
                glow(p.x, p.y, reach * 1.8f, MILK);
        }
        if (reverseTile(i))
            text("CCW", p.x - s * .28f, p.y - s * .4f, 10, ROSE);
        if (i == cursor) {
            DrawRectangleRoundedLinesEx((Rectangle){p.x - s / 2 + 3, p.y - s / 2 + 1, s - 6, s - 6},
                                        .34, 6, 3, SEA);
        }
    }
    Vector2 perch = Vector2Add(pos(cursor), V(s * .29f, s * -.32f + 1.84f * sinf(t * 4)));
    perch = Vector2Add(perch, flight);
    glow(perch.x, perch.y, 24, SEA);
    mothAt(perch, t, Clamp(s / 76.f, .69f, 1.02f), SEA);
    if (chainFlash) {
        float q = 1 - chainFlash / 90.f;
        Vector2 visit = Vector2Lerp(pos(root), V(108, 278), q);
        visit.y -= 118 * sinf(q * PI);
        glow(visit.x, visit.y, 33, cultivar());
        mothAt(visit, t * 1.35f, .97f, cultivar());
    }
    if (hideHud())
        return;
    pill(18, 291, 175, 51, Fade(C(0b1634), .83f));
    text(gardenName[stage], 105, 296, 15, MILK);
    text(bestChain > 1 ? TextFormat("CHAIN %d   +%d", bestChain, nectar()) : "LINK 2+ IN ONE TURN",
         105, 318, bestChain > 1 ? 16 : 13, chainFlash ? MILK : SUN);
    text(TextFormat("GARDEN  %02d / 12", stage + 1), 146, 16, 20, MILK);
    text(TextFormat("%d / %d   LIT", lightCount, side * side), 400, 16, 21, SUN);
    text(TextFormat("TURNS %d   PAR %d", moves, par), 664, 16, 20, MILK);
    if (solved || (hold >= 32 && hintTurns))
        text(solved ? (moves <= par && !hints ? "PERFECT   +150" : "GARDEN COMPLETE")
                    : TextFormat("TURN THIS TILE  %d%s", hintTurns,
                                 reverseTile(cursor) ? "x  CCW" : "x"),
             400, 418, 16, SEA);
    else {
        wcHint(280, 427, 26, WC_SOUTH, "", "Turn");
        wcHint(485, 427, 26, WC_EAST, "", "Undo / hold for hint");
    }
}
