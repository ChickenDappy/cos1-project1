#include "Ship.h"

Ship::Ship(const std::string& shipName, bool playerControlled, int startX, int startY,
    int hp, int shieldVal, int move, char sym, const WeaponSystem& wpn)
    : name(shipName), isPlayer(playerControlled), x(startX), y(startY),
    hullHP(hp), shields(shieldVal), maxShields(shieldVal), moveRange(move), symbol(sym), weapon(wpn) {}

std::string Ship::GetName() const { return name; }
bool Ship::IsPlayer() const { return isPlayer; }
int Ship::GetX() const { return x; }
int Ship::GetY() const { return y; }
int Ship::GetHullHP() const { return hullHP; }
int Ship::GetShields() const { return shields; }
int Ship::GetMoveRange() const { return moveRange; }
char Ship::GetSymbol() const { return symbol; }
bool Ship::IsDestroyed() const { return hullHP <= 0; }
const WeaponSystem& Ship::GetWeapon() const { return weapon; }
std::string Ship::GetShipClass() const { return "Standard"; }
std::string Ship::GetPassiveAbility() const { return "None"; }

void Ship::SetPosition(int newX, int newY)
{
    x = newX;
    y = newY;
}

void Ship::TakeDamage(int amount)
{
    if (shields >= amount)
    {
        shields -= amount;
    }
    else
    {
        int remaining = amount - shields;
        shields = 0;
        hullHP -= remaining;
        if (hullHP < 0) hullHP = 0;
    }
}

void Ship::RestoreShields(int amount)
{
    shields += amount;
    if (shields > maxShields)
    {
        shields = maxShields;
    }
}

void Ship::SetHullHP(int hp)
{
    hullHP = (hp < 0) ? 0 : hp;
}

void Ship::SetShields(int shieldVal)
{
    if (shieldVal < 0)
    {
        shields = 0;
    }
    else if (shieldVal > maxShields)
    {
        shields = maxShields;
    }
    else
    {
        shields = shieldVal;
    }
}