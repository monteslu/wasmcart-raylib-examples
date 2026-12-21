#pragma once
#include "banks.h"
// Radial veins and a notched rim. The center-to-edge span stays clear at
// branch junctions, even on a seven-by-seven board.
static void padAt(Vector2 p, float r, unsigned id, float opening, float t) {
    float offset = pollen(id * 317 + 819);
    float turn = offset * 6.28f + .066f * sinf(t * .62f + id);
    Color base = ColorLerp(C(063039), C(165944), pollen(id * 25 + 47));
    Color tint = ColorLerp(base, ColorLerp(C(883f43), C(8e5a1b), offset), opening);
    Color rim = ColorLerp(C(62b893), SUN, opening);
    DrawEllipseV(Vector2Add(p, V(0, 4)), r, r, Fade(C(030d25), .66f));
    Vector2 prev = p;
    for (int i = 0; i <= 36; i++) {
        float angle = turn + i * PI / 18;
        float size = r * (.93f + .035f * sinf(3 * angle + offset) + .032f * sinf(5 * angle + id) +
                          .025f * pollen(i % 36 + id));
        if (i == 0 || i == 36)
            size *= .46f;
        Vector2 cur = Vector2Add(p, V(size * cosf(angle), size * sinf(angle)));
        if (i) {
            Color edge =
                ColorLerp(tint, rim, .11f + .12f * cosf(2.35f + angle) + .07f * pollen(i + id));
            DrawTriangleGradient(p, cur, prev, ColorLerp(tint, INK, .5f), edge, tint);
            line(prev, cur, 1.4f, Fade(rim, .44f + .29f * cosf(angle + 2)));
            if (i % 4 == 1)
                line(p, Vector2Lerp(p, cur, .88f), .85f, Fade(rim, .25f));
        }
        prev = cur;
    }
    for (int j = 0; j < 3; j++) {
        float a = pollen(j * 163 + id) * 2 * PI, d = (.51f + pollen(id + j * 61) * .22f) * r;
        Vector2 drop = Vector2Add(p, V(d * cosf(a), d * sinf(a)));
        DrawCircleV(drop, 1.9f, Fade(INK, .56f));
        DrawCircleV(Vector2Subtract(drop, V(.5f, .7f)), 1, Fade(WHITE, .67f));
    }
}
static void pond(float t, Vector2 at, float wave, float progress) {
    static Shader surface;
    if (!surface.id)
        surface = LoadShader(NULL, "pond.fs");
    Vector4 info = {t, stage,
                    nightFlight ? (float[]){411, 548, 227, 373}[poolIndex()]
                    : stage % 2 ? 651
                                : 127,
                    progress};
    Vector4 here = {at.x, at.y, wave, nightFlight};
    SetShaderValue(surface, GetShaderLocation(surface, "season"), &info, SHADER_UNIFORM_VEC4);
    SetShaderValue(surface, GetShaderLocation(surface, "lantern"), &here, SHADER_UNIFORM_VEC4);
    BeginShaderMode(surface);
    DrawRectangle(0, 0, 800, 450, WHITE);
    EndShaderMode();
    // Banks of reeds grow inward at different angles along the shoreline.
    for (int j = 0; j < 48; j++) {
        unsigned id = stage * 197 + j * 49 + 17;
        float depth = pollen(id);
        float x = j % 2 ? 809 : -9;
        Vector2 base = V(x, 455 * pollen(id * 191));
        float a = (j % 2 ? PI : 0) + (pollen(id * 23) - .5f) * 2.7f + .07f * sinf(t + j);
        petal(base, a, (nightFlight ? 18 : 34) + depth * (nightFlight ? 33 : 82), 3 + depth * 9,
              ColorLerp(C(13364e), C(359578), pollen(id + 3)));
    }
    for (int j = 0; j < (nightFlight ? 10 : 21); j++) {
        int id = stage * 231 + j * 97;
        float x = 8 + (nightFlight ? 38 : 166) * pollen(id + 16);
        float y = 16 + 415 * pollen(id + 170);
        Vector2 p =
            V((j % 2 ? x : 800 - x) + 2 * cosf(t * .52f + j), y + 1.8f * sinf(t * .84f + j));
        float r = 8 + 24 * pollen(id + 34);
        padAt(p, r, id, 0, t);
        if (j % 3 == 2 && !nightFlight)
            blossom(p, id, r * .8f, j + t * .03f, true, cultivar());
    }
    shore(t);
}
static void drawSpider(int i, float t) {
    Vector2 p = spiderAt(i);
    bool trapped = silk.webbed[i] > 0;
    if (!trapped && silk.weaving && encircled(p))
        DrawRing(p, 26, 28, 0, 360, 34, SUN);
    Color face = trapped ? SEA : ROSE;
    glow(p.x, p.y, 36, face);
    for (int j = 0; j < 8; j++) {
        float a = j * PI * .25f;
        float flex = .32f * sinf((trapped ? 0 : t * 14) + j * 3.6f);
        Vector2 knee = Vector2Add(p, V(cosf(a + flex) * 15, sinf(a + flex) * 15));
        Vector2 foot = Vector2Add(p, V(cosf(a) * 22, sinf(a) * 22));
        line(p, knee, 4, INK);
        line(knee, foot, 3, INK);
        line(knee, foot, 1, face);
    }
    DrawEllipseV(p, 12, 15, INK);
    enamel(p.x, p.y + 3, 10, 10, ColorLerp(INK, face, .65f));
    for (int s = -1; s <= 1; s += 2)
        DrawCircle(p.x + 4 * s, p.y - 7, 2.6f, face);
    if (trapped) {
        DrawRing(p, 24, 26, -90, 360 * silk.webbed[i] / 210.f - 90, 32, SEA);
        for (int k = 0; k < 4; k++)
            line(V(p.x - 18, p.y - 7 + 4 * k), V(p.x + 18, p.y + 10 - 5 * k), 1.6f, MILK);
    }
}
static void flightView(float t) {
    emitter(0, silk.p, 45, 0, SEA);
    pond(t, silk.p, silk.flash ? 27 - silk.flash : 0, silk.caught / (float)totalBuds());
    for (int i = 0; i < totalBuds(); i++) {
        Vector2 p = lotus(i);
        float z = silk.opening[i];
        bool target = !z && silk.weaving && encircled(p);
        float variation = pollen(stage * 217 + 17 * i);
        Color flower =
            ColorLerp(cultivar(), i % 2 ? C(7bd7ff) : C(ff5882), .34f + .61f * variation);
        Color c = target ? SEA : z ? flower : SUN;
        float a = i * 2.4f + t * .17f;
        padAt(p, 39 + i % 3, stage * 479 + 127 * i, z * .69f, t);
        glow(p.x, p.y, 43 + 22 * z, c);
        if (target)
            DrawRing(p, 38, 41, 0, 360, 32, MILK);
        if (!z) {
            for (int j = 0; j < 3; j++)
                DrawRing(p, 29, 31, 120 * j + a * 57, 120 * j + a * 57 + 70, 18, c);
        }
        blossom(p, 39 * i + 32, 17 + z * 16 + 2 * sinf(t * 3 + i), a, true, c);
        if (z) {
            star(p.x, p.y, 8, MILK);
            for (int k = 0; k < 3; k++) {
                float phase = a * 4 + 2 * PI * k / 3;
                DrawCircle(p.x + cosf(phase) * 23, p.y + sinf(phase) * 23, 1.63f, MILK);
            }
        }
    }
    if (silk.weaving || silk.flash) {
        float alpha = silk.weaving ? 1 : silk.flash / 26.f;
        Color c = silk.weaving               ? (silk.extended ? SUN : SEA)
                  : silk.combo || silk.bonus ? SUN
                                             : ROSE;
        for (int i = 1; i < silk.count; i++) {
            Vector2 a = silk.trail[i - 1], b = silk.trail[i];
            line(a, b, 8, Fade(INK, alpha * .68f));
            line(a, b, 3.6f, Fade(c, alpha));
            if (i % 4 == 0)
                DrawCircleV(b, 2.4f, Fade(MILK, alpha));
        }
        Vector2 start = silk.trail[0], end = silk.trail[silk.count - 1];
        if (!silk.weaving)
            line(start, end, 3, Fade(c, alpha));
        else {
            DrawCircleV(start, 12, INK);
            DrawRing(start, 6, 10, 0, 360, 20, MILK);
            int count = Vector2Distance(start, end) / 10;
            for (int j = 1; j < count; j++)
                DrawCircleV(Vector2Lerp(start, end, (float)j / count), 1.6f, MILK);
        }
    }
    for (int i = 0; i < spiders(); i++)
        drawSpider(i, t);
    for (int i = 19; i > 0; i--)
        DrawCircleV(silk.trace[i], 5 - i * .22f, Fade(SEA, (20 - i) * .036f));
    if (silk.ward)
        DrawRing(silk.p, 27, 29, 0, 360, 38, SEA);
    glow(silk.p.x, silk.p.y, 47, SEA);
    mothAt(silk.p, t, 1.38f, SEA);
    if (hideHud())
        return;
    pill(30, 6, 740, 36, Fade(INK, .9f));
    text(gardenName[stage], 126, 13, 18, MILK);
    text(TextFormat("%d / %d  LIT", silk.caught, totalBuds()), 298, 13, 18, SUN);
    text(TextFormat("SCORE  %05d", score), 497, 13, 18, MILK);
    text(TextFormat("%02d s", (silk.time + 59) / 60), 692, 12, 19, silk.time < 600 ? ROSE : SEA);
    pill(39, 408, 722, 39, INK);
    if (silk.transition)
        text("POND IN BLOOM", 400, 416, 20, SUN);
    else {
        wcHint(169, 427, 24, WC_SOUTH, "", silk.weaving ? "Release to close" : "Hold to draw");
        bool doubleSilk = silk.weaving ? silk.extended : silk.bonus;
        if (doubleSilk)
            text("DOUBLE SILK", 400, 409, 12, SUN);
        float remaining =
            silk.weaving
                ? 1 - (silk.length + Vector2Distance(silk.trail[0], silk.trail[silk.count - 1])) /
                          spool()
                : 1;
        pill(310, 423, 180, 9, C(34405a));
        if (remaining > .01f)
            pill(310, 423, 180 * remaining, 9, remaining < .22f ? ROSE : doubleSilk ? SUN : SEA);
        wcHint(626, 427, 24, WC_EAST, "", silk.charge ? "Charging" : "Dash");
    }
    if (silk.flash && silk.combo)
        text(TextFormat("+%d", silk.combo * 100 + 75 * (silk.combo - 1)), silk.p.x,
             Clamp(silk.p.y - 61, 48, 364), 21, SUN);
}
static void displayMoth(Vector2 p, float t, float scale) {
    Vector2 at = V(p.x, p.y + 5 * sinf(t * 2));
    DrawCircleGradient(at, scale * 31, Fade(C(fffab3), .51f), Fade(SUN, 0));
    for (int j = 0; j < 42; j++) {
        float a = j * 2.41f + .24f * t;
        Vector2 spark = Vector2Add(at, V(cosf(a) * scale * (17 + 14 * pollen(j * 16)),
                                         sinf(a) * scale * (16 + 7 * pollen(j * 331))));
        float r = 1 + .81f * sinf(a * 4 + t * 3);
        DrawCircleV(spark, r, MILK);
        if (j % 4 == 0)
            star(spark.x, spark.y, 3 * r, SUN);
    }
    mothAt(at, .069f * sinf(t * 2.4f) - .027f, scale, SEA);
}
static void gardenTitle(void) {
    DrawRectangleGradientH(0, 0, 601, 450, INK, Fade(INK, 0));
    text(NAME, 243, 44, 61, C(291834));
    text(NAME, 243, 40, 61, MILK);
    panel(36, 121, 413, 232, C(8ddac0));
    text(nightFlight ? "NIGHT FLIGHT" : "LANTERN GARDENS", 243, 138, 25, SUN);
    label(nightFlight ? "Loop silk around flowers. Dodge spiders." : RULE, 243, 179, 389, 17, MILK);
    if (!nightFlight)
        label(TextFormat("<   %s   %02d / %02d   >    %s", gardenName[firstGarden], firstGarden + 1,
                        unlocked + 1, perfect & (1 << firstGarden) ? "PERFECT" : ""),
             243, 207, 385, 16, SEA);
    else
        label("Hold Space to draw. Release to close. X dashes.", 243, 207, 390, 16, SEA);
    wcHint(243, 259, 26, WC_WEST, "",
           nightFlight ? "C   /   Play the puzzles" : "C   /   Fly freely");
    const char *unlock = medals & badgeFor(false) ? "CLEARED" : medals ? "REMIX OPEN" : "WIN FOR REMIX";
    label(TextFormat("UP / DOWN   %s    |    %s", tiers[difficulty], unlock), 243, 291, 378, 16, MILK);
    text(TextFormat("BEST   %06d", best), 243, 319, 16, MILK);
    pill(86, 370, 314, 45, INK);
    wcHint(243, 392, 26, WC_SOUTH, "", "Space   /   Play");
}
