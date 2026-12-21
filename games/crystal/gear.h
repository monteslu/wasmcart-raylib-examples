// Physical projectiles retain the mode and direction they were launched with.
enum { SONAR, HARPOON, SAWS, HARPOONS = 8, ECHO = 5, SHELL = 6 };
typedef struct {
    Vector2 p, v;
    int life, hitMask;
} Spear;
static Spear quiver[HARPOONS];
static const char *armory[] = {"PULSE", "HARPOON", "TWIN SAWS"};
static int weapon, charm, rankKills, cooldown, orbitTime, hitTimer[PACK + 3], opened, flower,
    gateMask, gateTime;
static float bladeAngle;
static bool has(int id) { return (treasures & (1 << id)) != 0; }
static bool sawsUnlocked(void) { return rankKills >= 4 || harvest >= 2; }
static bool resonant(void) { return charm == ECHO; }
static bool armored(void) { return charm == SHELL; }
static int rank(void) { return rankKills >= 8 ? 3 : rankKills >= 4 ? 2 : 1; }
static void clearGear(void) {
    weapon = charm = rankKills = cooldown = orbitTime = opened = flower = gateMask = gateTime = 0;
    bladeAngle = 0;
    for (int i = 0; i < HARPOONS; i++)
        quiver[i] = (Spear){0};
    for (int i = 0; i < PACK + 3; i++)
        hitTimer[i] = 0;
}
static Vector2 keySpot(int r, int j) {
    switch (r) {
    case 1:
        return Vector2Add(lake[1], V(-5, -2.7f));
    case 2:
        return Vector2Add(lake[2], V(4.7f, 2.9f));
    case 3:
        return Vector2Add(lake[3], (Vector2[]){{4.5f, -3.6f}, {-4, -3.8f}, {0, 5.4f}}[j]);
    default:
        return Vector2Add(lake[4], V(j ? 4.4f : -4.4f, 0));
    }
}
static bool unsealed(int r) { return r >= 5 || (opened & (1 << r)); }
static void announce(const char *s);
static void explosion(Vector2 p);
static void unseal(int r) {
    opened |= 1 << r;
    score += 450;
    ping(10);
    announce("SEAL BROKEN   +450");
    explosion(lake[r]);
}
static void puzzle(bool fired) {
    if (gateTime && !--gateTime)
        gateMask = 0;
    if (room == 0 || room >= 5 || unsealed(room))
        return;
    for (int j = 0; j < (room == 3 ? 3 : room == 4 ? 2 : 1); j++) {
        float d = Vector2Distance(hull, keySpot(room, j));
        if (room == 3) {
            if (d < 1.65f && j == flower) {
                score += 125;
                ping(6 + flower);
                if (++flower == 3)
                    unseal(3);
                else
                    announce(flower == 1 ? "FIRST BLOOM   +125" : "SECOND BLOOM   +125");
                return;
            }
        } else if (room == 4) {
            if (d < 1.78f && turbo && !(gateMask & (1 << j))) {
                gateMask |= 1 << j;
                gateTime = 216;
                ping(7);
                if (gateMask == 3) {
                    gateTime = 0;
                    unseal(4);
                } else
                    announce("THE FORGE STIRS");
                return;
            }
        } else if (room == 1 && has(ECHO) && d < 3.3f && fired && weapon == SONAR)
            unseal(1);
        else if (room == 2 && has(SHELL) && d < 1.86f && turbo)
            unseal(2);
    }
}
static const char *hint(void) {
    if (fight)
        return "STRIKE THE GOLD HEAD";
    if (room > 0 && room < 7 && !has(room)) {
        if (room >= 5)
            return "ATTACK BY THE SHRINE";
        if (unsealed(room))
            return "ATTACK BY THE PEARL";
        if (room == 1)
            return !has(ECHO)        ? "FIND THE WEST SHRINE"
                   : weapon == SONAR ? "PULSE THE BLUE BELL"
                                     : "EQUIP PULSE AT BELL";
        if (room == 2)
            return has(SHELL) ? "DASH INTO THE LOCK" : "FIND THE EAST SHRINE";
        if (room == 3)
            return flower == 0   ? "TOUCH ONE GEM"
                   : flower == 1 ? "TOUCH TWO GEMS"
                                 : "TOUCH THREE GEMS";
        return gateTime ? "DASH THE OTHER RING" : "DASH BOTH FIRE RINGS";
    }
    if (unlocked())
        return "ENTER THE NORTH VAULT";
    if (!powered())
        return "POWER TWO PEARLS";
    if (room != 0)
        return "RETURN TO STARWELL";
    return nearbyVane() >= 0 ? "R / F   TURN PRISM" : "FOLLOW THE LIGHT";
}
static Vector2 sawPos(int i) {
    float a = bladeAngle + i * PI;
    return Vector2Add(hull, V(2.8f * cosf(a), 2.8f * sinf(a)));
}
static void launchSpear(void) {
    Vector2 aim = dashDir;
    // Aim assist only bends toward foes inside the forward cone.
    float best = .72f;
    for (int i = 0; i < PACK + 3; i++) {
        if (i < PACK ? !creatures[i].life : (!fight || !heads[i - PACK]))
            continue;
        Vector2 pos = i < PACK ? creatures[i].p : headPos(i - PACK);
        Vector2 delta = Vector2Subtract(pos, hull);
        float d = Vector2Length(delta);
        if (d > 17)
            continue;
        float weight = Vector2DotProduct(dashDir, Vector2Normalize(delta));
        if (weight > best) {
            best = weight;
            aim = Vector2Normalize(delta);
        }
    }
    for (int i = 0; i < HARPOONS; i++)
        if (!quiver[i].life) {
            quiver[i] = (Spear){hull, Vector2Scale(aim, .64f), 28, 0};
            break;
        }
}
static int weaponDelay(void) { return (int[]){36, 20, 62}[weapon] - (rank() - 1) * 3; }
static void animateGear(void) {
    if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_E)) {
        weapon = (weapon + 1) % (sawsUnlocked() ? 3 : 2);

        ping(6);
    }
    if (pressed(GAMEPAD_BUTTON_RIGHT_FACE_UP, KEY_Q) && has(ECHO) && has(SHELL)) {
        charm = armored() ? ECHO : SHELL;
        announce(armored() ? "DASH TO RAM FOES" : "PULSE REACH EXTENDED");
        ping(9);
    }
    if (cooldown)
        cooldown--;
    if (orbitTime) {
        orbitTime--;
        bladeAngle += .233f;
    }
    for (int j = 0; j < PACK + 3; j++)
        if (hitTimer[j])
            hitTimer[j]--;
    for (int j = 0; j < HARPOONS; j++) {
        Spear *s = quiver + j;
        if (!s->life)
            continue;
        s->p = Vector2Add(s->p, s->v);
        s->life--;
        if (coast(s->p, unlocked()) > 0)
            s->life = 0;
    }
}
static bool bladesAt(Vector2 p) {
    return orbitTime &&
           (Vector2Distance(sawPos(0), p) < 1.41f || Vector2Distance(sawPos(1), p) < 1.41f);
}
static int strike(int index, Vector2 p, bool blast) {
    float d = Vector2Distance(hull, p);
    if (blast && d <= range())
        return 1;
    for (int i = 0; i < HARPOONS; i++) {
        Spear *s = quiver + i;
        if (s->life && !(s->hitMask & (1 << index)) && Vector2Distance(s->p, p) < 1.12f) {
            s->hitMask |= 1 << index;
            return index < PACK ? 2 : 1;
        }
    }
    if (!hitTimer[index] && ((armored() && turbo && d < 2.18f) || bladesAt(p))) {
        hitTimer[index] = 21;
        return 1;
    }
    return 0;
}
