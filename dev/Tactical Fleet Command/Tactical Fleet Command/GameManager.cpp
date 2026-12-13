#include "GameManager.h"
#include "ShipClasses.h"
#include "ConsoleColor.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cctype>
#include <cstdlib>

GameManager::GameManager()
    : sector(10, 10), isRunning(true), currentTurn(1), currentWave(1), maxWaves(3) {}

GameManager::~GameManager() 
{
    ClearShips();
}

void GameManager::ClearShips() 
{
    for (Ship* ship : ships) 
    {
        delete ship;
    }
    ships.clear();
}

int GameManager::GetValidatedInt(const std::string& prompt, int minVal, int maxVal) 
{
    while (true) 
    {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);

        try {
            if (input.empty()) 
            {
                throw std::invalid_argument("Empty input.");
            }

            size_t pos = 0;
            int value = std::stoi(input, &pos);

            if (pos != input.length()) 
            {
                throw std::invalid_argument("Extra characters detected.");
            }

            if (value < minVal || value > maxVal) 
            {
                std::cout << "Please enter a number between " << minVal << " and " << maxVal << ".\n";
                continue;
            }

            return value;
        }
        catch (const std::exception&) 
        {
            std::cout << "Invalid input. Please enter a valid whole number.\n";
        }
    }
}

std::string GameManager::FormatCoord(int x, int y) const 
{
    char col = static_cast<char>('A' + x);
    return std::string(1, col) + std::to_string(y + 1);
}

bool GameManager::GetValidatedCoordinate(const std::string& prompt, int& outX, int& outY) 
{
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
            if (!std::isdigit(static_cast<unsigned char>(rowPart[0]))) 
            {
                throw std::invalid_argument("Invalid row format.");
            }

            size_t pos = 0;
            int rowNum = std::stoi(rowPart, &pos);

            if (pos != rowPart.length() || rowNum < 1 || rowNum > 10) 
            {
                throw std::out_of_range("Row out of range.");
            }

            outX = colChar - 'A';
            outY = rowNum - 1;
            return true;
        }
        catch (const std::exception&) 
        {
            std::cout << "Invalid coordinate. Enter a column (A-J) and row (1-10) like B4 or J10, or 'C' to cancel.\n";
        }
    }
}

void GameManager::SyncGrid() 
{
    sector.ClearGrid();

    // Sample asteroids
    sector.SetTile(4, 4, '#');
    sector.SetTile(5, 4, '#');
    sector.SetTile(4, 5, '#');

    for (const Ship* ship : ships) 
    {
        if (!ship->IsDestroyed()) {
            sector.SetTile(ship->GetX(), ship->GetY(), ship->GetSymbol());
        }
    }
}

void GameManager::RenderBattlefield()
{
    system("cls");
    SyncGrid();

    ConsoleColor::Set(ConsoleColor::Cyan);
    std::cout << "========================================================\n";
    std::cout << "   TACTICAL FLEET COMMAND  |  WAVE " << currentWave << "/" << maxWaves
        << "  |  TURN " << currentTurn << "\n";
    std::cout << "========================================================\n";
    ConsoleColor::Reset();

    sector.Render();

    std::cout << "Legend: ";
    ConsoleColor::Set(ConsoleColor::Cyan);   std::cout << "I/D/C"; ConsoleColor::Reset(); std::cout << " = Player | ";
    ConsoleColor::Set(ConsoleColor::Red);    std::cout << "i/d/c"; ConsoleColor::Reset(); std::cout << " = Enemy | ";
    ConsoleColor::Set(ConsoleColor::Yellow); std::cout << "#";     ConsoleColor::Reset(); std::cout << " = Asteroid | ";
    ConsoleColor::Set(ConsoleColor::DarkGray); std::cout << ".";   ConsoleColor::Reset(); std::cout << " = Open Space\n";

    DisplayFleetStatus();

    if (!lastMessage.empty())
    {
        ConsoleColor::Set(ConsoleColor::Yellow);
        std::cout << "\n[COMBAT LOG]\n";
        ConsoleColor::Reset();
        std::cout << lastMessage << "\n";
    }
}

