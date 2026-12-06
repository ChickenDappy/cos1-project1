#include "GameManager.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cctype>

GameManager::GameManager() : sector(10, 10), isRunning(true) {}

GameManager::~GameManager() {
    ClearShips();
}

void GameManager::ClearShips() {
    for (Ship* ship : ships) {
        delete ship;
    }
    ships.clear();
}

int GameManager::GetValidatedInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);

        try {
            if (input.empty()) {
                throw std::invalid_argument("Empty input.");
            }

            size_t pos = 0;
            int value = std::stoi(input, &pos);

            if (pos != input.length()) {
                throw std::invalid_argument("Extra characters detected.");
            }

            if (value < minVal || value > maxVal) {
                std::cout << "Please enter a number between " << minVal << " and " << maxVal << ".\n";
                continue;
            }

            return value;
        }
        catch (const std::exception&) {
            std::cout << "Invalid input. Please enter a valid whole number.\n";
        }
    }
}

std::string GameManager::FormatCoord(int x, int y) const {
    char col = static_cast<char>('A' + x);
    return std::string(1, col) + std::to_string(y + 1);
}

bool GameManager::GetValidatedCoordinate(const std::string& prompt, int& outX, int& outY) {
    while (true) {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);

        // Allow the player to cancel out of a move
        if (input == "c" || input == "C") {
            return false;
        }

        try {
            if (input.length() < 2 || input.length() > 3) {
                throw std::invalid_argument("Invalid length.");
            }

            char colChar = static_cast<char>(std::toupper(static_cast<unsigned char>(input[0])));
            if (colChar < 'A' || colChar > 'J') {
                throw std::out_of_range("Column out of range.");
            }

            std::string rowPart = input.substr(1);
            if (!std::isdigit(static_cast<unsigned char>(rowPart[0]))) {
                throw std::invalid_argument("Invalid row format.");
            }

            size_t pos = 0;
            int rowNum = std::stoi(rowPart, &pos);

            if (pos != rowPart.length() || rowNum < 1 || rowNum > 10) {
                throw std::out_of_range("Row out of range.");
            }

            outX = colChar - 'A';
            outY = rowNum - 1;
            return true;
        }
        catch (const std::exception&) {
            std::cout << "Invalid coordinate. Enter a column (A-J) and row (1-10) like B4 or J10, or 'C' to cancel.\n";
        }
    }
}

void GameManager::SyncGrid() {
    sector.ClearGrid();

    // Sample asteroids
    sector.SetTile(4, 4, '#');
    sector.SetTile(5, 4, '#');
    sector.SetTile(4, 5, '#');

    for (const Ship* ship : ships) {
        if (!ship->IsDestroyed()) {
            sector.SetTile(ship->GetX(), ship->GetY(), ship->GetSymbol());
        }
    }
}

void GameManager::StartNewCampaign() {
    ClearShips();

    // Spawn starter ships
    ships.push_back(new Ship("USS Vanguard", true, 1, 8, 100, 50, 3, 'P', WeaponSystem("Pulse Laser", 25, 4)));
    ships.push_back(new Ship("Raider-01", false, 8, 1, 60, 20, 3, 'E', WeaponSystem("Blaster", 15, 3)));

    RunBattleLoop();
}

int GameManager::CalculateDistance(int x1, int y1, int x2, int y2) const {
    return std::abs(x2 - x1) + std::abs(y2 - y1);
}

bool GameManager::IsTileOccupied(int x, int y) const {
    for (const Ship* ship : ships) {
        if (!ship->IsDestroyed() && ship->GetX() == x && ship->GetY() == y) {
            return true;
        }
    }
    return false;
}

void GameManager::DisplayFleetStatus() const {
    std::cout << "\n--- TACTICAL STATUS ---\n";
    for (const Ship* ship : ships) {
        if (!ship->IsDestroyed()) {
            std::string faction = ship->IsPlayer() ? "[PLAYER]" : "[ENEMY] ";
            std::cout << faction << " " << ship->GetName()
                << " (" << ship->GetSymbol() << ") | Pos: "
                << FormatCoord(ship->GetX(), ship->GetY())
                << " | Hull: " << ship->GetHullHP()
                << " | Shields: " << ship->GetShields()
                << " | Move: " << ship->GetMoveRange()
                << " | Wpn: " << ship->GetWeapon().GetName()
                << " (Dmg " << ship->GetWeapon().GetDamage()
                << ", Rng " << ship->GetWeapon().GetRange() << ")\n";
        }
    }
}

