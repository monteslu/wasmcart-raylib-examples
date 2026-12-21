// The thorn binding around Alder can be broken with the friends' gifts.
static const Vector2 alder = {0, -3.2f};
static const char *gifts[] = {"PIP  /  SHELTER", "ASH  /  BREAK", "WISP  /  STAR", "FERN  /  DASH"};
static const char *introductions[] = {"PIP   I CAN KEEP YOU SAFE", "ASH   I CRACK THORN ARMOR",
                                      "WISP   MY STARS NEVER MISS", "FERN   RACE THROUGH THEM"};
static const char *farewells[] = {"PIP   ALDER KNOWS US AGAIN", "ASH   THE ROOTS LET GO",
                                  "WISP   HE REMEMBERS THE SKY", "FERN   RUN HOME WITH ME"};
typedef struct {
    Vector2 p, speed;
    int life;
} Barb;
static Barb shots[PACK];
static int captain, spell, cast, rest[4], ward, dash;
static Vector2 rush, castFrom, castTo;
static int binding, battle, roundAge, stagger, rootFlash, rescued;
static Vector2 mark;
static int maxBinding(void) { return 8 + difficulty * 3; }
static int cycleLength(void) { return binding * 2 <= maxBinding() ? 141 : 177; }
static bool armored(void) { return battle && !stagger && roundAge < 65; }
static const int recharge[] = {600, 210, 162, 118};
static void pactReset(void) {
    captain = spell = -1;
    ward = dash = cast = battle = roundAge = stagger = rootFlash = rescued = 0;
    binding = maxBinding();
    for (int i = 0; i < 4; i++)
        rest[i] = 0;
    for (int i = 0; i < PACK; i++)
        shots[i].life = 0;
}
static void strike(Thorn *w, int damage) {
    w->hp = fmaxf(0, w->hp - damage);
    w->hit = 41;
    w->windup = 0;
    if (!w->hp) {
        if (petals < 28) {
            petals = 35;
            shatter = w->p;
        }
        defeated++;
        score += 250;
        ping(8);
    }
}
static void cutRoots(int damage) {
    if (!binding || !battle || armored())
        return;
    binding = fmaxf(0, binding - damage);
    rootFlash = 12;
    ping(7);
    if (!binding) {
        score += 2500;
        rescued = 64;
        petals = 38;
        shatter = alder;
        tell(farewells[order[0]]);
        ping(11);
    }
}
static void invoke(void) {
    int id = order[captain];
    if (rest[id])
        return;
    castTo = den;
    castFrom = packTrail[id];
    if (id == 0) {
        ward = 168;
        healing = 42;
        hp = fminf(9, hp + 2);
        tell("PIP   STAY BY MY SIDE");
    } else if (id == 1) {
        if (battle && Vector2Distance(den, alder) < 10) {
            stagger = 113;
            cutRoots(3);
        }
        for (int i = 0; i < PACK; i++)
            if (wolves[i].hp && Vector2Distance(wolves[i].p, den) < 10)
                strike(&wolves[i], 3);
    } else if (id == 2) {
        float range = 21;
        int closest = -1;
        if (battle && binding && Vector2Distance(den, alder) < range) {
            range = Vector2Distance(den, alder);
            closest = PACK;
        }
        for (int i = 0; i < PACK; i++) {
            float d = Vector2Distance(wolves[i].p, den);
            if (wolves[i].hp && d < range) {
                range = d;
                closest = i;
            }
        }
        if (closest < 0) {
            tell("WISP   NO TARGET IN SIGHT");
            return;
        }
        if (closest == PACK) {
            if (armored()) {
                tell("WISP   WAIT FOR THE OPENING");
                return;
            }
            castTo = alder;
            cutRoots(3);
        } else {
            castTo = wolves[closest].p;
            strike(wolves + closest, 3);
        }
    } else {
        castFrom = den;
        dash = 14;
        rush = Vector2Scale(V(sinf(heading), -cosf(heading)), .59f);
    }
    spell = id;
    cast = 28;
    rest[id] = recharge[id];
    ping(8 + id);
}
static void pactStep(void) {
    for (int i = 0; i < 4; i++)
        if (rest[i])
            rest[i]--;
    if (ward)
        ward--;
    if (cast)
        cast--;
    if (dash)
        dash--;
    if (stagger)
        stagger--;
    if (rootFlash)
        rootFlash--;
    if (rescued)
        rescued--;
    if (!saved)
        return;
    if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V)) {
        captain = (captain + 1) % saved;
        ping(6);
    }
    if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C))
        invoke();
}
static bool hurt(void) {
    if (ward || dash || invul)
        return false;
    hp--;
    invul = 88;
    ping(0);
    if (!hp && feather) {
        feather = false;
        hp = 4;
        featherFlash = 85;
        invul = 150;
        tell("FIREBIRD   +4 HEARTS");
        ping(11);
        return false;
    }
    if (!hp) {
        finish("CAUGHT IN THORNS", false);
        return true;
    }
    return false;
}
// Thorncasters commit to their aim early. A bark can shatter a shot.
static bool barbStep(bool bark) {
    for (int i = 0; i < PACK; i++) {
        Barb *b = shots + i;
        if (!b->life)
            continue;
        b->p = Vector2Add(b->p, b->speed);
        b->life--;
        float d = Vector2Distance(b->p, den);
        if (bark && d < barkRadius()) {
            b->life = 0;
            score += 50;
            ping(7);
        } else if (d < .87f && height < .95f) {
            b->life = 0;
            if (hurt())
                return true;
        }
    }
    return false;
}
static float waveRange(void) { return (roundAge - 40) * .23f; }
static bool elderStep(bool bark) {
    float d = Vector2Distance(alder, den);
    if (saved < 4 || !binding)
        return false;
    if (!battle) {
        if (d > 13)
            return false;
        battle = 1;
        roundAge = 0;
        tell("FREE ALDER FROM THE THORNS");
        ping(1);
    }
    if (++roundAge >= cycleLength()) {
        roundAge = 0;
        battle++;
    }
    if (roundAge == 40)
        ping(2);
    if (roundAge == 78)
        mark = den;
    if (roundAge == 111)
        ping(1);
    if (bark && d < barkRadius())
        cutRoots(1);
    if (dash == 8 && d < 6)
        cutRoots(2);
    if (!binding || stagger)
        return false;
    bool spikes = roundAge >= 111 && roundAge < 124 && Vector2Distance(mark, den) < 2.45f;
    bool waveHit = roundAge >= 40 && roundAge < 106 && fabsf(waveRange() - d) < .54f;
    return ((spikes && height < 1.42f) || (waveHit && height < .96f)) && hurt();
}
