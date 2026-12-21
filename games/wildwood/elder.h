static void halo(Vector2 p, float r, float y, float width, Color c) {
    Vector3 prev = xyz(Vector2Add(p, V(r, 0)), y);
    for (int i = 1; i <= 36; i++) {
        float a = i * PI / 18;
        Vector3 next = P(p.x + cosf(a) * r, y, p.y + sinf(a) * r);
        rod(prev, next, width, width, 5, Fade(c, .54f));
        prev = next;
    }
}
// An ancient tree spirit caught under the rose briars. The boughs lower
// before a shock wave, then unfurl to expose the heartwood.
static void elder(float t) {
    if (!battle || (!binding && !rescued) || Vector2Distance(den, alder) > 37)
        return;
    float ease = binding ? 1 : rescued / 64.f;
    float crouch = armored() ? sinf(roundAge * PI / 65) : 0;
    float y = 2.79f + .12f * sinf(t * 3) - .67f * crouch - 2.1f * (1 - ease);
    Color timber = rootFlash ? C(bd654a) : C(49303b), leaf = binding ? C(84385f) : C(68db99);
    Color heart = Fade(!binding ? SEA : armored() ? ROSE : SUN, .54f);
    orient(alder, atan2f(alder.x - den.x, den.y - alder.y));
    rod(P(0, -.25f, 0), P(0, y, 0), 1.14f, .71f, 11, timber);
    for (int i = 0; i < 9; i++) {
        float a = i * 2.4f, q = 1.7f + 1.6f * rand01(72 + i);
        Vector3 root = P(q * cosf(a), 0, q * sinf(a));
        rod(P(0, 1.61f, 0), root, .32f, .026f, 7, timber);
        rod(Vector3Scale(root, .69f), Vector3Add(root, P(.12f, .51f, 0)), .18f, .007f, 6, leaf);
        float z = -.91f + .56f * sinf(i * 2.83f + t * .7f);
        rod(P(cosf(a) * .71f, y * .54f, z * .46f),
            P(.63f * cosf(a), y + 1.3f + rand01(i) * .75f, z), .24f, .018f, 7, timber);
    }
    stone(P(0, y, 0), .94f, timber);
    for (int j = -1; j <= 1; j += 2) {
        Vector3 elbow = P(j * 1.9f, y - .71f + .22f * cosf(t * 2 + j), .45f);
        Vector3 palm =
            P(j * (2.77f - .62f * crouch), y + .25f + .26f * sinf(t * 3 + j) - 1.6f * crouch, .97f);
        rod(P(0, y - .32f, 0), elbow, .43f, .275f, 9, timber);
        rod(elbow, palm, .32f, .2f, 8, timber);
        for (int k = 0; k < 3; k++) {
            Vector3 claw = Vector3Add(palm, P(j * (k - .71f) * .41f, .79f - .24f * k, .23f * k));
            rod(palm, claw, .14f, .03f, 6, leaf);
        }
        stone(Vector3Add(palm, P(0, .22f, .17f)), .17f, heart);
        Vector3 branch = P(.87f * j, y + .83f, .06f);
        for (int k = 0; k < 5; k++) {
            Vector3 tip = Vector3Add(
                branch, P(j * (.65f - .09f * k), .28f + .17f * sinf(k + j), .21f * cosf(k + t)));
            rod(branch, tip, .24f - k * .037f, .18f - k * .037f, 7, timber);
            Vector3 fork = Vector3Add(branch, P(-j * .18f, .81f + .31f * rand01(k + 9 * j), .17f));
            rod(branch, fork, .13f, .026f, 7, timber);
            for (int f = 0; f < 3; f++) {
                Vector3 end = Vector3Add(
                    fork, P((f - 1) * .47f, .41f + .19f * cosf(f + t * 3 + k), .24f * sinf(t + k)));
                rod(fork, end, .19f, .012f, 7,
                    f == 0 ? leaf : ColorLerp(leaf, SUN, rand01(f * 45 + k * 719 + j) * .74f));
            }
            branch = tip;
        }
        rod(P(.13f * j, y - .04f, .87f), P(.62f * j, y + .16f, .71f), .095f, .039f, 7, heart);
        rod(P(.06f * j, y + .13f, .91f), P(.93f * j, y + .53f, .72f), .19f, .05f, 7, leaf);
        for (int i = 0; i < 4; i++)
            rod(P(.19f * j * i, y - .25f, .86f - .04f * i),
                P(.13f * j * i, y - 1.41f + .13f * i, 1.02f), .15f, .024f, 6, timber);
    }
    stone(P(0, y - 1.08f, 1.02f), .32f + .045f * sinf(t * 9), heart);
    if (armored())
        for (int j = -1; j <= 1; j += 2)
            rod(P(j * .75f, .19f, 1.25f), P(-j * .81f, y + .49f, 1.39f), .18f, .046f, 7, leaf);
    posing = false;
    if (!binding || stagger)
        return;
    if (roundAge >= 40 && roundAge < 106) {
        halo(alder, waveRange(), .25f, .106f, ROSE);
        for (int k = 0; k < 32; k++) {
            float a = k * 2.4f + t * .37f;
            Vector3 x =
                Vector3Add(xyz(alder, .18f), P(cosf(a) * waveRange(), 0, sinf(a) * waveRange()));
            rod(x, Vector3Add(x, P(.2f, .28f + .34f * rand01(32 * k), -.2f)), .105f, .012f, 5,
                ROSE);
        }
    }
    if (roundAge >= 78 && roundAge < 124) {
        halo(mark, 2.45f, .12f, .082f, ROSE);
        float h = roundAge >= 111 ? 1.47f : .19f;
        for (int k = 0; k < 23; k++) {
            float a = k * 2.4f, r = .44f * sqrtf(k);
            Vector3 x = Vector3Add(xyz(mark, 0), P(r * cosf(a), 0, r * sinf(a)));
            rod(x, Vector3Add(x, P(.21f, h * (1 + .27f * rand01(k)), .18f)), .18f, .01f, 6, ROSE);
        }
    }
}
static void giftEffects(float t) {
    if (handoff) {
        float q = 1 - handoff / 19.f;
        for (int j = 0; j < 25; j++) {
            float a = 2.4f * j + 4 * q, r = (.5f + rand01(j + 71)) * q;
            Vector3 v = Vector3Add(xyz(den, height + .12f + q * (1 + rand01(j + 21))),
                                   P(r * cosf(a), 0, r * sinf(a)));
            rod(v, Vector3Add(v, P(-.24f * sinf(a), .135f, .24f * cosf(a))),
                .09f * (1 - q), 0, 5, Fade(j % 3 ? SUN : MILK, .54f));
        }
    }
    if (slam) {
        float q = 1 - slam / 23.f;
        halo(landing, .3f + 4.7f * q, .17f, .117f * (1 - q), SUN);
        for (int i = 0; i < 32; i++) {
            float a = 2.4f * i, r = (.7f + 4 * rand01(i + 73)) * q;
            stone(Vector3Add(xyz(landing, sinf(q * PI) * rand01(i + 51)),
                             P(r * cosf(a), 0, r * sinf(a))), .19f * (1 - q), C(805044));
        }
    }
    for (int i = 0; i < PACK; i++)
        if (shots[i].life) {
            Barb b = shots[i];
            for (int j = 0; j < 5; j++)
                stone(xyz(Vector2Subtract(b.p, Vector2Scale(b.speed, j)), .74f), .236f - .036f * j,
                      Fade(j ? ROSE : SUN, .54f));
        }
    if (ward) {
        halo(den, 1.22f, height + .61f, .034f, SEA);
        for (int i = 0; i < 12; i++) {
            float a = t * 4 + i * PI / 6;
            stone(Vector3Add(xyz(den, height + .9f + .57f * sinf(a * 2)), P(cosf(a), 0, sinf(a))),
                  .073f, Fade(SEA, .54f));
        }
    }
    if (!cast)
        return;
    float q = 1 - cast / 28.f;
    if (spell == 1)
        halo(castTo, 10 * q, .31f, .136f * (1 - q), SUN);
    if (spell == 3)
        castTo = den;
    for (int i = 0; i < 23; i++) {
        float f = (i + 1) / 23.f;
        float y = .77f + (.55f + 1.83f * (spell == 2)) * sinf(f * PI) + .16f * sinf(i + t * 17);
        stone(xyz(Vector2Lerp(castFrom, castTo, f), y), (.12f + .095f * f) * (1 - q),
              Fade(i % 3 ? SEA : MILK, .54f));
    }
}
static void giftsHUD(void) {
    if (saved && !arrival) {
        int id = order[captain];
        static const char *traits[] = {"Double jump", "Dive slam", "Glide", "Ram"};
        pill(17, 280, 184, 33, Fade(INK, .87f));
        if (leader < 0)
            text("Hold L1 / F to lead", 109, 289, 14, SEA);
        else {
            if (leader != 3)
                wcGlyph(WC_SOUTH, 36, 296, 21, "");
            text(traits[leader], 116, 289, 15, SUN);
        }
        pill(17, 318, 184, 62, Fade(INK, .87f));
        wcGlyph(WC_WEST, 36, 336, 22, "");
        text(gifts[id], 120, 329, 14, rest[id] ? C(aab0b9) : MILK);
        DrawRectangle(30, 350, 158 * (1 - rest[id] / (float)recharge[id]), 3, ward ? MILK : SEA);
        if (saved > 1) {
            wcGlyph(WC_NORTH, 36, 366, 19, "");
            text("Switch friend", 116, 359, 14, SUN);
        } else
            text("Call friend", 109, 359, 14, SEA);
    }
    if (!battle || !binding)
        return;
    pill(274, 14, 252, 48, Fade(INK, .88f));
    const char *hint = stagger                            ? "ARMOR SHATTERED"
                       : roundAge < 40                    ? "ALDER   /   GET READY"
                       : roundAge < 65                    ? "LEAP THE RING"
                       : roundAge >= 78 && roundAge < 124 ? "DODGE THE THORNS"
                                                          : "BARK NOW";
    text(hint, 400, 22, 16, armored() ? ROSE : SUN);
    DrawRectangle(289, 46, 222 * binding / maxBinding(), 6, armored() ? ROSE : SEA);
}
