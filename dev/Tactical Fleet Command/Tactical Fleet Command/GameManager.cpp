#include "GameManager.h"
#include "ShipClasses.h"
#include "ConsoleColor.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <queue>
#include <fstream>
#include <sstream>
#include <utility>

namespace
{
    int ParseStrictInt(const std::string& text)
    {
        if (text.empty())
        {
            throw std::invalid_argument("Empty numeric field.");
        }

        size_t pos = 0;
        int value = std::stoi(text, &pos);

        if (pos != text.length())
        {
            throw std::invalid_argument("Trailing characters in numeric field.");
        }

        return value;
    }
}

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

        if (!std::getline(std::cin, input))
        {
            throw std::runtime_error("Input stream closed.");
        }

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
    while (true)
    {
        std::cout << prompt;
        std::string input;

        if (!std::getline(std::cin, input))
        {
            throw std::runtime_error("Input stream closed.");
        }

        // Allow the player to cancel out of a move
        if (input == "X" || input == "x")
        {
            return false;
        }

        try
        {
            if (input.length() < 2 || input.length() > 3)
            {
                throw std::invalid_argument("Invalid length.");
            }

            char colChar = static_cast<char>(std::toupper(static_cast<unsigned char>(input[0])));
            if (colChar < 'A' || colChar > 'J')
            {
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
            std::cout << "Invalid coordinate. Enter a column (A-J) and row (1-10) like B4 or J10, or 'X' to cancel.\n";
        }
    }
}

