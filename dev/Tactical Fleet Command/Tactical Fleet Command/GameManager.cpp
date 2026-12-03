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

void GameManager::SyncGrid() {
    sector.ClearGrid();

    // Sample asteroids for Milestone 1 preview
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
                << " (" << ship->GetSymbol() << ") | Pos: ("
                << ship->GetX() << ", " << ship->GetY() << ")"
                << " | Hull: " << ship->GetHullHP()
                << " | Shields: " << ship->GetShields()
                << " | Move: " << ship->GetMoveRange() << "\n";
        }
    }
}

bool GameManager::TryMoveShip(Ship* ship, int targetX, int targetY) {
    int distance = CalculateDistance(ship->GetX(), ship->GetY(), targetX, targetY);

    if (distance == 0) {
        std::cout << "Move rejected: " << ship->GetName() << " is already at ("
            << targetX << ", " << targetY << ").\n";
        return false;
    }

    if (distance > ship->GetMoveRange()) {
        std::cout << "Move rejected: Target is " << distance << " tiles away, but "
            << ship->GetName() << " can only move up to " << ship->GetMoveRange() << " tiles.\n";
        return false;
    }

    if (sector.GetTile(targetX, targetY) == '#') {
        std::cout << "Move rejected: Coordinates (" << targetX << ", " << targetY
            << ") are blocked by an asteroid (#).\n";
        return false;
    }

    if (IsTileOccupied(targetX, targetY)) {
        std::cout << "Move rejected: Coordinates (" << targetX << ", " << targetY
            << ") are already occupied by another ship.\n";
        return false;
    }

    ship->SetPosition(targetX, targetY);
    std::cout << ship->GetName() << " moved to (" << targetX << ", " << targetY << ").\n";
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

    std::cout << "\n--- SELECT SHIP ---\n";
    for (size_t i = 0; i < playerShips.size(); ++i) {
        std::cout << (i + 1) << ". " << playerShips[i]->GetName()
            << " at (" << playerShips[i]->GetX() << ", " << playerShips[i]->GetY() << ")\n";
    }

    int shipChoice = GetValidatedInt("Choose a ship: ", 1, static_cast<int>(playerShips.size()));
    Ship* selectedShip = playerShips[shipChoice - 1];

    bool turnComplete = false;
    while (!turnComplete) {
        std::cout << "\nOrders for " << selectedShip->GetName() << ":\n";
        std::cout << "1. Move Ship (Max Range: " << selectedShip->GetMoveRange() << ")\n";
        std::cout << "2. Fire Weapon (Coming in next commit)\n";
        std::cout << "3. Skip Turn\n";
        std::cout << "4. Retreat to Main Menu\n";

        int action = GetValidatedInt("Select action (1-4): ", 1, 4);

        switch (action) {
        case 1: {
            int targetX = GetValidatedInt("Enter target X (0-9): ", 0, 9);
            int targetY = GetValidatedInt("Enter target Y (0-9): ", 0, 9);
            if (TryMoveShip(selectedShip, targetX, targetY)) {
                turnComplete = true;
            }
            break;
        }
        case 2:
            std::cout << "Weapons system targeting will be wired up next!\n";
            break;
        case 3:
            std::cout << selectedShip->GetName() << " holds position.\n";
            turnComplete = true;
            break;
        case 4:
            std::cout << "Retreating from sector...\n";
            return false;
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
    std::cout << "Command your fleet across the 2D sector grid.\n";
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