bool GameManager::TryMoveShip(Ship* ship, int targetX, int targetY) {
    int distance = CalculateDistance(ship->GetX(), ship->GetY(), targetX, targetY);
    std::string targetLabel = FormatCoord(targetX, targetY);

    if (distance == 0) {
        std::cout << "Move rejected: " << ship->GetName() << " is already at " << targetLabel << ".\n";
        return false;
    }

    if (distance > ship->GetMoveRange()) {
        std::cout << "Move rejected: " << targetLabel << " is " << distance << " tiles away, but "
            << ship->GetName() << " can only move up to " << ship->GetMoveRange() << " tiles.\n";
        return false;
    }

    if (sector.GetTile(targetX, targetY) == '#') {
        std::cout << "Move rejected: " << targetLabel << " is blocked by an asteroid (#).\n";
        return false;
    }

    if (IsTileOccupied(targetX, targetY)) {
        std::cout << "Move rejected: " << targetLabel << " is already occupied by another ship.\n";
        return false;
    }

    ship->SetPosition(targetX, targetY);
    std::cout << ship->GetName() << " moved to " << targetLabel << ".\n";
    return true;
}

void GameManager::FireWeapon(Ship* attacker, Ship* target) {
    const WeaponSystem& wpn = attacker->GetWeapon();
    int dmg = wpn.GetDamage();

    std::cout << "\n>>> " << attacker->GetName() << " fires " << wpn.GetName()
        << " at " << target->GetName() << " (" << FormatCoord(target->GetX(), target->GetY())
        << ") for " << dmg << " damage!\n";

    target->TakeDamage(dmg);

    if (target->IsDestroyed()) {
        std::cout << ">>> BOOM! " << target->GetName() << " has been destroyed!\n";
    }
    else {
        std::cout << ">>> " << target->GetName() << " status -> Shields: "
            << target->GetShields() << " | Hull: " << target->GetHullHP() << "\n";
    }
}

void GameManager::RemoveDestroyedShips() {
    for (auto it = ships.begin(); it != ships.end(); ) {
        if ((*it)->IsDestroyed()) {
            delete* it;          // Free heap memory
            it = ships.erase(it); // Remove pointer and advance safely
        }
        else {
            ++it;
        }
    }
}

bool GameManager::HandlePlayerAttack(Ship* attacker) {
    int weaponRange = attacker->GetWeapon().GetRange();
    std::vector<Ship*> targetsInRange;

    for (Ship* ship : ships) {
        if (!ship->IsPlayer() && !ship->IsDestroyed()) {
            int dist = CalculateDistance(attacker->GetX(), attacker->GetY(), ship->GetX(), ship->GetY());
            if (dist <= weaponRange) {
                targetsInRange.push_back(ship);
            }
        }
    }

    if (targetsInRange.empty()) {
        std::cout << "No enemy ships within weapon range (" << weaponRange
            << " tiles). Move closer first!\n";
        return false;
    }

    std::cout << "\n--- SELECT TARGET ---\n";
    for (size_t i = 0; i < targetsInRange.size(); ++i) {
        Ship* enemy = targetsInRange[i];
        int dist = CalculateDistance(attacker->GetX(), attacker->GetY(), enemy->GetX(), enemy->GetY());
        std::cout << (i + 1) << ". " << enemy->GetName()
            << " at " << FormatCoord(enemy->GetX(), enemy->GetY())
            << " (Dist: " << dist
            << " | Shields: " << enemy->GetShields()
            << " | Hull: " << enemy->GetHullHP() << ")\n";
    }
    std::cout << "0. Cancel Attack\n";

    int choice = GetValidatedInt("Choose target: ", 0, static_cast<int>(targetsInRange.size()));
    if (choice == 0) {
        std::cout << "Attack cancelled.\n";
        return false;
    }

    FireWeapon(attacker, targetsInRange[choice - 1]);
    RemoveDestroyedShips();
    return true;
}

