#ifndef AOC2026_CPP_SOLVE_H
#define AOC2026_CPP_SOLVE_H


#include <string_view>

#include "common/solver.h"

namespace day01
{
    class Day01Solver : public Solver
    {
    public:
        Solution part1(std::string_view input) override;
        Solution part2(std::string_view input) override;
    };
} // day01

#endif //AOC2026_CPP_SOLVE_H
