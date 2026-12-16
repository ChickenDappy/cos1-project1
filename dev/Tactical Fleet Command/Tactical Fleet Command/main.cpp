#include <iostream>
#include <stdexcept>
#include "GameManager.h"

int main()
{
    try
    {
        GameManager game;
        game.Run();
    }
    catch (const std::runtime_error& e)
    {
        std::cout << "\nExiting: " << e.what() << "\n";
    }

    return 0;
}
