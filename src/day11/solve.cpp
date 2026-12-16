#include "solve.h"

#include <functional>
#include <iostream>
#include <queue>
#include <regex>
#include <set>
#include <sstream>

namespace day11
{
    struct Operation
    {
        bool add_to; // true if x -> x + C, false if x -> C - x
        long long constant; // C
        bool has_condition;
        bool larger_than; // true if condition is "> A", false if "< A"
        long long condition_value;
    };

    const std::regex ADD_TO(R"~(= acc \+ (-?\d+))~");
    const std::regex SUBTRACT_FROM(R"~(= (-?\d+) - acc)~");
    const std::regex CONDITION(R"~(if acc ([<>]) (-?\d+))~");

    static Operation parse_operation(const std::string& input)
    {
        std::smatch match;

        bool has_condition;
        bool larger_than = false;
        long long condition_value = 0;
        if (std::regex_search(input, match, CONDITION))
        {
            has_condition = true;
            larger_than = (match[1].str()[0] == '>');
            condition_value = std::stoll(match[2].str());
        }
        else
            has_condition = false;


        if (std::regex_search(input, match, ADD_TO))
            return Operation{
                .add_to = true, .constant = std::stoll(match[1]), .has_condition = has_condition,
                .larger_than = larger_than, .condition_value = condition_value
            };
        if (std::regex_search(input, match, SUBTRACT_FROM))
            return Operation{
                .add_to = false, .constant = std::stoll(match[1]), .has_condition = has_condition,
                .larger_than = larger_than, .condition_value = condition_value
            };
        std::cerr << "Unparsable line: " << input << std::endl;
        throw std::invalid_argument("Invalid line input to parse as operation");
    }

