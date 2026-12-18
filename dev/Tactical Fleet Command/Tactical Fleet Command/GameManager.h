#pragma once
#include <vector>
#include <string>
#include "SectorGrid.h"
#include "Ship.h"

class GameManager
{
private:
    SectorGrid sector;
    std::vector<Ship*> ships;
    bool isRunning;
    int currentTurn;
    std::string lastMessage;

    std::vector<Ship*> GetLivingShips(bool playerTeam) const;

    int enemiesDestroyed;
    int totalDamageDealt;
    int totalDamageTaken;

    void ShowMainMenu();
    void StartNewCampaign();
    void ShowHowToPlay();
    void ClearShips();
    void SyncGrid();
    void RenderBattlefield();

    void RunBattleLoop();
    void DisplayFleetStatus() const;
    bool HandlePlayerTurn();
    bool TryMoveShip(Ship* ship, int targetX, int targetY);
    int CalculateDistance(int x1, int y1, int x2, int y2) const;
    int CalculatePathDistance(int startX, int startY, int targetX, int targetY) const;
    bool IsTileOccupied(int x, int y) const;

    bool HandlePlayerAttack(Ship* attacker);
    void FireWeapon(Ship* attacker, Ship* target);
    void RemoveDestroyedShips();

    void HandleEnemyTurn();
    Ship* FindNearestPlayerShip(const Ship* enemy) const;
    bool MoveEnemyTowardTarget(Ship* enemy, const Ship* target);

    bool HasLivingShips(bool playerTeam) const;
    bool CheckBattleOutcome();

    int currentWave;
    int maxWaves;

    bool FindOpenSpawnTile(int preferredX, int preferredY, int& outX, int& outY) const;
    void SpawnEnemyWave(int waveNumber);

    bool SaveBattleState(const std::string& filename = "savegame.txt");
    bool LoadBattleState(const std::string& filename = "savegame.txt");

public:
    GameManager();
    ~GameManager();

    void Run();
};