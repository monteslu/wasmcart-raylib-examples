#pragma once
// World-space motion survives steering and friction for a few ticks after contact.
typedef struct {
    Vector2 pos, impulse;
    float yaw, strength, spin;
    int life;
} Collision;
static Collision collision;
static int patrolStun[4], policeDamage[4];
static Vector2 policePush[4];
static void resetCollisions(void) {
    resetBikes();
    collision = (Collision){0};
    for (int i = 0; i < 4; i++) {
        patrolStun[i] = policeDamage[i] = 0;
        policePush[i] = V(0, 0);
    }
}
static void impactAt(Vector2 point, float speed, float torque) {
    if (speed < 3 || hit > 9)
        return;
    float strength = Clamp(speed / 34, .1f, 1);
    hit = 15;
    collision.life = 45;
    collision.yaw = heading;
    collision.pos = point;
    collision.strength = strength;
    collision.spin = Clamp(torque, -1, 1) * strength * .09f;
    nitro = 0;
    skid = boostPower = 0;
    int id = vehicleId();
    wear[id] = Clamp(wear[id] + ceilf(speed * (ridingBike() ? 1.48f : 1.12f)), 0, 100);
    if (hotCar() && dents < 5)
        dents++;
    ping(0);
}
// Use a capsule along the body rather than a center-distance trigger. Test
// the closest pair of points on the two chassis, including end-on shunts.
static Vector2 nearestAxle(Vector2 p, Vector2 center, Vector2 dir, float half) {
    float d = Vector2DotProduct(Vector2Subtract(p, center), dir);
    return Vector2Add(center, Vector2Scale(dir, Clamp(d, -half, half)));
}
// Cross traffic brakes for the through lane. A late arrival or a car
// knocked out of its lane can still hit another driver.
static Vector2 roadVelocity(int i) {
    return Vector2Add(Vector2Scale(laneVector(i), drivers[i].speed), drivers[i].kick);
}
static void junctions(void) {
    Vector2 pos[28];
    for (int i = 0; i < 28; i++)
        pos[i] = traffic(i);
    for (int i = 0; i < 28; i++) {
        if (Vector2DistanceSqr(pos[i], driver) > 110 * 110)
            continue;
        for (int j = i + 1; j < 28; j++) {
            Vector2 gap = Vector2Subtract(pos[i], pos[j]);
            if (Vector2LengthSqr(gap) > 25 * 25)
                continue;
            if (shouldYield(gap, laneVector(j), cruise(j), roadVelocity(i)))
                drivers[j].yieldTicks = 10;
            if (Vector2LengthSqr(gap) > 25)
                continue;
            Vector2 u = facing(laneYaw(i)), v = facing(laneYaw(j));
            Vector2 a = nearestAxle(pos[j], pos[i], u, 1.28f);
            Vector2 b = nearestAxle(a, pos[j], v, 1.28f);
            a = nearestAxle(b, pos[i], u, 1.28f);
            Vector2 n = Vector2Subtract(a, b);
            if (Vector2LengthSqr(n) > 2.04f * 2.04f)
                continue;
            n = Vector2Normalize(Vector2LengthSqr(n) < .001f ? gap : n);
            float speed = Vector2DotProduct(Vector2Subtract(roadVelocity(j), roadVelocity(i)), n);
            if (speed < .2f)
                continue;
            for (int k = 0; k < 2; k++) {
                int id = k ? j : i;
                Motorist *m = &drivers[id];
                Vector2 axis = k ? v : u;
                float impulse = (k ? -.62f : .62f) * speed;
                m->kick = Vector2Add(roadVelocity(id), Vector2Scale(n, impulse));
                m->speed = 0;
                m->stun = 12 + (int)speed;
                m->spin = Clamp((axis.y * n.x - axis.x * n.y) * impulse * .009f, -.15f, .15f);
                if (speed > 5)
                    wear[id + 1] = Clamp(wear[id + 1] + speed * .65f, 0, 100);
            }
        }
    }
}
static void carContact(int i, Vector2 pos, float yaw, bool police) {
    if (Vector2DistanceSqr(driver, pos) > 28)
        return;
    Motorist *m = police ? NULL : &drivers[i];
    Vector2 axis = facing(heading), other = facing(yaw);
    float half = ridingBike() ? .74f : 1.28f;
    Vector2 a = nearestAxle(pos, driver, axis, half);
    Vector2 b = nearestAxle(a, pos, other, 1.28f);
    a = nearestAxle(b, driver, axis, half);
    Vector2 d = Vector2Subtract(a, b);
    float gap = Vector2Length(d), width = ridingBike() ? 1.48f : 2.04f;
    if (gap >= width)
        return;
    Vector2 n =
        gap > .0001f ? Vector2Scale(d, 1 / gap) : Vector2Normalize(Vector2Subtract(driver, pos));
    if (!Vector2LengthSqr(n))
        n = Vector2Negate(axis);
    Vector2 v = Vector2Add(Vector2Scale(facing(course), motor), collision.impulse);
    Vector2 u = police ? (patrolStun[i] ? policePush[i] : V(0, 0))
                       : Vector2Add(Vector2Scale(laneVector(i), m->speed), m->kick);
    float closing = Vector2DotProduct(Vector2Subtract(u, v), n);
    Vector2 away = Vector2Scale(n, (width - gap + .03f) * .5f);
    Vector2 shifted = Vector2Add(driver, away);
    if (!blocked(shifted))
        driver = shifted;
    if (!blocked(Vector2Subtract(pos, away))) {
        if (police)
            patrol[i] = Vector2Subtract(pos, away);
        else
            m->offset = Vector2Subtract(m->offset, away);
    }
    if (closing <= .1f)
        return;
    float transfer = ridingBike() ? .28f : .63f;
    Vector2 kick = Vector2Scale(n, closing * transfer);
    float cross = n.x * axis.y - n.y * axis.x;
    impactAt(Vector2Lerp(a, b, .5f), closing * .48f, cross);
    Vector2 response = Vector2Scale(n, closing * (1.28f - transfer));
    float along = Vector2DotProduct(response, facing(course));
    motor = Clamp(motor + along, -14, 41);
    collision.impulse = Vector2Add(collision.impulse,
                                   Vector2Subtract(response, Vector2Scale(facing(course), along)));
    if (police) {
        policePush[i] = Vector2Subtract(u, kick);
        if (closing > 5)
            policePush[i] = Vector2Add(
                policePush[i],
                Vector2Scale(V(-axis.y, axis.x), (cross < 0 ? 1 : -1) * fminf(20, closing * .92f)));
        patrolStun[i] = closing > 5 ? 54 : 9;
        policeDamage[i] = Clamp(policeDamage[i] + closing, 0, 100);
        if (closing > 5)
            danger = Clamp(danger + .08f, 0, 1);
    } else {
        m->speed = 0;
        m->kick = Vector2Subtract(u, kick);
        m->spin = Clamp((n.y * other.x - n.x * other.y) * closing * .008f, -.2f, .2f);
        m->stun = 24 + (int)closing;
        m->yieldTicks = 18;
        wear[i + 1] = Clamp(wear[i + 1] + closing, 0, 100);
    }
}
static void crashMotion(void) {
    if (collision.life)
        collision.life--;
    if (walking) {
        collision.impulse = V(0, 0);
        collision.spin = 0;
        return;
    }
    heading += collision.spin;
    collision.spin *= .89f;
    collision.impulse = Vector2Scale(collision.impulse, .923f);
}
static void driveStep(void) {
    Vector2 from = driver;
    Vector2 vel = Vector2Add(Vector2Scale(facing(course), motor), collision.impulse);
    Vector2 next = V(driver.x + vel.x / 60, driver.y);
    Vector2 attempted = Vector2Add(driver, Vector2Scale(vel, 1.f / 60));
    bool wallX = !roadClear(next);
    if (!wallX)
        driver = next;
    next = V(driver.x, driver.y + vel.y / 60);
    bool wallY = !roadClear(next);
    if (!wallY)
        driver = next;
    if (hitPedestrians(from, driver, motor, ridingBike())) {
        motor *= ridingBike() ? .71f : .91f;
        ping(0);
        if (roaming && !job && !wanted)
            alertCops(1);
    }
    if (wallX || wallY) {
        Vector2 normal = Vector2Normalize(V(wallX ? vel.x : 0, wallY ? vel.y : 0));
        float closing = Vector2DotProduct(normal, vel);
        Vector2 axis = facing(heading);
        if (closing >= 3 && hit <= 9) {
            int id = -1;
            for (int i = 0; i < 28; i++)
                if (getaway[i].present &&
                    Vector2Distance(attempted, getaway[i].pos) < (ridingBike() ? 2.6f : 3.7f)) {
                    id = i + 1;
                    if (getaway[i].damage < 5)
                        getaway[i].damage++;
                }
            if (spareHome() && Vector2Distance(attempted, homeCar) < 3.7f)
                id = homeRide;
            if (districtStart == 4 || roaming)
                for (int i = 0; i < 2; i++)
                    if (i != mounted &&
                        Vector2Distance(attempted, bikes[i].pos) < (ridingBike() ? 1.4f : 2.3f))
                        id = 31 + i;
            if (id >= 0)
                wear[id] = Clamp(wear[id] + closing * .87f, 0, 100);
        }
        impactAt(Vector2Add(driver, Vector2Scale(normal, ridingBike() ? 1 : 1.9f)), closing,
                 normal.x * axis.y - normal.y * axis.x);
        Vector2 bounced = Vector2Subtract(vel, Vector2Scale(normal, closing * 1.32f));
        motor = Vector2DotProduct(bounced, facing(course));
        collision.impulse = Vector2Subtract(bounced, Vector2Scale(facing(course), motor));
    }
    for (int i = 0; i < 28; i++) {
        if (taken & (1u << i))
            continue;
        carContact(i, traffic(i), laneYaw(i), false);
    }
    for (int i = 0; i < squad(); i++)
        carContact(i, patrol[i], policeYaw[i], true);
    if (wear[vehicleId()] >= 100) {
        motor = 0;
        nitro = 0;
        skid = 0;
    }
}
