#include "SectorGrid.h"
#include "ConsoleColor.h"
#include <iostream>
#include <iomanip>

SectorGrid::SectorGrid(int gridWidth, int gridHeight)
    : width(gridWidth), height(gridHeight) 
{
    ClearGrid();
}

void SectorGrid::ClearGrid() 
{
    grid.assign(height, std::vector<char>(width, '.'));
}

void SectorGrid::SetTile(int x, int y, char symbol) 
{
    if (IsValidPosition(x, y)) 
    {
        grid[y][x] = symbol;
    }
}

char SectorGrid::GetTile(int x, int y) const 
{
    if (IsValidPosition(x, y)) 
    {
        return grid[y][x];
    }
    return ' ';
}

bool SectorGrid::IsValidPosition(int x, int y) const 
{
    return x >= 0 && x < width && y >= 0 && y < height;
}

void SectorGrid::Render() const
{
    ConsoleColor::Set(ConsoleColor::White);
    std::cout << "\n    ";
    for (int col = 0; col < width; ++col)
    {
        std::cout << static_cast<char>('A' + col) << " ";
    }
    std::cout << "\n";
    ConsoleColor::Reset();

    for (int row = 0; row < height; ++row)
    {
        ConsoleColor::Set(ConsoleColor::White);
        std::cout << std::setw(2) << (row + 1) << "  ";
        ConsoleColor::Reset();

        for (int col = 0; col < width; ++col)
        {
            char tile = grid[row][col];

            if (tile == 'I' || tile == 'D' || tile == 'C')
            {
                ConsoleColor::Set(ConsoleColor::Cyan);
            }
            else if (tile == 'i' || tile == 'd' || tile == 'c')
            {
                ConsoleColor::Set(ConsoleColor::Red);
            }
            else if (tile == '#')
            {
                ConsoleColor::Set(ConsoleColor::Yellow);
            }
            else
            {
                ConsoleColor::Set(ConsoleColor::DarkGray);
            }

            std::cout << tile << " ";
            ConsoleColor::Reset();
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}