#pragma once
// Independent of the courier contract. Raiding a cache attracts security,
// taking the loot summons patrols. The escape has no countdown.
typedef struct {
    Vector2 pos, aim;
    int hp, charge, burst;
    float y;
} Sentry;
static Sentry guards[5];
static int raid, wanted, cash, armor, reload, clips, cooldown, hurt, unseen, aimAt, impact;
static Vector3 endpoint;
// The induction glove has a brief catch window. Once it discharges, later
// attacks still need to be dodged, even if several beams are converging.
enum { CATCH_TICKS = 15, GLOVE_RECOVERY = 108 };
static int gloveWait, arcLife, arcGuard;
static bool gloveAvailable(void) { return walking && !job && !onWire(); }
static bool returnCharge(Sentry *g, int i) {
    if (!gloveAvailable() || gloveWait <= GLOVE_RECOVERY - CATCH_TICKS || arcLife)
        return false;
    arcLife = 25;
    arcGuard = i;
    gloveWait = 46;
    g->hp = g->hp > 4 ? g->hp - 4 : 0;
    if (!g->hp) {
        g->burst = 33;
        score += 150;
    }
    score += 125;
    ping(11);
    return true;
}
static Vector2 vaults[] = {{188.7f, 111}, {-32, 96}, {96, -96}, {192, 141}};

static int rankAt(int i) { return i + 2; }
static int squad(void) { return job ? job : wanted; }
static bool sight(Vector2 a, Vector2 b) {
    int steps = 1 + (int)(Vector2Distance(a, b) / 3);
    for (int i = 1; i < steps; i++)
        if (blocked(Vector2Lerp(a, b, (float)i / steps)))
            return false;
    return true;
}
// The patrol helicopter sweeps the street where the robbery happened.
// It cannot see through facades or follow a car around a blind corner.
static Vector2 aircraft, spot;

static bool illuminated;
static int airTicks;
static void flySearch(void) {
    illuminated = false;
    if (wanted < 2 || raid < 0)
        return;
    float t = airTicks++ / 60.f;
    Vector2 center = vaults[raid];
    aircraft = V(center.x + 6 * sinf(t * .69f), center.y - 24 + 13 * sinf(t * .39f));
    spot = V(center.x + 10 * sinf(t * 1.4f), center.y + 17 * cosf(t * .83f));
    illuminated = Vector2Distance(driver, spot) < 4.1f && sight(aircraft, driver);
}

