#ifndef AOC2026_CPP_SOLVER_H
#define AOC2026_CPP_SOLVER_H
#include <string>
#include <string_view>
#include <variant>

class Solver
{
public:
    using Solution = std::variant<int, std::string>;

    virtual ~Solver() = default;

    virtual Solution part1(std::string_view input) = 0;
    virtual Solution part2(std::string_view input) = 0;
};

#endif //AOC2026_CPP_SOLVER_H
