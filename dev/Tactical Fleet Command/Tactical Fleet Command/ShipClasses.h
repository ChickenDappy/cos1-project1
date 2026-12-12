#pragma once
#include "Ship.h"

class Interceptor : public Ship
{
public:
    Interceptor(const std::string& shipName, bool playerControlled, int startX, int startY);

    std::string GetShipClass() const override;
    std::string GetPassiveAbility() const override;
    void TakeDamage(int amount) override;
};

class Destroyer : public Ship
{
public:
    Destroyer(const std::string& shipName, bool playerControlled, int startX, int startY);

    std::string GetShipClass() const override;
    std::string GetPassiveAbility() const override;
    void TakeDamage(int amount) override;
};

class Cruiser : public Ship
{
public:
    Cruiser(const std::string& shipName, bool playerControlled, int startX, int startY);

    std::string GetShipClass() const override;
    std::string GetPassiveAbility() const override;
    void TakeDamage(int amount) override;
};