// A report fixes the search origin. Only a new sighting can move it.
static Vector2 lastSeen;
enum { WATCH_RANGE = 38 };
static int escapeTime(void) { return (banked & 4) ? 270 : 360; }
static void alertCops(int n) {
    lastSeen = driver;
    while (wanted < n) {
        Vector2 p = crossing(driver);
        // Search outward when a waterfront cuts off the nearest exits.
        for (int i = 0; i < 12; i++) {
            Vector2 a =
                Vector2Add(p, Vector2Scale(facing((i + wanted + 1) * PI * .5f), 64 * (1 + i / 4)));
            bool free = !blocked(a) && Vector2Distance(driver, a) > 44;
            for (int j = 0; j < wanted; j++)
                free &= Vector2Distance(a, patrol[j]) > 12;
            if (free) {
                patrol[wanted] = a;
                break;
            }
        }
        policeYaw[wanted++] = 0;
    }
    unseen = 0;
}
static void newStreet(void) {
    gloveWait = arcLife = arcGuard = 0;
    airTicks = 0;
    illuminated = false;
    walking = mode != TITLE;
    if (walking && districtStart && districtStart < 3)
        driver = Vector2Add(vaults[districtStart], V(3.3f, 17));
    parked = driver;
    if (walking)
        driver.x -= 3.3f;
    parkedYaw = stride = jumpY = lift = pitchView = 0;
    armor = difficulty == EASY ? 8 : difficulty == EXPERT ? 4 : 6;
    if (banked & 1)
        armor++;
    clips = 10;
    raid = aimAt = -1;
    wanted = cash = reload = cooldown = hurt = unseen = impact = 0;
    taken = ride = 0;
    for (int i = 0; i < 5; i++)
        guards[i] = (Sentry){0};
}
static int closestVault(void) {
    int k = 0;
    for (int i = 1; i < 3; i++)
        if (Vector2Distance(driver, vaults[i]) < Vector2Distance(driver, vaults[k]))
            k = i;
    return k;
}
static void beginRaid(int k) {
    raid = k;
    for (int i = 0; i < rankAt(k); i++) {
        guards[i] = (Sentry){.hp = 6 + k, .charge = 54 + 37 * i, .pos = vaults[k], .y = 2};
    }
}
static int remaining(void) {
    int n = 0;
    for (int i = 0; i < 5; i++)
        n += guards[i].hp > 0;
    return n;
}
static void streetStep(void) {
    if (gloveWait)
        gloveWait--;
    if (arcLife)
        arcLife--;
    if (gloveAvailable() && !gloveWait && pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C)) {
        gloveWait = GLOVE_RECOVERY;
        ping(8);
    }
    if (hurt)
        hurt--;
    if (impact)
        impact--;
    if (cooldown)
        cooldown--;
    if (reload && !--reload)
        clips = 10;
    aimAt = -1;
    if (job)
        return;
    bool trigger = walking && (down(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_V) ||
                               down(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F));
    int k = closestVault();
    Vector2 toward = Vector2Subtract(vaults[k], driver);
    if (districtStart != 3 && raid < 0 && !cash && trigger && Vector2Length(toward) < 30 &&
        sight(driver, vaults[k]) &&
        (Vector2Length(toward) < 3 ||
         Vector2DotProduct(Vector2Normalize(toward), facing(heading)) > .62f))
        beginRaid(k);
    float best = .46f;
    Vector2 dir = facing(heading);
    for (int i = 0; i < 5; i++) {
        Sentry *g = guards + i;
        if (g->burst)
            g->burst--;
        if (!g->hp)
            continue;
        float a = elapsed * (.89f + .12f * i) + i * 2.4f;
        Vector2 p = Vector2Add(vaults[raid], V(3.2f * cosf(a), 5.f + 3.1f * sinf(a)));
        g->pos = p;
        g->y = 2.2f + .72f * sinf(a * 2.11f) + i * .24f;
        Vector2 d = Vector2Subtract(p, driver);
        float length = Vector2Length(d);
        if (length > 36 || !sight(driver, p))
            continue;
        float off = hypotf(arc(atan2f(d.x, -d.y) - heading),
                           .56f * (atan2f(g->y - 1.62f - jumpY, length) - pitchView));
        if (off < best) {
            aimAt = i;
            best = off;
        }
        if (--g->charge == 35)
            g->aim = driver;
        if (g->charge <= 0) {
            if (!hurt && Vector2Distance(driver, g->aim) < 2.4f && jumpY < .74f &&
                !returnCharge(g, i)) {
                hurt = 32;
                armor--;
                ping(0);
                if (!armor) {
                    finish("FLATLINED", false);
                    return;
                }
            }
            g->charge = difficulty == EASY ? 169 : 119 - raid * 9;
        }
    }
    if (trigger && !reload && !cooldown) {
        cooldown = 10;
        if (!--clips)
            reload = (banked & 2) ? 33 : 58;
        ping(3);
        endpoint =
            P(driver.x + dir.x * 28, 1.62f + jumpY + tanf(pitchView) * 28, driver.y + dir.y * 28);
        if (aimAt >= 0) {
            Sentry *g = guards + aimAt;
            endpoint = P(g->pos.x, g->y, g->pos.y);
            impact = 7;
            if (!--g->hp) {
                g->burst = 33;
                score += 150;
                ping(0);
            }
        }
    }
    if (raid >= 0 && !cash && !remaining() && walking &&
        Vector2Distance(driver, vaults[raid]) < 3.4f) {
        cash = payouts[raid];
        target = V(128, 128);
        alertCops(raid == 3 ? 2 : 2 + raid);
        ping(11);
    }
    if (wanted) {
        pursuit();
        if (mode == END)
            return;
        flySearch();
        bool seen = illuminated;
        for (int i = 0; i < wanted; i++)
            if (Vector2Distance(driver, patrol[i]) < WATCH_RANGE && sight(driver, patrol[i]))
                seen = true;
        unseen = seen ? 0 : unseen + 1;
        if (seen)
            lastSeen = driver;
        if (unseen >= escapeTime()) {
            wanted = 0;
            danger = heat = 0;
            score += 500;
            ping(6);
        }
    }
    if (cash && !wanted && Vector2Distance(driver, target) < 9) {
        score += cash;
        banked |= 1 << raid;
        SaveFileData("vaults", &banked, sizeof banked);
        streetWin(raid == 3           ? "BLACK BOX SECURED"
               : (banked & 7) == 7 ? "ISLAND CLAIMED"
                                   : "MONEY BANKED",
               cash);
    }
}
