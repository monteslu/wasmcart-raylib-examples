#pragma once
typedef struct {
    Vector2 p, v;
    int cool, flash;
} Jumper;
static Jumper team[4];
static Vector2 orb, speed, tail[30];
static int points[2], server, delay, hits, contact, combo, power;
static float serveDrift;
static void doubles_serve(int side) {
    serveDrift = .01f * GetRandomValue(-42, 42);
    server = side;
    delay = 60;
    hits = power = combo = 0;
    contact = -1;
    for (int i = 0; i < 4; i++) {
        float x = i < 2 ? 116 : 302;
        team[i] = (Jumper){.p = V(i % 2 ? 800 - x : x, 361)};
    }
    orb = V(side ? 654 : 146, 143);
    speed = V((side ? -1.35f : 1.35f) + serveDrift, 0);
    for (int i = 0; i < 30; i++)
        tail[i] = orb;
}
static void doubles_reset(void) {
    points[0] = points[1] = score = 0;
    doubles_serve(0);
}
static void doubles_step(void) {
    if (delay) {
        delay--;
        return;
    }
    for (int i = 0; i < 4; i++) {
        Jumper *j = team + i;
        int sign = i % 2 ? -1 : 1;
        float dx = direction(i).x;
        bool up = primary(i), smash = secondary(i);
        if (!human(i)) {
            float goal = orb.x + speed.x * 4 +
                         fminf(80, (difficulty == EASY     ? 43
                                    : difficulty == EXPERT ? 3
                                                           : 10) +
                                       hits * 7) *
                             sinf(serveDrift * 50 + hits * 14 + i * 19);
            if (sign < 0)
                goal = 800 - goal;
            goal = i >= 2 ? Clamp(goal, 208, 364) : Clamp(goal, 36, 204);
            if (sign < 0)
                goal = 800 - goal;
            dx = Clamp((goal - j->p.x) * .105f, -1, 1);
            up = fabsf(orb.x - j->p.x) < 49 && orb.y > 178 && speed.y > 2;
            smash = up && i >= 2 && difficulty != EASY;
        }
        if (j->cool)
            j->cool--;
        if (j->flash)
            j->flash--;
        if (smash && !j->cool) {
            j->flash = 23;
            j->cool = 95;
            ping(8);
        }
        if (up && j->p.y >= 361) {
            j->v.y = -10.7f;
            ping(3);
        }
        j->v.x = Lerp(j->v.x, dx * 5, .36f);
        j->v.y += .42f;
        j->p = Vector2Add(j->p, j->v);
        j->p.x = Clamp(j->p.x, sign > 0 ? 22 : 429, sign > 0 ? 371 : 778);
        if (j->p.y >= 361) {
            j->p.y = 361;
            j->v.y = 0;
        }
    }
    for (int k = 29; k; k--)
        tail[k] = tail[k - 1];
    tail[0] = orb;
    speed.y += (difficulty == REMIX ? gravity(hits) : .227f) + fminf(.19f, .013f * hits);
    orb = Vector2Add(orb, speed);
    if (orb.x < 14 || orb.x > 786) {
        speed.x *= -1;
        orb.x = Clamp(orb.x, 14, 786);
        ping(1);
    }
    if (orb.y < 54) {
        speed.y = fabsf(speed.y);
        orb.y = 54;
    }
    if (orb.y > 253 && fabsf(orb.x - 400) < 20) {
        if (tail[0].y <= 253) {
            orb.y = 252;
            speed.y = -fabsf(speed.y);
            if (fabsf(speed.x) < 2)
                speed.x = 2;
        } else {
            speed.x = orb.x < 400 ? -fabsf(speed.x) : fabsf(speed.x);
            orb.x = orb.x < 400 ? 380 : 420;
        }
    }
    if (power)
        power--;
    for (int i = 0; i < 4; i++) {
        Jumper j = team[i];
        int s = i % 2 ? -1 : 1;
        if (Vector2Distance(j.p, orb) > 39 - fminf(10, hits * .7f) || speed.y < -1)
            continue;
        bool tag = contact == (i ^ 2);
        if (tag)
            combo++;
        else if (contact >= 0 && contact % 2 != i % 2)
            combo = 0;
        contact = i;
        hits++;
        bool spike = j.flash || tag;
        float aim = (orb.x - j.p.x) * .062f + .22f * j.v.x;
        // A normal backcourt hit sets up the teammate nearest the net.
        speed = V(s * (spike ? 8.4f : i < 2 ? 2.45f : 4.25f) + aim, spike ? -7.25f : -9.8f);
        orb.y = j.p.y - 40;
        if (!spike && human(i))
            speed = shot(speed, direction(i).y, i % 2, orb);
        power = spike ? 32 : 0;
        spray(orb, wcColor(i), spike ? 42 : 19);
        ping(spike ? 11 : 5);
        break;
    }
    if (orb.y >= 371) {
        int scorer = orb.x < 400;
        points[scorer]++;
        score += 100 + hits * 10 + combo * 25;
        ping(10);
        spray(orb, wcColor(scorer), 53);
        if (points[scorer] == 7)
            finish(scorer ? "P2 + P4 WIN" : "P1 + P3 WIN", human(scorer) || human(scorer + 2));
        else
            doubles_serve(scorer);
    }
}
static void doubles_render(void) {
    emitter(0, orb, power ? 1 : 0, 0, SUN);
    skyline();
    for (int i = 0; i < 2; i++) {
        text(TextFormat("%d   /   7", points[i]), 135 + 530 * i, 12, 27, wcColor(i));
        DrawRectangle(i * 400, 382, 400, 4, wcColor(i));
    }
    for (int i = 0; i < 4; i++) {
        Jumper j = team[i];
        int x = j.p.x, y = j.p.y;
        Color c = wcColor(i);
        DrawEllipse(x, 390, 29, 5, Fade(BLACK, .5f));
        glow(x, y, 50, c);
        for (int k = -1; k <= 1; k += 2) {
            DrawEllipse(x + k * 13, y + 18, 9, 5, c);
            DrawCircle(x + k * 23, y + (j.flash ? -13 : 3), 6, MILK);
        }
        helmet(x, y, 21, c);
        pill(x - 16, y - 12, 32, 20, INK);
        text(TextFormat("%d", i + 1), x, y - 11, 17, WHITE);
        if (j.flash) {
            DrawRing(V(x, y), 29, 32, 0, 360, 32, SUN);
            glow(x, y, 37, SUN);
        }
        int panel = 100 + 200 * ((int[]){0, 3, 1, 2})[i];
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), panel, 400, 15, c);
        pill(panel - 69, 425, 138 * (95 - j.cool) / 95, 6, c);
    }
    cometTrail(tail, 30, power ? SUN : ROSE);
    glow(orb.x, orb.y, 60, SUN);
    DrawCircleV(orb, 15, SUN);
    DrawCircleV(orb, 11, WHITE);
    text(delay   ? TextFormat("P%d  SERVES", server + 1)
         : power ? "SUPER RETURN"
                 : TextFormat("RALLY   %02d", hits),
         400, 16, 21, MILK);
}

static void standings(void) {
    for (int i = 0; i < 4; i++) {
        int cx = 193 + 138 * i;
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), cx, 206, 18, wcColor(i));
        text(TextFormat("%d PTS", points[i % 2]), cx, 237, 20, MILK);
    }
}