void GameManager::SyncGrid()
{
    sector.ClearGrid();

    // Wave-specific asteroid fields (keeps spawn lanes A-B and I-J clear)
    std::vector<std::pair<int, int>> asteroids;

    if (currentWave == 1)
    {
        // Wave 1: Scattered Belt (8 asteroids - center cover + flank lanes)
        asteroids = {
            { 4, 1 },{ 5, 1 },
            { 3, 4 },{ 4, 4 },
            { 5, 5 },{ 6, 5 },
            { 4, 8 },{ 5, 8 }
        };
    }
    else if (currentWave == 2)
    {
        // Wave 2: Twin Ridges (10 asteroids - forces center gap or outer flanks)
        asteroids = {
            { 4, 1 },{ 4, 2 },{ 4, 3 },
            { 5, 6 },{ 5, 7 },{ 5, 8 },
            { 2, 4 },{ 2, 5 },
            { 7, 4 },{ 7, 5 }
        };
    }
    else
    {
        // Wave 3: Debris Field (12 asteroids - tight tactical corridors)
        asteroids = {
            { 3, 1 },{ 6, 1 },
            { 4, 2 },{ 5, 2 },
            { 2, 4 },{ 7, 4 },
            { 4, 5 },{ 5, 5 },
            { 2, 6 },{ 7, 6 },
            { 3, 8 },{ 6, 8 }
        };
    }

    for (const auto& pos : asteroids)
    {
        sector.SetTile(pos.first, pos.second, '#');
    }

    // Place living ships on top of the grid (nudge off any new wave asteroid)
    for (Ship* ship : ships)
    {
        if (ship != nullptr && !ship->IsDestroyed())
        {
            if (sector.GetTile(ship->GetX(), ship->GetY()) == '#')
            {
                int safeX = ship->GetX();
                int safeY = ship->GetY();
                if (FindOpenSpawnTile(safeX, safeY, safeX, safeY))
                {
                    ship->SetPosition(safeX, safeY);
                }
            }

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

int GameManager::CalculatePathDistance(int startX, int startY, int targetX, int targetY) const
{
    if (startX == targetX && startY == targetY)
    {
        return 0;
    }

    std::vector<std::vector<int>> dist(10, std::vector<int>(10, -1));
    std::queue<std::pair<int, int>> q;

    dist[startY][startX] = 0;
    q.push({ startX, startY });

    const int dx[4] = { 0, 0, -1, 1 };
    const int dy[4] = { -1, 1, 0, 0 };

    while (!q.empty())
    {
        auto current = q.front();
        q.pop();

        int cx = current.first;
        int cy = current.second;

        for (int dir = 0; dir < 4; ++dir)
        {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];

            // Open space ('.') guarantees in-bounds and no asteroid
            if (sector.GetTile(nx, ny) == '.' && !IsTileOccupied(nx, ny) && dist[ny][nx] == -1)
            {
                dist[ny][nx] = dist[cy][cx] + 1;
                if (nx == targetX && ny == targetY)
                {
                    return dist[ny][nx];
                }
                q.push({ nx, ny });
            }
        }
    }

    return -1; // No valid path (completely boxed in)
}

bool GameManager::TryMoveShip(Ship* ship, int targetX, int targetY)
{
    std::string targetLabel = FormatCoord(targetX, targetY);

    if (ship->GetX() == targetX && ship->GetY() == targetY)
    {
        lastMessage = "Move rejected: " + ship->GetName() + " is already at " + targetLabel + ".";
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

    int pathDistance = CalculatePathDistance(ship->GetX(), ship->GetY(), targetX, targetY);

    if (pathDistance == -1)
    {
        lastMessage = "Move rejected: no clear flight path to " + targetLabel + ".";
        return false;
    }

    if (pathDistance > ship->GetMoveRange())
    {
        lastMessage = "Move rejected: route to " + targetLabel + " takes "
            + std::to_string(pathDistance) + " steps (max range: "
            + std::to_string(ship->GetMoveRange()) + ").";
        return false;
    }

    ship->SetPosition(targetX, targetY);
    lastMessage = ship->GetName() + " moved to " + targetLabel
        + " (" + std::to_string(pathDistance) + " steps).";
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

    for (Ship* ship : GetLivingShips(false))
    {
        int dist = CalculateDistance(attacker->GetX(), attacker->GetY(), ship->GetX(), ship->GetY());
        if (dist <= weaponRange)
        {
            targetsInRange.push_back(ship);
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
    std::vector<Ship*> playerShips = GetLivingShips(true);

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
            std::cout << "5. Save Battle\n";
            std::cout << "6. Retreat to Main Menu\n";

            int action = GetValidatedInt("Select action (1-6): ", 1, 6);

            switch (action)
            {
            case 1:
            {
                RenderBattlefield();
                int targetX = 0;
                int targetY = 0;
                if (GetValidatedCoordinate("\nEnter target coordinate (e.g., B4) or 'X' to cancel: ", targetX, targetY))
                {
                    if (TryMoveShip(selectedShip, targetX, targetY))
                    {
                        turnComplete = true;
                    }
                }
                else
                {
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
                SaveBattleState();
                break;
            case 6:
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

    for (Ship* ship : GetLivingShips(true))
    {
        int dist = CalculateDistance(enemy->GetX(), enemy->GetY(), ship->GetX(), ship->GetY());
        if (nearest == nullptr || dist < minDist)
        {
            nearest = ship;
            minDist = dist;
        }
    }

    return nearest;
}

bool GameManager::MoveEnemyTowardTarget(Ship* enemy, const Ship* target)
{
    const int dx[4] = { 0, 0, -1, 1 };
    const int dy[4] = { -1, 1, 0, 0 };
    bool moved = false;

    for (int step = 0; step < enemy->GetMoveRange(); ++step)
    {
        int bestX = enemy->GetX();
        int bestY = enemy->GetY();
        int bestDist = CalculateDistance(enemy->GetX(), enemy->GetY(), target->GetX(), target->GetY());

        for (int dir = 0; dir < 4; ++dir)
        {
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

    return moved;
}

void GameManager::HandleEnemyTurn()
{
    SyncGrid();

    std::vector<Ship*> enemyShips = GetLivingShips(false);
    if (enemyShips.empty())
    {
        return;
    }

    // Preserve the player's action message so both turns appear in the status banner
    std::string turnLog = lastMessage;

    for (Ship* enemy : enemyShips)
    {
        Ship* target = FindNearestPlayerShip(enemy);
        if (target == nullptr)
        {
            break;
        }

        int dist = CalculateDistance(enemy->GetX(), enemy->GetY(), target->GetX(), target->GetY());

        if (dist <= enemy->GetWeapon().GetRange())
        {
            FireWeapon(enemy, target);
            turnLog += "\n[ENEMY] " + lastMessage;
            RemoveDestroyedShips();
            SyncGrid();
        }
        else if (MoveEnemyTowardTarget(enemy, target))
        {
            turnLog += "\n[ENEMY] " + enemy->GetName() + " advanced to "
                + FormatCoord(enemy->GetX(), enemy->GetY()) + ".";
        }
        else
        {
            turnLog += "\n[ENEMY] " + enemy->GetName() + " held position (path blocked).";
        }
    }

    lastMessage = turnLog;
}

std::vector<Ship*> GameManager::GetLivingShips(bool playerTeam) const
{
    std::vector<Ship*> living;
    for (Ship* ship : ships)
    {
        if (ship->IsPlayer() == playerTeam && !ship->IsDestroyed())
        {
            living.push_back(ship);
        }
    }
    return living;
}

bool GameManager::HasLivingShips(bool playerTeam) const
{
    return !GetLivingShips(playerTeam).empty();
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
            for (Ship* ship : GetLivingShips(true))
            {
                ship->RestoreShields(25);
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

void GameManager::ShowHowToPlay() 
{
    std::cout << "\n=== HOW TO PLAY ===\n";
    std::cout << "Command your fleet across the 2D sector grid using coordinates (A-J, 1-10).\n";
    std::cout << "Avoid asteroids (#), maneuver into range, and destroy all enemy ships (E).\n\n";
}

void GameManager::ShowMainMenu()
{
    std::cout << "\n=== TACTICAL FLEET COMMAND ===\n";
    std::cout << "1. Start New Campaign\n";
    std::cout << "2. Load Saved Battle\n";
    std::cout << "3. How to Play\n";
    std::cout << "4. Exit\n";

    int choice = GetValidatedInt("Select an option (1-4): ", 1, 4);

    switch (choice)
    {
    case 1:
        StartNewCampaign();
        break;
    case 2:
        if (LoadBattleState())
        {
            RunBattleLoop();
        }
        break;
    case 3:
        ShowHowToPlay();
        break;
    case 4:
        isRunning = false;
        std::cout << "Exiting Tactical Fleet Command.\n";
        break;
    }
}

void GameManager::Run() 
{
    while (isRunning) 
    {
        ShowMainMenu();
    }
}

bool GameManager::SaveBattleState(const std::string& filename)
{
    std::ofstream outFile(filename);
    if (!outFile.is_open())
    {
        lastMessage = "Error: Could not open save file for writing.";
        return false;
    }

    outFile << "TFC_SAVE_V1\n";
    outFile << "WAVE|" << currentWave << "|" << maxWaves << "\n";
    outFile << "TURN|" << currentTurn << "\n";

    std::vector<Ship*> livingShips;
    for (Ship* ship : ships)
    {
        if (ship != nullptr && !ship->IsDestroyed())
        {
            livingShips.push_back(ship);
        }
    }

    outFile << "SHIPS|" << livingShips.size() << "\n";

    for (const Ship* ship : livingShips)
    {
        outFile << ship->GetShipClass() << "|"
            << (ship->IsPlayer() ? 1 : 0) << "|"
            << ship->GetName() << "|"
            << ship->GetX() << "|"
            << ship->GetY() << "|"
            << ship->GetHullHP() << "|"
            << ship->GetShields() << "\n";
    }

    if (!outFile.good())
    {
        lastMessage = "Error: Failed while writing save data.";
        return false;
    }

    lastMessage = "Battle saved to " + filename + ".";
    return true;
}

bool GameManager::LoadBattleState(const std::string& filename)
{
    std::ifstream inFile(filename);
    if (!inFile.is_open())
    {
        std::cout << "\nNo saved battle found (" << filename << ").\n";
        return false;
    }

    std::vector<Ship*> loadedShips;

    try
    {
        std::string line;

        // 1. Validate save header
        if (!std::getline(inFile, line) || line != "TFC_SAVE_V1")
        {
            throw std::runtime_error("Invalid or unsupported save header.");
        }

        // Helper to split a pipe-delimited line
        auto splitLine = [](const std::string& raw) -> std::vector<std::string>
        {
            std::vector<std::string> parts;
            std::stringstream ss(raw);
            std::string item;
            while (std::getline(ss, item, '|'))
            {
                parts.push_back(item);
            }
            return parts;
        };

        // 2. Parse WAVE|currentWave|maxWaves
        if (!std::getline(inFile, line))
        {
            throw std::runtime_error("Missing wave data.");
        }
        auto waveParts = splitLine(line);
        if (waveParts.size() != 3 || waveParts[0] != "WAVE")
        {
            throw std::runtime_error("Malformed wave line.");
        }
        int loadedWave = ParseStrictInt(waveParts[1]);
        int loadedMaxWaves = ParseStrictInt(waveParts[2]);
        if (loadedMaxWaves < 1 || loadedWave < 1 || loadedWave > loadedMaxWaves)
        {
            throw std::runtime_error("Wave values out of valid range.");
        }

        // 3. Parse TURN|currentTurn
        if (!std::getline(inFile, line))
        {
            throw std::runtime_error("Missing turn data.");
        }
        auto turnParts = splitLine(line);
        if (turnParts.size() != 2 || turnParts[0] != "TURN")
        {
            throw std::runtime_error("Malformed turn line.");
        }
        int loadedTurn = ParseStrictInt(turnParts[1]);
        if (loadedTurn < 1)
        {
            throw std::runtime_error("Turn number must be at least 1.");
        }

        // 4. Parse SHIPS|count
        if (!std::getline(inFile, line))
        {
            throw std::runtime_error("Missing ship count.");
        }
        auto countParts = splitLine(line);
        if (countParts.size() != 2 || countParts[0] != "SHIPS")
        {
            throw std::runtime_error("Malformed ship count line.");
        }
        int shipCount = ParseStrictInt(countParts[1]);
        if (shipCount < 2 || shipCount > 20)
        {
            throw std::runtime_error("Ship count out of valid range.");
        }

        // 5. Parse each ship and validate coordinates / overlap
        bool occupied[10][10] = {};
        bool hasPlayer = false;
        bool hasEnemy = false;

        for (int i = 0; i < shipCount; ++i)
        {
            if (!std::getline(inFile, line))
            {
                throw std::runtime_error("Unexpected end of file while reading ships.");
            }

            auto parts = splitLine(line);
            if (parts.size() != 7)
            {
                throw std::runtime_error("Malformed ship entry.");
            }

            const std::string& shipClass = parts[0];
            int teamFlag = ParseStrictInt(parts[1]);
            const std::string& shipName = parts[2];
            int x = ParseStrictInt(parts[3]);
            int y = ParseStrictInt(parts[4]);
            int hp = ParseStrictInt(parts[5]);
            int shieldVal = ParseStrictInt(parts[6]);

            if ((teamFlag != 0 && teamFlag != 1) || shipName.empty())
            {
                throw std::runtime_error("Invalid ship team or name.");
            }

            if (!sector.IsValidPosition(x, y) || occupied[y][x])
            {
                throw std::runtime_error("Ship coordinate out of bounds or overlapping.");
            }

            if (hp <= 0 || shieldVal < 0)
            {
                throw std::runtime_error("Invalid hull HP or shield value.");
            }

            bool isPlayerTeam = (teamFlag == 1);
            Ship* newShip = nullptr;

            // Match your exact subclass constructor signatures here:
            if (shipClass == "Interceptor")
            {
                newShip = new Interceptor(shipName, isPlayerTeam, x, y);
            }
            else if (shipClass == "Destroyer")
            {
                newShip = new Destroyer(shipName, isPlayerTeam, x, y);
            }
            else if (shipClass == "Cruiser")
            {
                newShip = new Cruiser(shipName, isPlayerTeam, x, y);
            }
            else
            {
                throw std::runtime_error("Unknown ship class: " + shipClass);
            }

            newShip->SetHullHP(hp);
            newShip->SetShields(shieldVal);
            loadedShips.push_back(newShip);
            occupied[y][x] = true;

            if (isPlayerTeam)
            {
                hasPlayer = true;
            }
            else
            {
                hasEnemy = true;
            }
        }

        if (!hasPlayer || !hasEnemy)
        {
            throw std::runtime_error("Save file must contain both player and enemy ships.");
        }

        // 6. Commit loaded state only after everything validates cleanly
        ClearShips();
        ships = std::move(loadedShips);
        currentWave = loadedWave;
        maxWaves = loadedMaxWaves;
        currentTurn = loadedTurn;
        lastMessage = "Saved battle loaded (Wave " + std::to_string(currentWave) +
            ", Turn " + std::to_string(currentTurn) + ").";
        SyncGrid();
        return true;
    }
    catch (const std::exception& e)
    {
        // Clean up any ships allocated before the error
        for (Ship* ship : loadedShips)
        {
            delete ship;
        }
        loadedShips.clear();

        std::cout << "\nFailed to load save file (corrupted or invalid data): "
            << e.what() << "\n";
        return false;
    }
}