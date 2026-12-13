#include "solve.h"

#include <algorithm>
#include <ios>
#include <iostream>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <vector>

namespace day04
{
    static bool matches(std::span<const char> v, std::span<const char> w)
    {
        // NB: zip only runs till length of the shortest of v and w, like we'd want
        return std::ranges::all_of(std::views::zip(v, w), [](const auto& pair)
        {
            const auto& [a, b] = pair;
            return a == '?' || b == '?' || a == b;
        });
    }

    static int shortest_substring_for_barcode(std::span<const char> barcode)
    {
        for (std::size_t n = 1; n < barcode.size(); ++n)
        {
            // Take some initial slice, we'll then mutate this one with more specific values when comparing the rest
            auto v = std::vector(barcode.begin(), barcode.begin() + n);

            bool it_works = true;
            for (std::size_t i = n; i < barcode.size(); i += n)
            {
                const auto max_length = std::min(n, barcode.size() - i);
                const auto w = barcode.subspan(i, max_length);
                if (not matches(v, w))
                {
                    it_works = false;
                    break;
                }

                // Update v with the more specific entries (if any) in w
                // WTF is a forwarding reference? Seems I need to handle both Lvalues and Rvalues (e.g. temporary)
                for (auto&& [a, b] : std::views::zip(v, w))
                {
                    if (a == '?' && b != '?')
                    {
                        a = b;
                    }
                }
            }
            if (it_works)
            {
                return n;
            }
        }
        return barcode.size();
    }

    Solver::Solution Day04Solver::part1(const std::string_view input)
    {
        std::istringstream iss(std::string(input), std::ios_base::in);
        int sum = 0;
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty()) continue;

            // std::cout << "'" << line << "' takes " << shortest_substring_for_barcode(line) << std::endl;
            sum += shortest_substring_for_barcode(line);
        }

        return sum;
    }

    Solver::Solution Day04Solver::part2(std::string_view input)
    {
        auto copy_input = std::string(input);
        std::erase(copy_input, '\n');
        return shortest_substring_for_barcode(copy_input);
    }
}
