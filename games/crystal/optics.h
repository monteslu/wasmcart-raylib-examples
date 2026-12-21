#pragma once
// Rays and travelling sparks use the same end points as the gear puzzle.
static void starlight(Vector3 a, Vector3 b, float t, int k, Color glow) {
    link3(a, b, .066f, .073f, glow);
    Vector3 side = Vector3CrossProduct(Vector3Normalize(Vector3Subtract(a, b)), P(0, 1, 0));
    for (int i = 0; i < 9; i++) {
        float salt = fraction(707 * k + i * 37);
        float u = fmodf(t * (.51f + .25f * salt) + salt, 1);
        Vector3 q = Vector3Lerp(a, b, u);
        q = Vector3Add(q, Vector3Scale(side, .14f * sinf(t * 5 + salt * 24)));
        q.y += .17f * cosf(19 * salt + 4 * t);
        ball(q, .032f + .086f * sinf(PI * u), i % 3 ? MILK : glow);
    }
}
static Vector2 rayTip(int i) {
    float a = PI * .5f * (vane[i] - .1f * turnAge[i]);
    Vector2 q = post(i);
    float length = i < beamEnd() ? Vector2Distance(q, post(i + 1)) : 3.65f;
    return Vector2Add(q, V(length * sinf(a), -length * cosf(a)));
}
static void starwell(float t) {
    if (Vector2Length(hull) > 24)
        return;
    int end = beamEnd();
    Color brass = C(d79646), dark = C(283553), amber = C(ffcd49);
    Vector3 feed = P(0, 1.65, 4);
    column(P(0, 0, 4), P(0, 1.14, 4), .83f, .41f, 8, dark);
    gem(P(0, .92, 4), P(0, 2.26, 4), .54f, powered() ? amber : C(7460a1));
    if (powered())
        starlight(feed, heightAt(post(0), 1.65), t, 4, amber);
    for (int i = 0; i < 4; i++) {
        Vector2 q = post(i);
        Vector3 center = heightAt(q, 1.65);
        bool live = powered() && i <= end;
        Color c = !live ? C(57648a) : i < end || unlocked() ? SEA : amber;
        float r = i == 3 ? 1.33f : 1;
        column(heightAt(q, 0), heightAt(q, .41), 1.21f * r, 1.03f * r, 8 + i, dark);
        column(heightAt(q, .4), heightAt(q, .51), 1.07f * r, 1.07f * r, 8 + i, brass);
        column(heightAt(q, .5), heightAt(q, 1.17), .76, .39, 6, dark);
        gem(heightAt(q, .9), heightAt(q, 2.42), .56f, c);
        // The receiver is a bronze sun with a hollow crown.
        if (i == 3) {
            for (int j = 0; j < 13; j++) {
                float a = t * .19f + 2 * PI * j / 13;
                Vector3 v = P(cosf(a), sinf(a), 0);
                Vector3 from = Vector3Add(center, Vector3Scale(v, .78));
                Vector3 to = Vector3Add(center, Vector3Scale(v, 1.25f + .24f * sinf(a * 3)));
                link3(from, to, .141f, .018f, unlocked() ? SEA : brass);
            }
            if (unlocked()) {
                Vector3 top = heightAt(q, 9);
                starlight(center, top, t, 8, SEA);
                for (int j = 1; j <= 2; j++)
                    starlight(top, heightAt(lake[j], 4), t, j + 9, SEA);
            }
            continue;
        }
        float a = PI * .5f * (vane[i] - .1f * turnAge[i]);
        Vector3 dir = P(sinf(a), 0, -cosf(a));
        Vector3 tip = Vector3Add(center, Vector3Scale(dir, 1.99));
        link3(center, tip, .146f, .088f, live ? MILK : brass);
        link3(Vector3Lerp(center, tip, .64f), tip, .38f, .021f, c);
        if (live) {
            Vector3 b = heightAt(rayTip(i), 1.65f);
            starlight(center, b, t, i, c);
            if (i == end)
                ball(b, .19f + .046f * sinf(t * 9), MILK);
        }
        if (live && i == end) {
            float y = 3.12f + .17f * sinf(4 * t);
            for (int j = -1; j <= 1; j += 2)
                link3(P(q.x + j * .47f, y + .44f, q.y), heightAt(q, y), .11f, .083f, amber);
        }
    }
}

// A cut leaves a fan of spectral rays at the point of contact while the
// shield keeps following the delver. Brass petals fold shut as it recharges.
static void prismLine(float t) {
    if (!thread.planted)
        return;
    float charge = 1 - thread.recharge / (float)REFRACT;
    float distance = Vector2Distance(hull, thread.origin);
    Color color = distance > 11 ? ROSE : thread.recharge ? C(52caff) : SUN;
    Vector3 core = heightAt(thread.origin, 1.65f);
    Vector3 hand = heightAt(hull, 1.3f);
    column(heightAt(thread.origin, 0), heightAt(thread.origin, .44f), .82f, .54f, 7, C(b56b44));
    gem(heightAt(thread.origin, .39f), heightAt(thread.origin, 2.66f), .51f, color);
    for (int i = 0; i < 6; i++) {
        float a = t * 1.7f + PI * i / 3;
        Vector3 rim = Vector3Add(core, P(cosf(a), -.34f, sinf(a)));
        Vector3 point = Vector3Lerp(core, rim, .47f + .63f * charge);
        link3(heightAt(thread.origin, .48f), point, .125f, .047f, C(ffae55));
        ball(point, .109f, color);
    }
    if (distance > .5f) {
        starlight(core, hand, t, 31, color);
        Vector3 side = Vector3Normalize(Vector3CrossProduct(Vector3Subtract(hand, core), P(0,1,0)));
        for (int j = -1; j <= 1; j += 2) {
            Vector3 prior = core;
            for (int i = 1; i <= 24; i++) {
                float u = i / 24.f, a = 14 * u - 6 * t;
                float width = .32f * j * sinf(PI * u);
                Vector3 p = Vector3Add(Vector3Lerp(core, hand, u), Vector3Scale(side, width * cosf(a)));
                p.y += width * sinf(a);
                link3(prior, p, .039f, .039f, j > 0 ? SEA : C(f977ff));
                prior = p;
            }
        }
    }
    if (!thread.arc)
        return;
    float age = 1 - thread.arc / 23.f;
    Vector3 hit = heightAt(thread.impact, 2.49f);
    Color spectrum[] = {ROSE, SUN, MILK, SEA, C(669aff), C(c477ff)};
    for (int i = 0; i < 35; i++) {
        float a = i * 2.4f, speed = 2 + fraction(39 * i) * 4;
        Vector3 dir = P(cosf(a), fraction(i + 93) * 1.7f - .29f, sinf(a));
        Vector3 tip = Vector3Add(hit, Vector3Scale(dir, speed * age));
        tip.y -= 1.7f * age * age;
        link3(Vector3Lerp(hit, tip, .55f + .39f * age), tip, .086f * (1 - age), .012f,
              spectrum[i % 6]);
    }
}
