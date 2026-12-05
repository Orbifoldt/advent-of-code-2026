#ifndef AOC2026_CPP_SOLVER_H
#define AOC2026_CPP_SOLVER_H
#include <string_view>

class Solver
{
public:
    virtual ~Solver() = default;

    virtual int part1(std::string_view input) = 0;
    virtual int part2(std::string_view input) = 0;
};

#endif //AOC2026_CPP_SOLVER_H
