#ifndef AOC2026_CPP_DAY11_SOLVE_H
#define AOC2026_CPP_DAY11_SOLVE_H

#include <string_view>

#include "common/solver.h"

namespace day11
{
    class Day11Solver : public Solver
    {
    public:
        Solution part1(std::string_view input) override;
        Solution part2(std::string_view input) override;
    };
} // day11

#endif // AOC2026_CPP_DAY11_SOLVE_H
