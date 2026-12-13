#include "ConsoleColor.h"
#include <windows.h>

namespace ConsoleColor
{
    void Set(Color color)
    {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(hConsole, static_cast<WORD>(color));
    }

    void Reset()
    {
        Set(Default);
    }
}