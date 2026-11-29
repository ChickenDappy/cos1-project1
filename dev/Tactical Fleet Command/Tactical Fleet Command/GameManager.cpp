#include "GameManager.h"
#include <iostream>
#include <stdexcept>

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

    // Spawn starter ships for Milestone 1 test
    ships.push_back(new Ship("USS Vanguard", true, 1, 8, 100, 50, 3, 'P', WeaponSystem("Pulse Laser", 25, 4)));
    ships.push_back(new Ship("Raider-01", false, 8, 1, 60, 20, 3, 'E', WeaponSystem("Blaster", 15, 3)));

    SyncGrid();
    std::cout << "\n--- SECTOR MAP (MILESTONE 1 PREVIEW) ---";
    sector.Render();
    std::cout << "Legend: P = Player Ship | E = Enemy Ship | # = Asteroid | . = Open Space\n";
    std::cout << "Press Enter to return to the main menu...";
    std::string pause;
    std::getline(std::cin, pause);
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