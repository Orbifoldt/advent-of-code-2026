#include "solve.h"

#include <iostream>
#include <sstream>
#include <vector>

namespace day08
{
    static std::tuple<std::string, int, int> parse(std::string_view input)
    {
        std::vector<std::string> tokens;
        std::istringstream iss(std::string(input), std::ios_base::in);
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty())
                continue;

            auto token = line.substr(line.find(": ") + 2);
            tokens.push_back(token);
        }

        return std::make_tuple(tokens[0], std::stoi(tokens[1]), std::stoi(tokens[2]));
    }

    static void do_step(const int n, std::string& input_so_far)
    {
        // We start taking from index 2n - 1, backwards till n - 1
        for (int i = 2*n - 1; i > n - 1; i--)
        {
            input_so_far += input_so_far[i-1];
        }
    }

    static char value_at(long long i, const std::string& seed)
    {
        const auto L = seed.length();
        if ( i < L )
        {
            return seed[i];
        }

        // Section N starts at index (0-base): L + Sum_{k=0}^{N-1} k = L + (N-1)*N/2
        // So, index i is in section N iff start(N) <= i < start(N) + N
        // We have i = start(N) iff N = (1 + sqrt(8*(i-L) + 1) / 2  (using ABC formula)
        const long double solution = (1 + std::sqrtl(8*(i - L) + 1)) / 2;
        const auto N = static_cast<long long>(solution);  // round down
        const long long offset = i - (N * (N - 1) / 2) - L;

        // Section N reads (in reverse) from the range [N, 2N - 1], and since know the offset we get:
        return value_at((2* N - 1) - offset - 1, seed);
    }

    Solver::Solution Day08Solver::part1(const std::string_view input)
    {
        auto [seed, start, length] = parse(input);
        auto so_far = seed;

        int n = 1;
        while (so_far.length() < start + length)
        {
            do_step(n++, so_far);
        }
        return so_far.substr(start - 1, length);
    }

    Solver::Solution Day08Solver::part2(std::string_view input)
    {
        auto [seed, start, length] = parse(input);

        std::string password;
        const auto actual_start = 100000000000000 + start - 1;
        for (auto i = actual_start; i < actual_start + length; i++)
        {
            password += value_at(i, seed);
        }
        value_at(start, seed);

        return password;
    }
}
