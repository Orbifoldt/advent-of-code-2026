#include "solve.h"

#include <iostream>
#include <map>
#include <sstream>
#include <vector>
#include <algorithm>

namespace day01
{
    static std::vector<std::pair<int, int>> sort_into_frequency_pairs(std::string_view input)
    {
        // Load data into a frequency count map
        std::map<int, int> entry_counts;
        std::istringstream iss(std::string(input), std::ios_base::in);
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty())
            {
                continue;
            }
            int value = std::stoi(line);
            entry_counts[value]++;
        }

        // Sort it by value into a vec of pairs
        std::vector<std::pair<int, int>> sorted(entry_counts.begin(), entry_counts.end());
        std::ranges::sort(sorted,
                          [](const std::pair<int, int>& lhs, const std::pair<int, int>& rhs)
                          {
                              return lhs.second > rhs.second;
                          }
        );
        return sorted;
    }

    Solver::Solution Day01Solver::part1(std::string_view input)
    {
        const std::vector<std::pair<int, int>> sorted = sort_into_frequency_pairs(input);
        const int answer = sorted[0].first * sorted[1].first * sorted[2].first;
        return answer;
    }

    Solver::Solution Day01Solver::part2(std::string_view input)
    {
        const std::vector<std::pair<int, int>> sorted = sort_into_frequency_pairs(input);
        const int answer = sorted.end()[-1].first * sorted.end()[-2].first * sorted.end()[-3].first;
        return answer;
    }
}
