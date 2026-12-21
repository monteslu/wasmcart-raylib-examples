#pragma once
// Build the sidearm in camera space so the slide, muzzle and gloves share
// the scene's wet metal shading. The reticle follows the actual shot.
static Vector3 handOrigin, handX, handY, handZ;
static Vector3 weaponPoint(float x, float y, float z) {
    return Vector3Add(handOrigin,
                      Vector3Add(Vector3Scale(handX, x),
                                 Vector3Add(Vector3Scale(handY, y), Vector3Scale(handZ, z))));
}
static void casing(float x, float y, float z, float w, float h, float d, Color c) {
    Vector3 a[8];
    for (int i = 0; i < 8; i++)
        a[i] = weaponPoint(x + (i & 1 ? w : -w), y + (i & 2 ? h : -h), z + (i & 4 ? d : -d));
    for (int i = 0; i < 3; i++) {
        int u = 1 << i, v = 1 << ((i + 1) % 3);
        for (int b = 0; b <= 7; b += 7)
            quad(a[b], a[b ^ u], a[b ^ u ^ v], a[b ^ v], c);
    }
}
#include "induction.h"
#include "wing.h"
// Jointed glove and cuff in sidearm space. Fingers wrap from the palm on
// the right to the front of the grip, with the thumb crossing the near side.
static void triggerHand(Color leather, Color plate, Color seam) {
    Color cloth = finishCoat(C(253455), 249);
    Vector3 cuff = weaponPoint(.022, -.123, -.071);
    Vector3 elbow = weaponPoint(.126, -.201, -.247);
    DrawCylinderEx(elbow, cuff, .092, .048, 16, cloth);
    for (int j = 0; j < 3; j++) {
        float t = .59f + j * .114f;
        DrawCylinderEx(Vector3Lerp(elbow, cuff, t), Vector3Lerp(elbow, cuff, t + .083f),
                       .072f - j * .005f, .068f - j * .005f, j == 1 ? 16 : 12,
                       j == 1 ? seam : leather);
    }
    DrawCylinderEx(cuff, weaponPoint(.025, -.068, -.018), .048f, .039f, 14, leather);
    DrawCylinderEx(weaponPoint(.032, -.111, -.012), weaponPoint(.029, -.057, -.007), .041f, .034f,
                   12, cloth);
    DrawSphereEx(weaponPoint(.024, -.073, -.021), .036f, 10, 16, leather);
    for (int i = 0; i < 4; i++) {
        float y = -.047f - i * .019f, z = i == 0 ? .057f : .034f - .003f * i;
        Vector3 root = weaponPoint(.043f, y - .006f, -.014f);
        Vector3 joint = weaponPoint(.044f, y, z - .012f);
        Vector3 knuckle = weaponPoint(.014f, y, z + .007f);
        Vector3 tip = weaponPoint(-.024f, y - .006f, z - .002f);
        DrawCylinderEx(root, joint, .014, .013, 9, leather);
        DrawCylinderEx(joint, knuckle, .014, .011, 9, plate);
        DrawCylinderEx(knuckle, tip, .011, .009, 9, cloth);
        DrawSphereEx(knuckle, .012, 6, 10, leather);
        DrawSphereEx(tip, .0095, 6, 9, cloth);
    }
    Vector3 heel = weaponPoint(.013, -.093, -.042);
    Vector3 base = weaponPoint(-.023, -.071, -.041);
    Vector3 knuckle = weaponPoint(-.041, -.054, -.015);
    Vector3 tip = weaponPoint(-.038, -.045, .016);
    DrawCylinderEx(heel, base, .028f, .021f, 12, cloth);
    DrawCylinderEx(base, knuckle, .022f, .015f, 12, leather);
    DrawSphereEx(base, .021f, 10, 13, cloth);
    DrawSphereEx(knuckle, .016f, 9, 11, plate);
    DrawCylinderEx(knuckle, tip, .016f, .012f, 10, cloth);
    DrawSphereEx(tip, .012f, 8, 11, leather);
    DrawCylinderEx(weaponPoint(-.034, -.065, -.056), weaponPoint(-.05, -.053, -.027), .005, .004, 8,
                   plate);
    DrawCylinderEx(weaponPoint(-.009, -.081, -.06), weaponPoint(-.024, -.075, -.057), .002, .002, 7,
                   seam);
    DrawCylinderEx(weaponPoint(.008, -.106, -.099), weaponPoint(.043, -.11, -.088), .005f, .005f, 8,
                   plate);
}
static void pulseChamber(float back, Color rim, Color frame) {
    // A glass capacitor along the left of the receiver. Bands fill as the
    // magazine seats, then the charge follows the conducting rail.
    float z = .013f + back;
    Color charge = capacitor.life || capacitor.primed ? lit(C(6cfcff)) : lit(C(ff6935));
    casing(-.03, .001, z + .026, .008, .015, .055, frame);
    DrawCylinderEx(weaponPoint(-.038, 0, z - .032), weaponPoint(-.038, 0, z + .082), .012, .012, 12,
                   frame);
    DrawCylinderEx(weaponPoint(-.04, 0, z - .026), weaponPoint(-.04, 0, z + .075), .009, .009, 12,
                   charge);
    for (int i = 0; i < 5; i++) {
        float u = z + i * .024f - .024f;
        DrawCylinderEx(weaponPoint(-.039f, 0, u), weaponPoint(-.039f, 0, u + .007f), .013, .013, 10,
                       rim);
    }
    casing(-.045f, .011, z + .025, .002f, .002, .055, rim);
    casing(-.045f, -.011, z + .025, .002f, .002, .055, rim);
    for (int i = 0; i < 2; i++) {
        float u = z - .031 + i * .108f;
        DrawCylinderEx(weaponPoint(-.038, 0, u), weaponPoint(-.038, 0, u + .009), .016, .016, 12,
                       frame);
    }
    if (capacitor.primed || capacitor.life)
        lamp(weaponPoint(-.036, .012, z + .081), weaponPoint(-.026, .013, z + .141), .0024, SEA);
}
static void sidearm(Camera3D cam, float t) {
    Vector3 forward = Vector3Normalize(Vector3Subtract(cam.target, cam.position));
    Vector3 across = Vector3Normalize(Vector3CrossProduct(forward, cam.up));
    Vector3 up = Vector3CrossProduct(across, forward);
    float kick = fmaxf(0, cooldown - 3) / 7.f;
    float swap = sinf(reload * PI / reloadTicks());
    gauntlet(cam, t, swap);
    handOrigin = Vector3Add(
        cam.position,
        Vector3Add(Vector3Scale(forward, .39f - .044f * kick),
                   Vector3Add(Vector3Scale(across, .163f + .012f * sinf(stride)),
                              Vector3Scale(up, -.118f + swap * .082f + .007f * cosf(stride * 2) +
                                                   .004f * sinf(t * 3)))));
    handZ = Vector3Normalize(
        Vector3Add(forward, Vector3Add(Vector3Scale(across, -.19f - .72f * swap),
                                       Vector3Scale(up, .083f + .35f * kick + .65f * swap))));
    handX = Vector3Normalize(Vector3CrossProduct(handZ, up));
    handY = Vector3CrossProduct(handX, handZ);
    float cant = .39f * swap;
    Vector3 xAxis = handX;
    handX = Vector3Add(Vector3Scale(xAxis, cosf(cant)), Vector3Scale(handY, sinf(cant)));
    handY = Vector3CrossProduct(handX, handZ);
    Color steel = finishCoat(C(3e5374), 254), rubber = finishCoat(C(141a2b), 251),
          trim = finishCoat(C(d38039), 254);
    triggerHand(rubber, steel, trim);
    casing(0, -.05f, 0, .024, .064, .023, rubber);
    casing(0, -.026f, .064f, .027, .014, .114, rubber);
    casing(0, .002f, .064f - .033f * kick, .025, .019, .116, steel);
    casing(0, .024f, .04f, .019, .003, .094, rubber);
    casing(0, .005f, -.052f - .033f * kick, .019, .011, .002, C(111a25));
    for (int i = -1; i <= 1; i += 2) {
        casing(.016f * i, .03f, -.035f, .006, .009, .014, rubber);
        casing(.016f * i, .034f, -.05f, .003, .002, .001, lit(SEA));
        casing(.026f * i, -.007f, .076f, .001, .002, .09f, trim);
        for (int j = 0; j < 7; j++)
            casing(i * .025f, .004f, j * .007f - .038f - .033f * kick, .002, .008, .001, rubber);
    }
    casing(0, .031f, .16f, .003, .004, .009, lit(SUN));
    for (int i = 0; i < 10; i++)
        casing(.0031f * (i - 4.5f), .004f, -.055f - .033f * kick, .001, .004, .001,
               i < clips ? lit(SEA) : rubber);
    // Split slide shroud, ejector, three raised lands and a copper breech.
    float back = -.033f * kick;
    pulseChamber(back,trim,rubber);
    for (int side = -1; side <= 1; side += 2) {
        float x = side * .026f;
        quad(weaponPoint(x, .018f, back - .046), weaponPoint(x * .63, .028, back - .043),
             weaponPoint(x * .63, .028, back + .138), weaponPoint(x, .018, back + .145), C(788397));
        casing(x, .007f, .117 + back, .004, .012, .04, steel);
        casing(x, .019f, .119 + back, .003, .001, .031, trim);
        for (int j = 0; j < 3; j++)
            casing(x * 1.14, .006, .1 + back + j * .016, .002, .008, .004, rubber);
    }
    casing(0, .028, .031 + back, .014, .002, .043, C(131c2c));
    casing(0, .03, .034 + back, .01, .002, .025, trim);
    casing(0, .033, .042 + back, .008, .001, .014, C(512f23));
    for (int j = 0; j < 3; j++)
        casing(0, .03, .079 + back + .012 * j, .016, .003, .003, C(435777));
    if (cooldown) {
        float f = (10 - cooldown) / 10.f;
        Vector3 shell = weaponPoint(.026 + .2 * f, .04 + .182 * f - .18 * f * f, .02 - .24 * f);
        DrawCylinderEx(shell, Vector3Add(shell, P(.012 * cosf(19 * f), .019 * sinf(20 * f), .015)),
                       .006, .005, 9, trim);
    }
    Vector3 muzzle = weaponPoint(0, 0, .194f);
    DrawCylinderEx(weaponPoint(0, 0, .131f), muzzle, .015, .021, 10, rubber);
    if (cooldown >= 7) {
        lamp(muzzle, endpoint, .009f, SUN);
        float power = (cooldown - 6) * .25f;
        DrawCylinderEx(muzzle, weaponPoint(0, 0, .23 + .105 * power), .026, .002, 9, lit(MILK));
        for (int i = 0; i < 12; i++) {
            float a = i * 2.4f + t * 7,
                  d = (.04f + .077f * seed(i + clips * 13)) * (1.3f - power * .55f);
            Vector3 v = weaponPoint(d * cosf(a), d * sinf(a), .23f + .17f * seed(i));
            DrawCylinderEx(Vector3Lerp(muzzle, v, 1 - power), v, .009 * power, .0005, 5,
                           lit(i % 3 ? C(ff742a) : SUN));
        }
    }
}
static void drawVaults(float t, Camera3D cam, bool mirror) {
    if (!cash)
        for (int k = districtStart == 3 ? 3 : 0; k < (districtStart == 3 ? (raid == 3 ? 4 : 3) : 3);
             k++) {
            Vector2 v = vaults[k];
            if (Vector2Distance(v, driver) > 76)
                continue;
            float x = v.x, z = v.y;
            DrawCube(P(x, .66f, z), 2.38, 1.32, 1.3, C(162b41));
            DrawCube(P(x, 1.4f, z), 2.48, .17, 1.38, C(475476));
            for (int i = -1; i <= 1; i += 2) {
                DrawCube(P(x + .81f * i, .75f, z), .19, 1.41, 1.42, C(ba6240));
                DrawCube(P(x, .68f, z + .67f * i), 1.28, .55, .07, C(06091a));
                for (int j = -1; j <= 1; j += 2)
                    lamp(P(x - .55f, .68f + .19f * j, z + .72f * i),
                         P(x + .55f, .68f + .19f * j, z + .72f * i), .025f,
                         raid == k && !remaining() ? SEA : ROSE);
            }
            DrawCube(P(x, 1.68f + .07f * sinf(t * 4), z), .82, .23, .52, C(bf802a));
            for (int j = -1; j <= 1; j += 2)
                DrawCube(P(x + .26f * j, 1.68f + .07f * sinf(t * 4), z), .06, .27, .54, lit(SUN));
        }
    for (int i = 0; i < 5; i++) {
        Sentry g = guards[i];
        Vector3 p = P(g.pos.x, g.y, g.pos.y);
        if (g.burst) {
            float f = 1 - g.burst / 33.f;
            for (int j = 0; j < 48; j++) {
                Vector3 a = P(seed(j * 7) - .5f, seed(j + 34) - .2f, seed(j * 3 + 7) - .5f);
                Vector3 q = Vector3Add(p, Vector3Scale(a, 7 * f));
                q.y -= 3.5f * f * f;
                lamp(q, Vector3Add(q, Vector3Scale(a, .9f * (1 - f))), .04f * (1 - f),
                     j % 3 ? SUN : ROSE);
            }
            // Pull the engine apart in the air. Bright fragments leave the
            // center open so that a chain is visible through the explosion.
            DrawSphereEx(p, .32f * (1 - f), 8, 11, lit(g.burst > 29 ? WHITE : C(ff6221)));
            for (int j = 0; j < 9; j++) {
                float a = j * 2.4f + i, r = (.19f + f * 1.67f) * (.76f + .64f * seed(21 * i + j));
                Vector3 q =
                    Vector3Add(p, P(r * cosf(a), r * sinf(a) - 3 * f * f, .3f * sin(2 * a)));
                Vector3 end =
                    Vector3Add(q, P(.24f * cosf(a + f * 9), .29f * sinf(a + f * 9), .16f));
                DrawCylinderEx(q, end, .12f * (1 - f), .03f * (1 - f), 5,
                               finishCoat(C(5a6076), 254));
                lamp(q, Vector3Lerp(q, end, .65f), .045f * (1 - f), j % 2 ? C(ff872b) : SUN);
            }
        }
        if (!g.hp)
            continue;
        sentryBody(g, i, t);
        if (g.charge <= 35) {
            Vector3 q = P(g.aim.x, .07f, g.aim.y);
            lamp(p, q, .014f, ROSE);
            DrawCircle3D(q, 2.4f, P(1, 0, 0), 90, lit(ROSE));
        }
    }
    drawDischarge();
    if (walking && !mirror && !press.open)
        sidearm(cam, t);
}
static void streetHud(Camera3D cam) {
    int k = raid < 0 ? closestVault() : raid;
    bool hiding = wanted && unseen > 0;
    const char *goal =
        hiding      ? "STAY OUT OF SIGHT"
        : cash      ? (wanted ? (illuminated ? "EVADE SEARCHLIGHT" : "LOSE THE POLICE")
                              : "BANK AT PORT CORAL")
        : raid >= 0 ? (remaining() ? "DISABLE SECURITY"
                       : raid == 3 ? (walking ? "TAKE BLACK BOX" : "BRAKE + L1 / E   DISMOUNT")
                                   : "GRAB THE CASE")
        : wanted    ? "BREAK LINE OF SIGHT"
        : routing() ? stops[pin]
                    : vaultNames[k];
    pill(16, 14, 255, 54, Fade(INK, .91f));
    text(goal, 143, 21, 15, WHITE);
    text(cash ? TextFormat("$%d    /    %d M", cash, (int)Vector2Distance(driver, target))
         : routing() ? TextFormat("%d M   /   FOLLOW GOLD", (int)Vector2Distance(driver,stopAt(pin)))
         : hotCar() && !walking ? TextFormat("BUYER   $%d", offerPrice())
         : !walking && raid < 0 ? "LOSE THE PATROL"
         : raid >= 0 && remaining()
             ? TextFormat("%d DRONE%s LEFT", remaining(), remaining() == 1 ? "" : "S")
             : TextFormat("%d M   /   ON FOOT", (int)Vector2Distance(driver, vaults[k])),
         143, 43, 13, SUN);
    pill(594, 14, 191, 52, Fade(INK, .91f));
    int tenths = (escapeTime() - unseen + 5) / 6;
    text(hiding ? TextFormat("SEARCH   %d.%d S", tenths / 10, tenths % 10)
         : wanted ? TextFormat("WANTED   %d", wanted)
                  : TextFormat("$%06d", wallet),
         689, 20, 15, wanted && !hiding ? ROSE : SEA);
    if (wanted)
        pill(610, 47, 158 * Clamp((float)unseen / escapeTime(), 0, 1), 6, SEA);
    for (int i = 0; i < armor; i++)
        DrawRectangle(610 + i * 19, 39, 16, 5, SEA);
    if (!walking && !cockpitMode()) {
        pill(298, 397, 204, 34, INK);
        text(TextFormat("%03d KM/H    %s", (int)(fabsf(motor) * 3.6f),
                        ride == BIKE             ? "MOTO"
                        : !ride || ride % 3 == 1 ? "GT"
                        : ride % 3 == 2          ? "VAN"
                                                 : "V8"),
             400, 403, 16, WHITE);
        pill(307, 422, 186 * (nitro ? nitro / 60.f : skid), 5, nitro ? SEA : SUN);
    }
    if (hurt)
        DrawRectangleLinesEx((Rectangle){0, 0, 800, 450}, hurt * .45f, Fade(ROSE, hurt / 32.f));
    if (walking) {
        packHud();
        if (canShootPhoto()) {
            pill(608,349,177,37,Fade(INK,.92f));
            cartHint(696,367,22,WC_WEST,"","Photo job");
        }
        if (gloveAvailable() && raid >= 0 && (remaining() || arcLife)) {
            bool alert = false;
            for (int i = 0; i < 5; i++)
                if (guards[i].hp && guards[i].charge <= CATCH_TICKS)
                    alert = true;
            pill(599, 349, 188, 37, Fade(INK, .92f));
            cartHint(692, 366, 22, WC_WEST, "",
                     arcLife     ? "Reflected"
                     : gloveWait ? "Charging"
                     : alert     ? "Counter now"
                                 : "Counter / C");
            pill(612, 380, 162 * (1 - gloveWait / (float)GLOVE_RECOVERY), 3, alert ? SUN : SEA);
        }
        Vector2 p = V(400, 225);
        if (aimAt >= 0) {
            Sentry g = guards[aimAt];
            p = GetWorldToScreenEx(P(g.pos.x, g.y, g.pos.y), cam, 800, 450);
        }
        DrawRing(p, 10, 11.4, 0, 360, 24, impact ? SUN : aimAt >= 0 ? ROSE : WHITE);
        DrawCircleV(p, 1.6, WHITE);
        pill(608, 397, 177, 36, INK);
        cartHint(696, 415, 23, WC_NORTH, "",
                 reload ? "Reloading" : TextFormat("Fire   %02d", clips));
        int r = nearbyRide();
        if (r >= 0 || raid < 0) {
            pill(225, 397, 341, 36, INK);
            text(r == 0 && ride == BIKE
                     ? raid < 0 ? "F  RAID      L1 / E  MOUNT BIKE" : "L1 / E   MOUNT BIKE"
                 : r > 0 && getaway[r - 1].present
                     ? TextFormat("L1 / E    GETAWAY    $%d", resale(r - 1, getaway[r - 1].damage))
                 : r > 0  ? "L1 / E   TAKE VEHICLE"
                 : r == 0 ? raid < 0 ? "F  RAID      L1 / E  ENTER CAR" : "L1 / E   ENTER CAR"
                          : "FIRE AT A VAULT TO START",
                 395, 407, 14, SEA);
        }
    }
    if (nitroReady && !walking) {
        pill(592, 76, 192, 30, INK);
        text("R / F   NITRO READY", 688, 82, 14, SUN);
    }
    if (danger > .01f) {
        pill(16, 74, 255, 26, INK);
        text("ARREST", 60, 81, 12, ROSE);
        pill(100, 84, danger * 151, 6, ROSE);
    }
}
