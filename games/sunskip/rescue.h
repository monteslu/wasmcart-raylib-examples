#pragma once
// Flight and cable simulation run at the cart's fixed 60 Hz. World coordinates
// are metres. North is -Z, and the flight controls remain map-relative.
enum { STATIONS = 4, BASE_SHIP = STATIONS };
static const Vector3 landing[] = {
    {0, 2.3f, 0}, {78, 5, -55}, {9, 8, -118}, {-86, 3, -65}, {-14, 3, 57}};
static const char *incident[] = {"FERRY", "OIL RIG", "VIADUCT", "LIGHTHOUSE", "HOSPITAL"};
static Vector3 heli, speed3, basket, cableSpeed;
static float rope, reserve, phase, heading3, wind, attitude, heightTrim, trimSpeed;
static int safe, passenger, damage, secured, nearby, alarm, toast, clockStart;
static float rescueAge[STATIONS];
static bool hovering;
enum { SOAK = 72, CAPACITY = 2 * SOAK };
static int water, soaked[STATIONS], spraying, quenched, steam[STATIONS], reward;
static bool filling;
static float intakeView;
static Vector3 fireSpot(int i);
static Vector3 nozzleTarget(int i) {
    Vector3 point = fireSpot(i);
    point.y += i == 0 ? 4.3f : .58f;
    return point;
}
static float lateralGap(Vector3 a, Vector3 b) { return hypotf(a.x - b.x, a.z - b.z); }
static Vector3 incidentPoint(int i) {
    Vector3 p = landing[i];
    if (difficulty == REMIX && i > 0 && i < STATIONS)
        p.x = -p.x;
    if (i == 0 || i == 3 || i == BASE_SHIP)
        p.y += .28f * sinf(phase * 1.8f + .9f * i);
    if (i == 0) {
        p.x += 1.5f * sinf(phase * .51f);
        p.y -= Clamp(rescueAge[0] * .9f, 0, 11);
    }
    return p;
}
static Vector3 fireSpot(int i) {
    Vector3 p = incidentPoint(i);
    return Vector3Add(p, (Vector3[]){{-8, 0, 0}, {11, 0, -5}, {-14, 0, -3}, {9, 0, 0}}[i]);
}
static void rescueReset(void) {
    heli = P(0, 11, 43);
    speed3 = cableSpeed = P(0, 0, 0);
    basket = Vector3Add(heli, P(0, -1.49f, 0));
    intakeView = 0;
    water = CAPACITY;
    spraying = -1;
    filling = false;
    reward = quenched = 0;
    for (int i = 0; i < STATIONS; i++)
        soaked[i] = steam[i] = 0;
    passenger = -1;
    secured = damage = safe = score = nearby = alarm = toast = 0;
    clockStart = difficulty == EASY ? 140 : difficulty == EXPERT ? 58 : 91;
    reserve = clockStart;
    rope = .29f;
    hovering = false;
    trimSpeed = attitude = heightTrim = wind = phase = heading3 = 0;
    for (int i = 0; i < STATIONS; i++)
        rescueAge[i] = 0;
}
static int closestLanding(void) {
    int choice = BASE_SHIP;
    float d = 1e6f;
    for (int i = 0; i < STATIONS; i++) {
        float distance = lateralGap(heli, incidentPoint(i));
        if (!(secured & (1 << i)) && distance < d) {
            d = distance;
            choice = i;
        }
    }
    return choice;
}
static void hoist(void) {
    Vector3 attachment = Vector3Add(heli, P(0, -1.2f, 0));
    Vector3 previous = basket;
    cableSpeed.y -= 9.81f / 60;
    cableSpeed.x += .019f * wind;
    basket = Vector3Add(basket, Vector3Scale(cableSpeed, 1.f / 60));
    // Constrain the basket to the open cable. The deck can support it and
    // leave slack; accelerating or changing direction swings it out.
    Vector3 delta = Vector3Subtract(basket, attachment);
    if (Vector3Length(delta) > rope)
        basket = Vector3Add(attachment, Vector3Scale(Vector3Normalize(delta), rope));
    Vector3 deck = incidentPoint(nearby);
    float floorY = lateralGap(deck, basket) < 4 ? deck.y + .46f : .43f;
    basket.y = fmaxf(basket.y, floorY);
    cableSpeed = Vector3Scale(Vector3Subtract(basket, previous), 60);
    cableSpeed.x = Lerp(cableSpeed.x, speed3.x, hovering ? .11f : .031f);
    cableSpeed.z = Lerp(cableSpeed.z, speed3.z, hovering ? .11f : .031f);
    if (passenger >= 0) {
        if (rope <= .6f) {
            secured |= 1 << passenger;
            safe++;
            score += 1000 + (int)fmaxf(0, 180 - Vector3Length(cableSpeed) * 18);
            passenger = -1;
            toast = 86;
            ping(11);
            nearby = closestLanding();
        }
    } else if (nearby < STATIONS && lateralGap(deck, basket) < 2.75f && basket.y < deck.y + 1.81f &&
               Vector3Length(speed3) < 5.8f) {
        passenger = nearby;
        ping(8);
    }
}
// Brush against a mast or derrick and lose lateral momentum. The
// collective lets the pilot clear the obstruction overhead.
static void deflect(Vector3 mast, float radius) {
    Vector3 normal = P(heli.x - mast.x, 0, heli.z - mast.z);
    float r = Vector3Length(normal);
    if (r >= radius || heli.y > mast.y + 2)
        return;
    normal = r < .001f ? P(1, 0, 0) : Vector3Scale(normal, 1 / r);
    heli = Vector3Add(heli, Vector3Scale(normal, radius - r));
    speed3 =
        Vector3Subtract(speed3, Vector3Scale(normal, fminf(0, Vector3DotProduct(speed3, normal))));
}
static int cannonTarget(void) {
    for (int i = 0; i < STATIONS; i++)
        if (!(secured & (1 << i)) && soaked[i] < SOAK && Vector3Distance(heli, nozzleTarget(i)) < 26)
            return i;
    return -1;
}
static bool openWater(void) {
    Vector3 intake = Vector3Subtract(heli, Vector3Scale(speed3, .25f));
    for (int i = 0; i <= BASE_SHIP; i++)
        if (lateralGap(intake, incidentPoint(i)) < (i == 2 ? 48 : 25))
            return false;
    return true;
}
static void pump(void) {
    spraying = -1;
    filling = false;
    if (reward)
        reward--;
    for (int i = 0; i < STATIONS; i++)
        if (steam[i])
            steam[i]--;
    if (!down(GAMEPAD_BUTTON_RIGHT_FACE_LEFT, KEY_C))
        return;
    int i = cannonTarget();
    if (i >= 0 && water) {
        spraying = i;
        water--;
        if (++soaked[i] == SOAK) {
            steam[i] = 110;
            reward = 75;
            score += 600;
            quenched++;
            ping(8);
        }
    } else if (water < CAPACITY && openWater() && heli.y <= 12) {
        filling = true;
        water += water + 2 <= CAPACITY ? 2 : 1;
        if (water == CAPACITY)
            ping(6);
    }
}
static void rescueStep(void) {
    phase += 1.f / 60;
    if (toast)
        toast--;
    if (alarm)
        alarm--;
    if ((reserve -= 1.f / 60) <= 0) {
        finish("FUEL EXHAUSTED", false);
        return;
    }
    for (int i = 0; i < STATIONS; i++)
        if (secured & (1 << i))
            rescueAge[i] += 1.f / 60;
    nearby = passenger >= 0 ? passenger : closestLanding();
    Vector3 destination = incidentPoint(nearby);
    float range = lateralGap(heli, destination);
    bool lower = down(A, KEY_SPACE);
    hovering = down(B, KEY_X);
    rope = Clamp(rope + (lower ? .13f : -.149f), .29f, 12);
    float collective =
        down(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_E) - down(GAMEPAD_BUTTON_LEFT_TRIGGER_1, KEY_Q);
    heightTrim = Clamp(heightTrim + collective * .117f, -5, 11);
    Vector3 stick = P(axis(0), 0, axis(1));
    if (Vector3Length(stick) > 1)
        stick = Vector3Normalize(stick);
    float pace = hovering ? 3 : lower || passenger >= 0 ? 7 : 23;
    float gust = (difficulty == EASY ? .27f : 1.f) * (.24f + .61f * safe);
    wind = gust * (sinf(phase * 1.43f) + .32f * sinf(phase * 3.17f));
    float inertia = hovering ? .26f : .073f;
    speed3.x = Lerp(speed3.x, stick.x * pace + wind * (hovering ? .05f : 1), inertia);
    speed3.z = Lerp(speed3.z, stick.z * pace, inertia);
    float height = fmaxf(11, destination.y + 8.9f * Clamp((42 - range) / 25, 0, 1)) + heightTrim;
    // Flight assist clears decks and broken concrete when crossing a site.
    for (int i = 0; i <= STATIONS; i++) {
        Vector3 q = incidentPoint(i);
        height = fmaxf(height, (q.y + 5) * Clamp((35 - lateralGap(heli, q)) / 13, 0, 1));
    }
    trimSpeed = Lerp(trimSpeed, Clamp((height - heli.y) * 2.7f, -7, 7), .132f);
    speed3.y = trimSpeed;
    heli = Vector3Add(heli, Vector3Scale(speed3, 1.f / 60));
    heli.x = Clamp(heli.x, -134, 134);
    heli.z = Clamp(heli.z, -157, 89);
    deflect(Vector3Add(incidentPoint(0), P(-8, 9, 0)), 3.3f);
    deflect(Vector3Add(incidentPoint(1), P(14, 18, 0)), 5);
    for (int side = -1; side <= 1; side += 2)
        deflect(Vector3Add(incidentPoint(2), P(side * 30, 18, -4)), 3.5f);
    deflect(Vector3Add(incidentPoint(3), P(10, 17, 7)), 5.2f);
    deflect(Vector3Add(incidentPoint(BASE_SHIP), P(-8, 9, 0)), 3.3f);
    if (Vector3Length(stick) > .18f) {
        float yaw = atan2f(stick.x, -stick.z) - heading3;
        heading3 += Clamp(atan2f(sinf(yaw), cosf(yaw)), -.076f, .076f);
    }
    attitude = Lerp(attitude, fminf(1, Vector3Length(speed3) / 22), .08f);
    pump();
    intakeView = Lerp(intakeView, filling ? 1 : 0, .074f);
    for (int i = 0; i < STATIONS; i++) {
        Vector3 fire = fireSpot(i);
        if (!alarm && soaked[i] < SOAK && rescueAge[i] < 3 && lateralGap(heli, fire) < 4.8f &&
            heli.y < fire.y + 10.2f) {
            alarm = 81;
            ping(0);
            damage++;
            if (damage >= (difficulty == EASY ? 6 : difficulty == EXPERT ? 3 : 4)) {
                finish("ENGINE FAILURE", false);
                return;
            }
        }
    }
    hoist();
    if (safe == 4 && lateralGap(heli, incidentPoint(BASE_SHIP)) < 8 && Vector3Length(speed3) < 6) {
        score += 1000 + (int)(reserve * 25);
        if (quenched == STATIONS)
            score += 1200;
        finish(quenched == STATIONS ? "PERFECT RESCUE" : "ALL ABOARD", true);
    }
}
