#ifndef AOC2026_CPP_DAY04_SOLVE_H
#define AOC2026_CPP_DAY04_SOLVE_H

#include <span>
#include <string_view>

#include "common/solver.h"

namespace day04
{
    class Day04Solver : public Solver
    {
    public:
        Solution part1(std::string_view input) override;
        Solution part2(std::string_view input) override;
    };
} // day04

#endif // AOC2026_CPP_DAY04_SOLVE_H
