#pragma once
#include <string>
#include "WeaponSystem.h"

class Ship 
{
protected:
    std::string name;
    bool isPlayer;
    int x;
    int y;
    int hullHP;
    int shields;
    int maxShields;
    int moveRange;
    char symbol;
    WeaponSystem weapon;

public:
    Ship(const std::string& shipName, bool playerControlled, int startX, int startY,
        int hp, int shieldVal, int move, char sym, const WeaponSystem& wpn);
    virtual ~Ship() = default;

    std::string GetName() const;
    bool IsPlayer() const;
    int GetX() const;
    int GetY() const;
    int GetHullHP() const;
    int GetShields() const;
    int GetMoveRange() const;
    char GetSymbol() const;
    bool IsDestroyed() const;

    void SetPosition(int newX, int newY);
    virtual void TakeDamage(int amount);

    const WeaponSystem& GetWeapon() const;

    virtual std::string GetShipClass() const;
    virtual std::string GetPassiveAbility() const;

    void RestoreShields(int amount);

    void SetHullHP(int hp);
    void SetShields(int shieldVal);
};