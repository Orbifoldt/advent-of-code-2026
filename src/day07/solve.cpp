#include "solve.h"

#include <iostream>
#include <regex>
#include <sstream>
#include"z3++.h"

namespace day07
{

    const std::regex BETWEEN(R"~((\w+) is between (\w+) and (\w+))~");
    const std::regex TRANSLATION(R"~((\w+) is ([+-]\d+),([[+-]\d+) from (\w+))~");
    const std::regex LOCATION(R"~((\w+) is at (\d+),(\d+))~");

    static void parse_into_z3_solver(std::string_view input, z3::context& c, z3::solver& s)
    {
        std::istringstream iss(std::string(input), std::ios_base::in);
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty())
                continue;

            std::smatch match;
            if (std::regex_search(line, match, BETWEEN))
            {
                // A is between B and C => A = (B+C)/2 => 2A = B + C
                z3::expr ax = c.real_const((match[1].str() + "_x").c_str());
                z3::expr ay = c.real_const((match[1].str() + "_y").c_str());
                z3::expr bx = c.real_const((match[2].str() + "_x").c_str());
                z3::expr by = c.real_const((match[2].str() + "_y").c_str());
                z3::expr cx = c.real_const((match[3].str() + "_x").c_str());
                z3::expr cy = c.real_const((match[3].str() + "_y").c_str());

                s.add(2 * ax == bx + cx);
                s.add(2 * ay == by + cy);
            }
            if (std::regex_search(line, match, TRANSLATION))
            {
                // A is x,y from B => A = B + (x, y)
                z3::expr ax = c.real_const((match[1].str() + "_x").c_str());
                z3::expr ay = c.real_const((match[1].str() + "_y").c_str());
                z3::expr bx = c.real_const((match[4].str() + "_x").c_str());
                z3::expr by = c.real_const((match[4].str() + "_y").c_str());
                z3::expr x = c.real_val(std::stoi(match[2].str()));
                z3::expr y = c.real_val(std::stoi(match[3].str()));

                s.add(ax == bx + x);
                s.add(ay == by + y);
            }
            if (std::regex_search(line, match, LOCATION))
            {
                // A is at x,y => A = (x, y)
                z3::expr ax = c.real_const((match[1].str() + "_x").c_str());
                z3::expr ay = c.real_const((match[1].str() + "_y").c_str());
                z3::expr x = c.real_val(std::stoi(match[2].str()));
                z3::expr y = c.real_val(std::stoi(match[3].str()));

                s.add(ax == x);
                s.add(ay == y);
            }
        }
    }

    static std::string solve(std::string_view input, const std::string& solve_for)
    {

        z3::config cfg;
        cfg.set("auto_config", true);
        z3::context c(cfg);
        z3::solver s(c);
        parse_into_z3_solver(input, c, s);

        if (s.check() != z3::sat)
            throw std::runtime_error("No solution found");
        z3::model m = s.get_model();

        z3::expr shovel_x = c.real_const((solve_for + "_x").c_str());
        z3::expr shovel_y = c.real_const((solve_for + "_y").c_str());

        int x = m.eval(shovel_x).get_numeral_int();
        int y = m.eval(shovel_y).get_numeral_int();

        return std::to_string(x) + "," + std::to_string(y);
    }

    Solver::Solution Day07Solver::part1(const std::string_view input)
    {
        return solve(input, "SHOVEL");
    }

    Solver::Solution Day07Solver::part2(const std::string_view input)
    {
        return solve(input, "X");
    }
}