bool GameManager::FindOpenSpawnTile(int preferredX, int preferredY, int& outX, int& outY) const
{
    if (sector.GetTile(preferredX, preferredY) == '.' && !IsTileOccupied(preferredX, preferredY))
    {
        outX = preferredX;
        outY = preferredY;
        return true;
    }

    // Fallback: scan the right half of the map for an open tile
    for (int x = 9; x >= 5; --x)
    {
        for (int y = 0; y < 10; ++y)
        {
            if (sector.GetTile(x, y) == '.' && !IsTileOccupied(x, y))
            {
                outX = x;
                outY = y;
                return true;
            }
        }
    }

    return false;
}

void GameManager::SpawnEnemyWave(int waveNumber)
{
    int sx = 0, sy = 0;

    if (waveNumber == 1)
    {
        // Wave 1: Recon Patrol
        if (FindOpenSpawnTile(8, 2, sx, sy)) ships.push_back(new Interceptor("Raider-01", false, sx, sy));
        if (FindOpenSpawnTile(8, 7, sx, sy)) ships.push_back(new Interceptor("Raider-02", false, sx, sy));
    }
    else if (waveNumber == 2)
    {
        // Wave 2: Assault Squadron
        if (FindOpenSpawnTile(8, 2, sx, sy)) ships.push_back(new Interceptor("Viper-01", false, sx, sy));
        if (FindOpenSpawnTile(8, 5, sx, sy)) ships.push_back(new Destroyer("Corsair-02", false, sx, sy));
        if (FindOpenSpawnTile(8, 8, sx, sy)) ships.push_back(new Cruiser("Dreadnought-03", false, sx, sy));
    }
    else
    {
        // Wave 3: Heavy Armada
        if (FindOpenSpawnTile(8, 2, sx, sy)) ships.push_back(new Destroyer("Executioner-01", false, sx, sy));
        if (FindOpenSpawnTile(8, 5, sx, sy)) ships.push_back(new Cruiser("Flagship-Omega", false, sx, sy));
        if (FindOpenSpawnTile(8, 8, sx, sy)) ships.push_back(new Destroyer("Executioner-02", false, sx, sy));
    }
}

void GameManager::StartNewCampaign()
{
    ClearShips();
    currentWave = 1;

    // Player Fleet (uppercase symbols: I, D, C)
    ships.push_back(new Interceptor("USS Dart", true, 1, 2));
    ships.push_back(new Destroyer("USS Vanguard", true, 1, 5));
    ships.push_back(new Cruiser("USS Titan", true, 1, 8));

    // Place asteroids on the grid first, then spawn Wave 1 enemies
    SyncGrid();
    SpawnEnemyWave(currentWave);

    RunBattleLoop();
}

int GameManager::CalculateDistance(int x1, int y1, int x2, int y2) const 
{
    return std::abs(x2 - x1) + std::abs(y2 - y1);
}

bool GameManager::IsTileOccupied(int x, int y) const 
{
    for (const Ship* ship : ships) {
        if (!ship->IsDestroyed() && ship->GetX() == x && ship->GetY() == y) 
        {
            return true;
        }
    }
    return false;
}

