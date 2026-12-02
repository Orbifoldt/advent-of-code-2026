#include "input.h"

#include <format>
#include <string>
#include <iostream>
#include <fstream>

std::string read_input(int day_number)
{
    // Create filename string with day number with optional zero prepended
    std::string filename = std::format("../../../inputs/day{:02}.txt", day_number);

    // Read file
    std::string inputTxt;
    std::ifstream fileReader(filename);  // Is auto closed (RAII)
    if (fileReader.fail())
    {
        std::cerr << "Error reading file " << filename << "\n";
        return {};
    }
    std::string line;
    while (getline(fileReader, line))
    {
        inputTxt += line + "\n";
    }

    return inputTxt;
}