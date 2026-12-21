#pragma once
// Port Coral keeps one integer save for the account so a purchase and
// its debit always travel together, including across cartridge reloads.
static int wallet, owned, homeRide;
static int tab, choice, pin = -1;
static const char *message;
static void readAccount(int value) {
    if (value < 0 || value > 39999999)
        value = 0;
    wallet = value / 4;
    owned = value & 3;
}
static void credit(int amount) {
    wallet = Clamp(wallet + amount, 0, 9999999);
    int account = wallet * 4 + owned;
    SaveFileData("port-account", &account, sizeof account);
}
static void streetWin(const char *name, int payment) {
    credit(payment);
    canContinue = true;
    finish(name, true);
}
