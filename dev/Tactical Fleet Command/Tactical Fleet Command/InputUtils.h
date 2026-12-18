#pragma once
#include <string>

namespace InputUtils
{
    int GetValidatedInt(const std::string& prompt, int minVal, int maxVal);
    bool GetValidatedCoordinate(const std::string& prompt, int& outX, int& outY);
    std::string FormatCoord(int x, int y);
}