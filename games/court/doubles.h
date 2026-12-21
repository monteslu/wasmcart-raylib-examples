#pragma once
typedef struct {
    Vector2 p, v;
    int cool, flash, jumpBuffer, smashBuffer;
} Jumper;
static Jumper team[4];
static Vector2 orb, speed, tail[30];
static int points[2], server, delay, hits, contact, combo, power;
static float serveDrift;
static void doubles_serve(int side) {
    hitter = -1;
    drive = 0;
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
        if (delay <= 8)
            for (int i = 0; i < 4; i++)
                if (human(i)) {
                    if (primary(i))
                        team[i].jumpBuffer = 1;
                    if (secondary(i))
                        team[i].smashBuffer = 1;
                }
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
        } else {
            if (up)
                j->jumpBuffer = 7;
            if (smash)
                j->smashBuffer = 6;
            up = j->jumpBuffer > 0;
            smash = j->smashBuffer > 0;
            if (up)
                j->jumpBuffer--;
            if (smash)
                j->smashBuffer--;
        }
        if (j->cool)
            j->cool--;
        if (j->flash)
            j->flash--;
        if (smash && !j->cool) {
            j->smashBuffer = 0;
            j->flash = 23;
            j->cool = 95;
            ping(8);
        }
        if (up && j->p.y >= 361) {
            j->jumpBuffer = 0;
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
        if (Vector2Distance(j.p, orb) > 39 || speed.y < -1)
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
        returned(i, orb, spike, human(i) ? direction(i).y : 0, tag);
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
    skyline(orb, speed, hits, delay, power, points[0], points[1], server);
    for (int i = 0; i < 2; i++) {
        text(TextFormat("%d   /   7", points[i]), 135 + 530 * i, 12, 27, wcColor(i));
        DrawRectangle(i * 400, 382, 400, 4, wcColor(i));
    }
    for (int i = 0; i < 4; i++) {
        Jumper j = team[i];
        Color c = wcColor(i);
        champion(i, j.p, j.v, orb, j.flash, true, c);
        int panel = 100 + 200 * ((int[]){0, 3, 1, 2})[i];
        text(TextFormat("P%d  %s", i + 1, human(i) ? "" : "CPU"), panel, 400, 15, c);
        pill(panel - 69, 425, 138 * (95 - j.cool) / 95, 6, c);
    }
    cometTrail(tail, 30, power ? SUN : wcColor(contact < 0 ? server : contact));
    comet(orb, speed, 15, power);
    courtFX(orb, speed, server, delay, hits);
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
