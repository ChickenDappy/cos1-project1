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

    int GetValidatedInt(const std::string& prompt, int minVal, int maxVal);
    void ShowMainMenu();
    void StartNewCampaign();
    void ShowHowToPlay();
    void ClearShips();
    void SyncGrid();

public:
    GameManager();
    ~GameManager();

    void Run();
};