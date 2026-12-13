#pragma once

namespace ConsoleColor
{
    enum Color
    {
        Default = 7,
        DarkGray = 8,
        Green = 10,
        Cyan = 11,
        Red = 12,
        Yellow = 14,
        White = 15
    };

    void Set(Color color);
    void Reset();
}