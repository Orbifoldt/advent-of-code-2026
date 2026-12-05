
#include <iostream>
#include <print>
#include <string>

#include "common/input.h"
#include "day01/solve.h"
#include "day02/solve.h"
#include "day03/solve.h"
// <<Add new day includes above this line>>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::println("Usage: {} {{{{DAY_NUMBER}}}}", argv[0]);
    }
    int day_number = std::stoi(argv[1]);
    std::println("Solution for day {}", day_number);
    std::string input = read_input(day_number);

    switch (day_number)
    {
    case 1:
        std::cout << "Part 1: " << day01::part1(input) << '\n';
        std::cout << "Part 2: " << day01::part2(input) << '\n';
        break;
    case 2:
        std::cout << "Part 1: " << day02::part1(input) << '\n';
        std::cout << "Part 2: " << day02::part2(input) << '\n';
        break;
    case 3:
        std::cout << "Part 1: " << day03::part1(input) << '\n';
        std::cout << "Part 2: " << day03::part2(input) << '\n';
        break;
    // <<Add new day cases above this line>>
    default:
        std::cerr << "Day not implemented\n";
        return 1;
    }

    return 0;
}