bool GameManager::HandlePlayerTurn() {
    std::vector<Ship*> playerShips;
    for (Ship* ship : ships) {
        if (ship->IsPlayer() && !ship->IsDestroyed()) {
            playerShips.push_back(ship);
        }
    }

    if (playerShips.empty()) {
        return false;
    }

    bool turnComplete = false;
    while (!turnComplete) {
        std::cout << "\n--- SELECT SHIP ---\n";
        for (size_t i = 0; i < playerShips.size(); ++i) {
            std::cout << (i + 1) << ". " << playerShips[i]->GetName()
                << " at " << FormatCoord(playerShips[i]->GetX(), playerShips[i]->GetY()) << "\n";
        }

        int shipChoice = GetValidatedInt("Choose a ship: ", 1, static_cast<int>(playerShips.size()));
        Ship* selectedShip = playerShips[shipChoice - 1];

        bool backToShipSelect = false;
        while (!turnComplete && !backToShipSelect) {
            std::cout << "\nOrders for " << selectedShip->GetName()
                << " (" << FormatCoord(selectedShip->GetX(), selectedShip->GetY()) << "):\n";
            std::cout << "1. Move Ship (Max Range: " << selectedShip->GetMoveRange() << ")\n";
            std::cout << "2. Fire Weapon (" << selectedShip->GetWeapon().GetName()
                << " | Dmg: " << selectedShip->GetWeapon().GetDamage()
                << " | Range: " << selectedShip->GetWeapon().GetRange() << ")\n";
            std::cout << "3. Skip Turn\n";
            std::cout << "4. Choose Different Ship\n";
            std::cout << "5. Retreat to Main Menu\n";

            int action = GetValidatedInt("Select action (1-5): ", 1, 5);

            switch (action) {
            case 1: {
                int targetX = 0;
                int targetY = 0;
                if (GetValidatedCoordinate("Enter target coordinate (e.g., B4) or 'C' to cancel: ", targetX, targetY)) {
                    if (TryMoveShip(selectedShip, targetX, targetY)) {
                        turnComplete = true;
                    }
                }
                else {
                    std::cout << "Move cancelled.\n";
                }
                break;
            }
            case 2:
                if (HandlePlayerAttack(selectedShip)) {
                    turnComplete = true;
                }
                break;
            case 3:
                std::cout << selectedShip->GetName() << " holds position.\n";
                turnComplete = true;
                break;
            case 4:
                backToShipSelect = true;
                break;
            case 5:
                std::cout << "Retreating from sector...\n";
                return false;
            }
        }
    }

    return true;
}

void GameManager::RunBattleLoop() {
    bool inBattle = true;
    int turnNumber = 1;

    while (inBattle) {
        SyncGrid();
        std::cout << "\n========== TURN " << turnNumber << " ==========\n";
        sector.Render();
        std::cout << "Legend: P = Player Ship | E = Enemy Ship | # = Asteroid | . = Open Space\n";
        DisplayFleetStatus();

        if (!HandlePlayerTurn()) {
            inBattle = false;
            continue;
        }

        turnNumber++;
    }
}

void GameManager::ShowHowToPlay() {
    std::cout << "\n=== HOW TO PLAY ===\n";
    std::cout << "Command your fleet across the 2D sector grid using coordinates (A-J, 1-10).\n";
    std::cout << "Avoid asteroids (#), maneuver into range, and destroy all enemy ships (E).\n\n";
}

void GameManager::ShowMainMenu() {
    std::cout << "\n=============================\n";
    std::cout << "   TACTICAL FLEET COMMAND    \n";
    std::cout << "=============================\n";
    std::cout << "1. New Campaign\n";
    std::cout << "2. Load Game (Coming in Week 4)\n";
    std::cout << "3. How to Play\n";
    std::cout << "4. Exit\n";

    int choice = GetValidatedInt("Select an option (1-4): ", 1, 4);

    switch (choice) {
    case 1:
        StartNewCampaign();
        break;
    case 2:
        std::cout << "\nSave/Load functionality will be implemented in Milestone 4.\n";
        break;
    case 3:
        ShowHowToPlay();
        break;
    case 4:
        std::cout << "\nExiting Tactical Fleet Command. Fly safe, Commander.\n";
        isRunning = false;
        break;
    }
}

void GameManager::Run() {
    while (isRunning) {
        ShowMainMenu();
    }
}