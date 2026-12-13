#ifndef AOC2026_CPP_DAY02_SOLVE_H
#define AOC2026_CPP_DAY02_SOLVE_H

#include <string_view>

#include "common/solver.h"

namespace day02
{
    class Day02Solver : public Solver
    {
    public:
        Solution part1(std::string_view input) override;
        Solution part2(std::string_view input) override;
    };
} // day02

#endif // AOC2026_CPP_DAY02_SOLVE_H
