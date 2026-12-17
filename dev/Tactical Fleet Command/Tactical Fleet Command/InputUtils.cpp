#include "InputUtils.h"
#include <iostream>
#include <stdexcept>
#include <cctype>

namespace InputUtils
{
    int GetValidatedInt(const std::string& prompt, int minVal, int maxVal)
    {
        while (true)
        {
            std::cout << prompt;
            std::string input;

            if (!std::getline(std::cin, input))
            {
                throw std::runtime_error("Input stream closed.");
            }

            try
            {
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

    bool GetValidatedCoordinate(const std::string& prompt, int& outX, int& outY)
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

    std::string FormatCoord(int x, int y)
    {
        char col = static_cast<char>('A' + x);
        return std::string(1, col) + std::to_string(y + 1);
    }
}