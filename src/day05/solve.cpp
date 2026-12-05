#include "solve.h"

#include <algorithm>
#include <bitset>
#include <format>
#include <functional>
#include <iostream>
#include <numeric>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <ranges>
#include <unordered_set>

namespace day05
{
    using Operation = std::function<int(int)>;

    Operation appendOp(int digit)
    {
        // if (digit < 0 || digit > 9)
        //     throw std::invalid_argument("digit must be between 0 and 9");
        return [digit](int value) -> int
        {
            return value * 10 + digit;
        };
    }

    Operation multiplyOp(int multiplier)
    {
        return [multiplier](int value) -> int
        {
            return value * multiplier;
        };
    }

    Operation divisionOp(int divisor)
    {
        return [divisor](int value) -> int
        {
            return value / divisor;
        };
    }

    Operation replaceOp(char digit, char replaceWith)
    {
        return [digit, replaceWith](int value) -> int
        {
            auto str = std::to_string(value);
            std::ranges::replace(str, digit, replaceWith);
            return std::stoi(str);
        };
    }

    inline const Operation octalOp = [](int value) -> int
    {
        std::string octal_repr = std::format("{:o}", value);
        return std::stoi(octal_repr);
    };

    inline const Operation backspaceOp = [](int value) -> int
    {
        return value / 10;
    };


    const std::regex APPEND(R"~(\[(\d)\])~");
    const std::regex MULTIPLY(R"~(\[\*(\d)\])~");
    const std::regex DIVIDE(R"~(\[/(\d)\])~");
    const std::regex REPLACE(R"~(\[(\d)->(\d)\])~");
    const std::regex OCTAL(R"~(\[oct\])~");
    const std::regex BACKSPACE(R"~(\[bksp\])~");

    Operation parse_operation(const std::string& input)
    {
        std::smatch match;
        if (std::regex_search(input, match, APPEND))
            return appendOp(std::stoi(match[1].str()));

        if (std::regex_search(input, match, MULTIPLY))
            return multiplyOp(std::stoi(match[1].str()));

        if (std::regex_search(input, match, DIVIDE))
            return divisionOp(std::stoi(match[1].str()));

        if (std::regex_search(input, match, REPLACE))
            return replaceOp(match[1].str()[0], match[2].str()[0]);

        if (std::regex_search(input, match, OCTAL))
            return octalOp;

        if (std::regex_search(input, match, BACKSPACE))
            return backspaceOp;

        std::cout << "Invalid operation" << input << std::endl;
        throw std::invalid_argument("Invalid operation: " + input);
    }

    static std::vector<Operation> parse(const std::string_view input)
    {
        std::stringstream ss((input.data()));
        std::string section;
        std::vector<Operation> ops;

        while (std::getline(ss, section, ' '))
        {
            if (section.empty())
                continue;
            ops.push_back(parse_operation(section));
        }
        return ops;
    }


    int Day05Solver::part1(std::string_view input)
    {
        auto ops = parse(input);

        // Loop through any combination of 0, 1, 2 or 3 operations
        std::set<int> possible_values;
        possible_values.insert(0);
        for (const auto& op : ops)
            possible_values.insert(op(0));
        for (const auto& [a, b] : std::views::cartesian_product(ops, ops))
            possible_values.insert(a(b(0)));
        for (const auto& [a, b, c] : std::views::cartesian_product(ops, ops, ops))
            possible_values.insert(a(b(c(0))));

        return std::accumulate(possible_values.begin(), possible_values.end(), 0);
    }

    static void dfs(std::unordered_set<int>& possible_values, const std::vector<Operation>& ops, int current_value)
    {
        if (possible_values.contains(current_value))
        {
            return;
        }

        possible_values.insert(current_value);

        for (const auto& op : ops)
        {
            auto next_value = op(current_value);
            if (next_value >= 10000)
            {
                continue;
            }
            dfs(possible_values, ops, next_value);
        }
    }

    static void dfs_bitset(std::bitset<10000>& possible_values, const std::vector<Operation>& ops, int current_value, int& sum)
    {
        if (possible_values.test(current_value))
        {
            return;
        }

        possible_values.set(current_value);
        sum += current_value;

        for (const auto& op : ops)
        {
            auto next_value = op(current_value);
            if (next_value >= 10000)
            {
                continue;
            }
            dfs_bitset(possible_values, ops, next_value, sum);
        }
    }

    int Day05Solver::part2(std::string_view input)
    {

        auto ops = parse(input);

        // DFS, with early exit if we reached a value before
        // std::unordered_set<int> possible_values;  // Lookup in unordered set should be slightly faster, didn't see much difference
        // dfs(possible_values, ops, 0);
        //
        // return std::accumulate(possible_values.begin(), possible_values.end(), 0);

        // Use a bitset where the bit at index i is set if we reached i in the DFS. Also keep a running sum
        std::bitset<10000> possible_values;
        int sum = 0;
        dfs_bitset(possible_values, ops, 0, sum);
        return sum;
    }
}
