
#include <chrono>
#include <iostream>
#include <print>
#include <string>
#include <memory>

#include "common/input.h"
#include "day01/solve.h"
#include "day02/solve.h"
#include "day03/solve.h"
#include "day04/solve.h"
#include "day05/solve.h"
// <<Add new day includes above this line>>

int main(const int argc, char** argv)
{
    if (argc < 2)
    {
        std::println("Usage: {} {{{{DAY_NUMBER}}}}", argv[0]);
    }
    int day_number = std::stoi(argv[1]);
    std::println("# Solution for day {}\n", day_number);
    const std::string input = read_input(day_number);

    std::unique_ptr<Solver> solver;
    switch (day_number)
    {
    case 1:
        solver = std::make_unique<day01::Day01Solver>();
        break;
    case 2:
        solver = std::make_unique<day02::Day02Solver>();
        break;
    case 3:
        solver = std::make_unique<day03::Day03Solver>();
        break;
    case 4:
        solver = std::make_unique<day04::Day04Solver>();
        break;
    case 5:
        solver = std::make_unique<day05::Day05Solver>();
        break;
    // <<Add new day cases above this line>>
    default:
        std::cerr << "Day not implemented\n";
        return 1;
    }

    auto t = std::chrono::high_resolution_clock::now();
    std::cout << "Part 1: " << solver->part1(input) << '\n';
    std::chrono::duration<double, std::milli> duration = std::chrono::high_resolution_clock::now() - t;
    std::cout << " >> Execution time: " << duration.count() << "ms\n";
    t = std::chrono::high_resolution_clock::now();
    std::cout << "\nPart 2: " << solver->part2(input) << '\n';
    duration = std::chrono::high_resolution_clock::now() - t;
    std::cout << " >> Execution time: " << duration.count() << "ms\n";
    return 0;
}
