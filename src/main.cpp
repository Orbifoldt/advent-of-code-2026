#include <chrono>
#include <iostream>
#include <memory>
#include <print>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "common/input.h"
#include "day01/solve.h"
#include "day02/solve.h"
#include "day03/solve.h"
#include "day04/solve.h"
#include "day05/solve.h"
#include "day06/solve.h"
#include "day07/solve.h"
#include "day08/solve.h"
#include "day09/solve.h"
#include "day10/solve.h"
#include "day11/solve.h"
#include "day12/solve.h"
// <<Add new day includes above this line>>

static void print_result(const Solver::Solution& result)
{
    std::visit([](const auto& value) { std::cout << value << '\n'; }, result);
}

static void run_day(int day_number, Solver& solver)
{
    std::println("\n# Solution for day {}\n", day_number);
    const std::string input = read_input(day_number);

    auto t = std::chrono::high_resolution_clock::now();
    std::cout << "Part 1: ";
    print_result(solver.part1(input));
    std::chrono::duration<double, std::milli> duration = std::chrono::high_resolution_clock::now() - t;
    std::cout << " >> Execution time: " << duration.count() << "ms\n";
    t = std::chrono::high_resolution_clock::now();
    std::cout << "\nPart 2: ";
    print_result(solver.part2(input));
    duration = std::chrono::high_resolution_clock::now() - t;
    std::cout << " >> Execution time: " << duration.count() << "ms\n\n";
}

int main(const int argc, char** argv)
{
    if (argc < 2)
    {
        std::println("Usage: {} DAY_NUMBER|all", argv[0]);
        return 1;
    }
    const std::string day_arg = argv[1];

    std::vector<std::unique_ptr<Solver>> solvers(30);
    solvers[1] = std::make_unique<day01::Day01Solver>();
    solvers[2] = std::make_unique<day02::Day02Solver>();
    solvers[3] = std::make_unique<day03::Day03Solver>();
    solvers[4] = std::make_unique<day04::Day04Solver>();
    solvers[5] = std::make_unique<day05::Day05Solver>();
    solvers[6] = std::make_unique<day06::Day06Solver>();
    solvers[7] = std::make_unique<day07::Day07Solver>();
    solvers[8] = std::make_unique<day08::Day08Solver>();
    solvers[9] = std::make_unique<day09::Day09Solver>();
    solvers[10] = std::make_unique<day10::Day10Solver>();
    solvers[11] = std::make_unique<day11::Day11Solver>();
    solvers[12] = std::make_unique<day12::Day12Solver>();
    // <<Add new day solvers above this line>>

    if (day_arg == "all")
    {
        for (int day = 1; day < solvers.size(); ++day)
            if (solvers[day] != nullptr)
                run_day(day, *solvers[day]);
        return 0;
    }

    const int day_number = std::stoi(day_arg);
    run_day(day_number, *solvers[day_number]);
    return 0;
}