    static std::vector<Operation> parse(const std::string_view& input)
    {
        std::vector<Operation> ops;
        std::istringstream iss(std::string(input), std::ios_base::in);
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty())
                continue;
            ops.push_back(parse_operation(line));
        }
        return ops;
    }

    static std::function<bool(long long, long long)> comparator(const bool larger_than)
    {
        return larger_than
                   ? +[](const long long a, const long long b) { return a > b; }
                   : +[](const long long a, const long long b) { return a < b; };
    }

    Solver::Solution Day11Solver::part1(std::string_view input)
    {
        const auto operations = parse(input);
        long long acc = 2026;
        for (auto& op : operations)
        {
            if (op.has_condition)
            {
                if (!comparator(op.larger_than)(acc, op.condition_value))
                    continue;
            }
            if (op.add_to)
                acc += op.constant;
            else
                acc = op.constant - acc;
        }
        return std::to_string(acc);
    }

    // By now, why do I even try? It's the annual range-bisection question...
    // Leaving it to wallow in my own pain (and maybe learn from it? probably not...)
    // Solver::Solution Day11Solver::part2(std::string_view input)
    // {
    //     const auto operations = parse(input);
    //     std::set<long long> possible_values;
    //     possible_values.insert(2026);
    //     int i = 0;
    //
    //     for (auto rit = operations.rbegin(); rit != operations.rend(); ++rit)
    //     {
    //         const auto op = *rit;
    //         std::set<long long> next_round;
    //         std::cout << ++i << ": Number of values to check: " << possible_values.size() << std::endl;
    //
    //         for (auto cur : possible_values)
    //         {
    //             // apply reverse operation. We read in acc = acc + C, but mathematically that's y = x + C as function
    //             long long possible_previous =
    //                 op.add_to
    //                     ? cur - op.constant // y = x + C => x = y - C
    //                     : op.constant - cur; // y = C - x => x = C - y
    //
    //             // if there's no condition, there's exactly one pre-image
    //             if (!op.has_condition)
    //             {
    //                 next_round.insert(possible_previous);
    //                 continue;
    //             }
    //
    //             // Assume there is a condition, then there's four possible cases:
    //             // (1) condition always true for possible_previous and current => one pre-image = possible_previous
    //             // (2) condition always false for possible_previous and current => one pre-image = current
    //             // (3) condition true for possible_previous, but not for current => two pre-images
    //             // (4) condition false for possible_previous, but true for current => no pre-image
    //             if (comparator(op.larger_than)(possible_previous, op.condition_value))
    //                 next_round.insert(possible_previous); // (1) & (3)
    //             if (!comparator(op.larger_than)(cur, op.condition_value))
    //                 next_round.insert(cur); // (2) & (4)
    //         }
    //         possible_values = next_round;
    //     }
    //     return std::to_string(possible_values.size());
    // }

    constexpr long long NEG_INF = std::numeric_limits<long long>::min();
    constexpr long long INF = std::numeric_limits<long long>::max();
    using Range = std::pair<long long, long long>; // closed range, contains both endpoints

    static long long reverse_operation(long long x, const Operation& op) // no conditions, correct handling of INF's
    {
        // apply reverse operation, e.g. we read in acc = acc + C, but mathematically that's y = x + C as function
        if (op.add_to) // y = x + C => x = y - C
        {
            if (x == INF || x == NEG_INF)
                return x;
            return x - op.constant;
        }

        // y = C - x => x = C - y
        if (x == INF)
            return NEG_INF;
        if (x == NEG_INF)
            return INF;
        return op.constant - x;
    }

    constexpr std::nullopt_t EMPTY_RANGE = std::nullopt;

    static std::optional<Range> intersect(const Range& r1, const Range& r2)
    {
        auto [a, b] = r1;
        auto [c, d] = r2;
        auto lower_bound = std::max(r1.first, r2.first);
        auto upper_bound = std::min(r1.second, r2.second);
        if (lower_bound <= upper_bound)
            return Range{lower_bound, upper_bound};
        return EMPTY_RANGE;
    }

    static std::set<Range> merge(std::set<Range> ranges)
    {
        if (ranges.size() <= 1)
            return ranges;

        std::set<Range> output;

        // NB: a set is naturally ordered, for pairs that's lexicographically
        auto current = *ranges.begin();
        auto it = std::next(ranges.begin()); // 2nd item
        while (it != ranges.end())
        {
            auto& [a, b] = current;
            auto& [c, d] = *it;

            if (b >= c || b+1 == c) // also merge adjacent (need the extra or to deal with INF)
            {
                current = Range{a, std::max(b, d)};
                ++it;
                continue;
            }

            output.insert(current);
            current = Range{c, d};
            ++it;
        }
        output.insert(current);
        return output;
    }


    Solver::Solution Day11Solver::part2(std::string_view input)
    {
        const auto operations = parse(input);
        std::set<Range> possible_values;
        possible_values.insert({2026, 2026});
        // int i = 0;

        for (auto rit = operations.rbegin(); rit != operations.rend(); ++rit)
        {
            const auto op = *rit;
            std::set<Range> next_round;
            // std::cout << ++i << ": Number of values to check: " << possible_values.size() << std::endl;

            for (auto cur_range : possible_values)
            {
                auto [a, b] = cur_range;
                long long prev_a = reverse_operation(a, op);
                long long prev_b = reverse_operation(b, op);
                auto prev_range = Range{std::min(prev_a, prev_b), std::max(prev_b, prev_a)};

                // if there's no condition, there's exactly one pre-image
                if (!op.has_condition)
                {
                    next_round.insert(prev_range);
                    continue;
                }

                // Now we know there's a condition:
                auto true_range = op.larger_than
                                      ? Range{op.condition_value + 1, INF}
                                      : Range{NEG_INF, op.condition_value - 1};
                auto false_range = op.larger_than
                                       ? Range{NEG_INF, op.condition_value}
                                       : Range{op.condition_value, INF};

                // Now, pre-image is (intersection of true_range with prev_range)
                //   union with (intersection of false_range with cur_range
                if (auto r1 = intersect(true_range, prev_range))
                    next_round.insert(*r1);
                if (auto r2 = intersect(false_range, cur_range))
                    next_round.insert(*r2);
            }
            possible_values = merge(next_round);
        }
        long long count = 0;
        for (const auto& [a, b] : possible_values)
            count += b - a + 1;
        return std::to_string(count);
    }
}
