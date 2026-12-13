#ifndef AOC2026_CPP_DAY09_SOLVE_H
#define AOC2026_CPP_DAY09_SOLVE_H

#include <string_view>

#include "common/solver.h"

namespace day09
{
    class Day09Solver : public Solver
    {
    public:
        Solution part1(std::string_view input) override;
        Solution part2(std::string_view input) override;
    };
} // day09

#endif // AOC2026_CPP_DAY09_SOLVE_H
