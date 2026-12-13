#include "ShipClasses.h"

// ---------------- INTERCEPTOR ----------------
// Fast flanker: high movement, light armor, Evasive Thrusters (-3 incoming damage)
Interceptor::Interceptor(const std::string& shipName, bool playerControlled, int startX, int startY)
    : Ship(shipName, playerControlled, startX, startY,
        60, 30, 5,
        playerControlled ? 'I' : 'i',
        WeaponSystem("Pulse Blasters", 15, 2)) {}

std::string Interceptor::GetShipClass() const { return "Interceptor"; }
std::string Interceptor::GetPassiveAbility() const { return "Evasive Thrusters (-3 dmg)"; }

void Interceptor::TakeDamage(int amount)
{
    int reduced = amount - 3;
    if (reduced < 1) reduced = 1;
    Ship::TakeDamage(reduced);
}

// ---------------- DESTROYER ----------------
// Balanced frontline: Adaptive Shields (-4 dmg while shields are active)
Destroyer::Destroyer(const std::string& shipName, bool playerControlled, int startX, int startY)
    : Ship(shipName, playerControlled, startX, startY,
        100, 50, 3,
        playerControlled ? 'D' : 'd',
        WeaponSystem("Laser Cannon", 25, 4)) {}

std::string Destroyer::GetShipClass() const { return "Destroyer"; }
std::string Destroyer::GetPassiveAbility() const { return "Adaptive Shields (-4 dmg while shielded)"; }

void Destroyer::TakeDamage(int amount)
{
    int finalDamage = amount;
    if (shields > 0)
    {
        finalDamage -= 4;
        if (finalDamage < 1) finalDamage = 1;
    }
    Ship::TakeDamage(finalDamage);
}

// ---------------- CRUISER ----------------
// Heavy artillery: slow, high HP/shields, long range, Reinforced Hull (-5 hull dmg)
Cruiser::Cruiser(const std::string& shipName, bool playerControlled, int startX, int startY)
    : Ship(shipName, playerControlled, startX, startY,
        140, 70, 2,
        playerControlled ? 'C' : 'c',
        WeaponSystem("Plasma Railgun", 35, 5)) {}

std::string Cruiser::GetShipClass() const { return "Cruiser"; }
std::string Cruiser::GetPassiveAbility() const { return "Reinforced Hull (-5 hull dmg)"; }

void Cruiser::TakeDamage(int amount)
{
    if (shields >= amount)
    {
        shields -= amount;
    }
    else
    {
        int remaining = amount - shields;
        shields = 0;

        int armoredDamage = remaining - 5;
        if (armoredDamage < 1) armoredDamage = 1;

        hullHP -= armoredDamage;
        if (hullHP < 0) hullHP = 0;
    }
}