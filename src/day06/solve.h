#ifndef AOC2026_CPP_DAY06_SOLVE_H
#define AOC2026_CPP_DAY06_SOLVE_H

#include <string_view>

#include "common/solver.h"

namespace day06
{
    class Day06Solver : public Solver
    {
    public:
        Solution part1(std::string_view input) override;
        Solution part2(std::string_view input) override;
    };
} // day06

#endif // AOC2026_CPP_DAY06_SOLVE_H
