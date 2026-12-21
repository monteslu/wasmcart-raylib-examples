#pragma once
// A stolen car keeps its damage even if you step out to hide from patrols.
static const Vector2 yard = {160, 188};
static int dents, saleTicks, lastSale;
static Vector2 homeCar;
static float homeYaw;
static bool hotCar(void) {
    return roaming && !job && raid < 0 && ride > 0 && ride < BIKE;
}
static int offerPrice(void) {
    return ((int[]){1800, 2250, 3200})[(ride - 1) % 3] - dents * 250;
}
static bool atHandoff(void) {
    return roaming && !job && !walking && raid < 0 && !wanted &&
           Vector2Distance(driver, target) < 10;
}
static bool deliverCar(void) {
    if (!hotCar() || !atHandoff() || fabsf(motor) > 3 ||
        !pressed(GAMEPAD_BUTTON_RIGHT_TRIGGER_1, KEY_F))
        return false;
    lastSale = offerPrice();
    score += lastSale;
    credit(lastSale);
    saleTicks = 160;
    ride = homeRide;
    walking = true;
    parked = homeCar;
    parkedYaw = homeYaw;
    target = route[0];
    motor = skid = steer = boostPower = jumpY = lift = stride = 0;
    hit = doorHint = nitro = 0;
    pitchView = -.09f;
    ping(11);
    return true;
}
