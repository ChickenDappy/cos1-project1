#pragma once
#include <vector>

class SectorGrid 
{
private:
    int width;
    int height;
    std::vector<std::vector<char>> grid;

public:
    SectorGrid(int gridWidth = 10, int gridHeight = 10);

    void ClearGrid();
    void SetTile(int x, int y, char symbol);
    char GetTile(int x, int y) const;
    bool IsValidPosition(int x, int y) const;
    void Render() const;
};