void GameManager::DisplayFleetStatus() const
{
    auto printShipRow = [this](const Ship* ship)
    {
        ConsoleColor::Set(ship->IsPlayer() ? ConsoleColor::Cyan : ConsoleColor::Red);
        std::cout << "  [" << ship->GetSymbol() << "] " << ship->GetName();
        ConsoleColor::Reset();

        std::cout << " (" << ship->GetShipClass() << ") @ "
            << FormatCoord(ship->GetX(), ship->GetY()) << " | Hull: ";

        // Color-code hull health (Green = healthy, Yellow = damaged, Red = critical)
        int hp = ship->GetHullHP();
        if (hp <= 30)      ConsoleColor::Set(ConsoleColor::Red);
        else if (hp <= 60) ConsoleColor::Set(ConsoleColor::Yellow);
        else               ConsoleColor::Set(ConsoleColor::Green);
        std::cout << hp;
        ConsoleColor::Reset();

        std::cout << " | Shields: ";
        ConsoleColor::Set(ConsoleColor::Cyan);
        std::cout << ship->GetShields();
        ConsoleColor::Reset();

        std::cout << " | Mov: " << ship->GetMoveRange()
            << " | " << ship->GetWeapon().GetName()
            << " (" << ship->GetWeapon().GetDamage() << " dmg, rng "
            << ship->GetWeapon().GetRange() << ")\n";

        ConsoleColor::Set(ConsoleColor::DarkGray);
        std::cout << "      Passive: " << ship->GetPassiveAbility() << "\n";
        ConsoleColor::Reset();
    };

    ConsoleColor::Set(ConsoleColor::Cyan);
    std::cout << "\n--- PLAYER FLEET ---\n";
    ConsoleColor::Reset();
    for (const Ship* ship : ships)
    {
        if (ship->IsPlayer() && !ship->IsDestroyed())
        {
            printShipRow(ship);
        }
    }

    ConsoleColor::Set(ConsoleColor::Red);
    std::cout << "\n--- ENEMY FLEET ---\n";
    ConsoleColor::Reset();
    for (const Ship* ship : ships)
    {
        if (!ship->IsPlayer() && !ship->IsDestroyed())
        {
            printShipRow(ship);
        }
    }
}

bool GameManager::TryMoveShip(Ship* ship, int targetX, int targetY) 
{
    int distance = CalculateDistance(ship->GetX(), ship->GetY(), targetX, targetY);
    std::string targetLabel = FormatCoord(targetX, targetY);

    if (distance == 0) 
    {
        lastMessage = "Move rejected: " + ship->GetName() + " is already at " + targetLabel + ".";
        return false;
    }

    if (distance > ship->GetMoveRange()) 
    {
        lastMessage = "Move rejected: " + targetLabel + " is " + std::to_string(distance)
            + " tiles away (max range: " + std::to_string(ship->GetMoveRange()) + ").";
        return false;
    }

    if (sector.GetTile(targetX, targetY) == '#') 
    {
        lastMessage = "Move rejected: " + targetLabel + " is blocked by an asteroid (#).";
        return false;
    }

    if (IsTileOccupied(targetX, targetY)) 
    {
        lastMessage = "Move rejected: " + targetLabel + " is already occupied by another ship.";
        return false;
    }

    ship->SetPosition(targetX, targetY);
    lastMessage = ship->GetName() + " moved to " + targetLabel + ".";
    return true;
}

void GameManager::FireWeapon(Ship* attacker, Ship* target) 
{
    const WeaponSystem& wpn = attacker->GetWeapon();
    int dmg = wpn.GetDamage();

    lastMessage = attacker->GetName() + " fired " + wpn.GetName()
        + " at " + target->GetName() + " (" + FormatCoord(target->GetX(), target->GetY())
        + ") for " + std::to_string(dmg) + " damage! ";

    target->TakeDamage(dmg);

    if (target->IsDestroyed()) 
    {
        lastMessage += "BOOM! " + target->GetName() + " was destroyed!";
    }
    else {
        lastMessage += target->GetName() + " -> Shields: "
            + std::to_string(target->GetShields()) + " | Hull: "
            + std::to_string(target->GetHullHP());
    }
}

void GameManager::RemoveDestroyedShips() {
    for (auto it = ships.begin(); it != ships.end(); ) 
    {
        if ((*it)->IsDestroyed()) {
            delete* it;          // Free heap memory
            it = ships.erase(it); // Remove pointer and advance safely
        }
        else 
        {
            ++it;
        }
    }
}

