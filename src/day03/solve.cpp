#include "solve.h"

#include <algorithm>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace day03
{
    std::vector<std::pair<int, int>> get_coordinates(std::string_view input)
    {
        std::vector<std::pair<int, int>> coords;
        int y = 0;
        std::istringstream iss(std::string(input), std::ios_base::in);
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty())
            {
                continue;
            }
            int x = 0;
            for (char c : line)
            {
                if (c == '#')
                {
                    // std::cout << "found # at x=" << x << "y=" << y << std::endl;
                    coords.emplace_back(x, y);
                }
                x+=1;
            }
            y+= 1;
        }
        return coords;
    }

    int Day03Solver::part1(std::string_view input)
    {
        auto coords = get_coordinates(input);
        int square_count = 0;

        // Loop through all unique pairs of coordinates (i.e. we don't double count (p, q) and (q, p))
        for (auto p = coords.begin(); p != coords.end(); ++p)
        {
            const auto& [x1, y1] = *p;
            for (const auto& [x2, y2] : std::ranges::subrange(p + 1, coords.end()))
            {
                // To form a square, they need to be at the same height
                if (y1 == y2)
                {
                    // p--q
                    // |  |  <- height==width
                    // r--s
                    const int width = x2 - x1;
                    const auto r = std::make_pair(x1, y1 + width);
                    const auto s = std::make_pair(x2, y1 + width);
                    bool contains_all = std::ranges::contains(coords, r) && std::ranges::contains(coords, s);
                    if (contains_all)
                    {
                        // std::cout << "Square with: (" << r.first << "," << r.second << ") and (" << s.first << "," << s.second << ")" << std::endl;
                    }
                    square_count += contains_all ? 1 : 0;
                }
            }
        }
        return square_count;
    }

    int Day03Solver::part2(std::string_view input)
    {
        // TODO: to optimze this we should put the coordinates in a hashmap for quick lookup
        auto coords = get_coordinates(input);
        int square_count = 0;

        // Loop through all unique pairs of coordinates (i.e. we don't double count (p, q) and (q, p))
        for (auto p = coords.begin(); p != coords.end(); ++p)
        {
            const auto& [x1, y1] = *p;
            for (const auto& [x2, y2] : std::ranges::subrange(p + 1, coords.end()))
            {
                // p--q
                // |  |  <- height==width
                // r--s
                const int dx = x2 - x1;
                const int dy = y2 - y1;

                // To get unique squares, we limit to square that are rotated clockwise by less than 90 degrees, which
                // corresponds to where dx > 0 and dy >= 0. By our way of looping we'll never have dy < 0.
                if (dx <= 0)
                {
                    continue;
                }
                const auto r = std::make_pair(x1 - dy, y1 + dx);
                const auto s = std::make_pair(x1 - dy + dx, y1 + dx + dy);
                bool contains_all = std::ranges::contains(coords, r) && std::ranges::contains(coords, s);
                if (contains_all)
                {
                    //std::cout << "Square with: (" << x1 << "," << y1 << ") and (" << x2 << "," << y2 << ") and (" << r.first << "," << r.second << ") and (" << s.first << "," << s.second << ")" << std::endl;
                }
                square_count += contains_all ? 1 : 0;

            }
        }
        return square_count;
    }
}