bool GameManager::HandlePlayerAttack(Ship* attacker) 
{
    int weaponRange = attacker->GetWeapon().GetRange();
    std::vector<Ship*> targetsInRange;

    for (Ship* ship : ships) 
    {
        if (!ship->IsPlayer() && !ship->IsDestroyed()) 
        {
            int dist = CalculateDistance(attacker->GetX(), attacker->GetY(), ship->GetX(), ship->GetY());
            if (dist <= weaponRange) {
                targetsInRange.push_back(ship);
            }
        }
    }

    if (targetsInRange.empty()) 
    {
        lastMessage = "No enemy ships within weapon range (" + std::to_string(weaponRange) + " tiles). Move closer first!";
        return false;
    }

    RenderBattlefield();
    std::cout << "\n--- SELECT TARGET ---\n";
    for (size_t i = 0; i < targetsInRange.size(); ++i) 
    {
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
    if (choice == 0) 
    {
        lastMessage = "Attack cancelled.";
        return false;
    }

    FireWeapon(attacker, targetsInRange[choice - 1]);
    RemoveDestroyedShips();
    return true;
}

bool GameManager::HandlePlayerTurn() 
{
    std::vector<Ship*> playerShips;
    for (Ship* ship : ships) {
        if (ship->IsPlayer() && !ship->IsDestroyed()) 
        {
            playerShips.push_back(ship);
        }
    }

    if (playerShips.empty()) 
    {
        return false;
    }

    bool turnComplete = false;
    while (!turnComplete) 
    {
        RenderBattlefield(); // <-- Loop 1: Ship Selection
        std::cout << "\n--- SELECT SHIP ---\n";
        for (size_t i = 0; i < playerShips.size(); ++i) 
        {
            std::cout << (i + 1) << ". " << playerShips[i]->GetName()
                << " at " << FormatCoord(playerShips[i]->GetX(), playerShips[i]->GetY()) << "\n";
        }

        int shipChoice = GetValidatedInt("Choose a ship: ", 1, static_cast<int>(playerShips.size()));
        Ship* selectedShip = playerShips[shipChoice - 1];

        bool backToShipSelect = false;
        while (!turnComplete && !backToShipSelect) 
        {
            RenderBattlefield(); // <-- Loop 2: Orders Menu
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
                RenderBattlefield();
                int targetX = 0;
                int targetY = 0;
                if (GetValidatedCoordinate("\nEnter target coordinate (e.g., B4) or 'C' to cancel: ", targetX, targetY)) 
                {
                    if (TryMoveShip(selectedShip, targetX, targetY)) 
                    {
                        turnComplete = true;
                    }
                }
                else {
                    lastMessage = "Move cancelled.";
                }
                break;
            }
            case 2:
                if (HandlePlayerAttack(selectedShip)) 
                {
                    turnComplete = true;
                }
                break;
            case 3:
                lastMessage = selectedShip->GetName() + " held position.";
                turnComplete = true;
                break;
            case 4:
                lastMessage = "";
                backToShipSelect = true;
                break;
            case 5:
                system("cls");
                std::cout << "Retreating from sector...\n";
                return false;
            }
        }
    }

    return true;
}

Ship* GameManager::FindNearestPlayerShip(const Ship* enemy) const 
{
    Ship* nearest = nullptr;
    int minDist = 0;

    for (Ship* ship : ships) 
    {
        if (ship->IsPlayer() && !ship->IsDestroyed()) 
        {
            int dist = CalculateDistance(enemy->GetX(), enemy->GetY(), ship->GetX(), ship->GetY());
            if (nearest == nullptr || dist < minDist) 
            {
                nearest = ship;
                minDist = dist;
            }
        }
    }

    return nearest;
}

void GameManager::HandleEnemyTurn() 
{
    SyncGrid();

    std::vector<Ship*> enemyShips;
    for (Ship* ship : ships) 
    {
        if (!ship->IsPlayer() && !ship->IsDestroyed()) 
        {
            enemyShips.push_back(ship);
        }
    }

    if (enemyShips.empty()) 
    {
        return;
    }

    // Preserve the player's action message so both turns appear in the status banner
    std::string turnLog = lastMessage;

    const int dx[4] = { 0, 0, -1, 1 };
    const int dy[4] = { -1, 1, 0, 0 };

    for (Ship* enemy : enemyShips) 
    {
        Ship* target = FindNearestPlayerShip(enemy);
        if (target == nullptr) 
        {
            break;
        }

        int dist = CalculateDistance(enemy->GetX(), enemy->GetY(), target->GetX(), target->GetY());

        // If a player ship is within weapon range, open fire
        if (dist <= enemy->GetWeapon().GetRange()) 
        {
            FireWeapon(enemy, target);
            turnLog += "\n[ENEMY] " + lastMessage;
            RemoveDestroyedShips();
            SyncGrid();
        }
        // Otherwise, advance step-by-step toward the nearest player ship
        else {
            bool moved = false;
            for (int step = 0; step < enemy->GetMoveRange(); ++step) 
            {
                int currentDist = CalculateDistance(enemy->GetX(), enemy->GetY(), target->GetX(), target->GetY());
                int bestX = enemy->GetX();
                int bestY = enemy->GetY();
                int bestDist = currentDist;

                for (int dir = 0; dir < 4; ++dir) {
                    int nextX = enemy->GetX() + dx[dir];
                    int nextY = enemy->GetY() + dy[dir];

                    // Open space ('.') guarantees in-bounds and no asteroid
                    if (sector.GetTile(nextX, nextY) == '.' && !IsTileOccupied(nextX, nextY)) 
                    {
                        int candidateDist = CalculateDistance(nextX, nextY, target->GetX(), target->GetY());
                        if (candidateDist < bestDist) 
                        {
                            bestDist = candidateDist;
                            bestX = nextX;
                            bestY = nextY;
                        }
                    }
                }

                if (bestX != enemy->GetX() || bestY != enemy->GetY()) 
                {
                    enemy->SetPosition(bestX, bestY);
                    moved = true;
                    SyncGrid();
                }
                else 
                {
                    break; // Path blocked by asteroids or ships
                }
            }

            if (moved) {
                turnLog += "\n[ENEMY] " + enemy->GetName() + " advanced to "
                    + FormatCoord(enemy->GetX(), enemy->GetY()) + ".";
            }
            else {
                turnLog += "\n[ENEMY] " + enemy->GetName() + " held position (path blocked).";
            }
        }
    }

    lastMessage = turnLog;
}

bool GameManager::HasLivingShips(bool playerTeam) const
{
    for (const Ship* ship : ships)
    {
        if (ship->IsPlayer() == playerTeam && !ship->IsDestroyed())
        {
            return true;
        }
    }
    return false;
}

bool GameManager::CheckBattleOutcome()
{
    if (!HasLivingShips(true))
    {
        RenderBattlefield();
        std::cout << "\n====================================\n";
        std::cout << "  DEFEAT! Your fleet was destroyed on Wave " << currentWave << ".\n";
        std::cout << "  You survived " << currentTurn << " turns.\n";
        std::cout << "====================================\n";
        std::cout << "Press Enter to return to the main menu...";
        std::string pause;
        std::getline(std::cin, pause);
        system("cls");
        return true;
    }

    if (!HasLivingShips(false))
    {
        if (currentWave < maxWaves)
        {
            currentWave++;

            // Recharge surviving player ships' shields between waves
            for (Ship* ship : ships)
            {
                if (ship->IsPlayer() && !ship->IsDestroyed())
                {
                    ship->RestoreShields(25);
                }
            }

            SyncGrid();
            SpawnEnemyWave(currentWave);
            SyncGrid();

            lastMessage = "WAVE " + std::to_string(currentWave - 1)
                + " CLEARED! Surviving ships recharged +25 shields. Wave "
                + std::to_string(currentWave) + "/" + std::to_string(maxWaves) + " incoming!";
            return false;
        }

        RenderBattlefield();
        std::cout << "\n====================================\n";
        std::cout << "  VICTORY! All " << maxWaves << " enemy waves defeated!\n";
        std::cout << "  Sector cleared in " << currentTurn << " turns.\n";
        std::cout << "====================================\n";
        std::cout << "Press Enter to return to the main menu...";
        std::string pause;
        std::getline(std::cin, pause);
        system("cls");
        return true;
    }

    return false;
}

void GameManager::RunBattleLoop()
{
    bool inBattle = true;
    currentTurn = 1;
    lastMessage = "Wave 1/" + std::to_string(maxWaves) + " detected: Enemy Recon Patrol incoming!";

    while (inBattle)
    {
        if (!HandlePlayerTurn())
        {
            inBattle = false;
            continue;
        }

        if (CheckBattleOutcome())
        {
            inBattle = false;
            continue;
        }

        HandleEnemyTurn();

        if (CheckBattleOutcome())
        {
            inBattle = false;
            continue;
        }

        currentTurn++;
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