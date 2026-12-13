#include "solve.h"

#include <algorithm>
#include <array>
#include <bitset>
#include <iostream>
#include <queue>
#include <sstream>
#include <vector>

namespace day09
{
    constexpr std::string_view LOOKUP = ".  L |F  J- 7  #";

    enum class Part : std::uint8_t // about 5ms speed up compared to short
    {
        // Bitset of the form 0bWSEN, with damaged (.) being 0 and obstruction (#) being 0b1111
        DAMAGED = 0b0000,
        NE = 0b0011,
        SE = 0b0110,
        SW = 0b1100,
        NW = 0b1001,
        VERTICAL = 0b0101,
        HORIZONTAL = 0b1010,
        OBSTRUCTION = 0b1111,
    };

    static Part to_part(char c)
    {
        const auto index = LOOKUP.find(c);
        if (index == std::string_view::npos || c == ' ')
            throw std::invalid_argument("Invalid part");

        return static_cast<Part>(index);
    }

    static void print_grid(const std::vector<std::vector<Part>>& grid)
    {
        for (const auto& row : grid)
        {
            for (const auto part : row)
                std::cout << LOOKUP[static_cast<short>(part)];

            std::cout << '\n';
        }
    }

    static std::vector<std::vector<Part>> parse(std::string_view input)
    {
        std::vector<std::vector<Part>> grid;
        std::istringstream iss(std::string(input), std::ios_base::in);
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty())
                continue;

            std::vector<Part> row;
            for (auto c : line)
            {
                row.push_back(to_part(c));
            }
            grid.push_back(row);
        }
        return grid;
    }

    static Part get_value(const std::vector<std::vector<Part>>& grid, const int x, const int y)
    {
        if (x < 0 || x >= grid[0].size() || y < 0 || y >= grid.size())
        {
            return Part::OBSTRUCTION;
        }
        return grid[y][x];
    }

    static Part determine_value(const std::vector<std::vector<Part>>& grid, const int x, const int y)
    {
        // const auto value = grid[y][x];
        // if (value != Part::DAMAGED)
        //     return value;

        const std::array neighbors = {
            get_value(grid, x, y - 1), // n
            get_value(grid, x + 1, y), // e
            get_value(grid, x, y + 1), // s
            get_value(grid, x - 1, y), // w
        };
        unsigned connections = 0;
        unsigned blocks = 0;

        for (int i = 0; i < 4; ++i)
        {
            auto& neighbor = neighbors[i];
            if (neighbor == Part::DAMAGED)
                continue;

            const unsigned bit = 1u << i;

            if (neighbor == Part::OBSTRUCTION)
            {
                blocks |= bit;
                continue;
            }

            // For northern neighbor check if southern side is connected, etc
            const auto side_to_check = (i + 2) % 4;
            if (bool _side_has_connection = (static_cast<short>(neighbor) & (1u << side_to_check)) != 0)
                connections |= bit;
            else
                blocks |= bit;
        }

        // based on connections and blocks, determine next value
        if (std::popcount(connections) == 2)
            return static_cast<Part>(connections);
        if (std::popcount(blocks) == 2)
            return static_cast<Part>(blocks ^ 0b1111u);

        // Not enough info yet
        return grid[y][x];
    }


    static constexpr std::array COSTS = []
    {
        std::array<int, 16> costs{};

        costs[static_cast<short>(Part::VERTICAL)] = 2;
        costs[static_cast<short>(Part::HORIZONTAL)] = 3;
        costs[static_cast<short>(Part::SE)] = 5;
        costs[static_cast<short>(Part::SW)] = 7;
        costs[static_cast<short>(Part::NE)] = 11;
        costs[static_cast<short>(Part::NW)] = 13;

        return costs;
    }();

    static long long get_total_cost(std::vector<std::vector<Part>>& grid)
    {
        long long sum = 0;
        for (int y = 0; y < grid.size(); ++y)
            for (int x = 0; x < grid[0].size(); ++x)
                sum += COSTS[static_cast<short>(grid[y][x])] * (1 + y + x * 1000);
        return sum;
    }

    static void fill_forced_connection(std::vector<std::vector<Part>>& grid)
    {
        const auto w = grid[0].size();
        const auto h = grid.size();
        // NB: tried to keep a queue with coords that need checking, but that's ~2x slower than this brute force grid

        auto anything_updated = true;
        int n = 0;
        while (anything_updated)
        {
            // std::cout << "Iteration: " << n++ << std::endl;
            // print_grid(grid);
            // std::cout << std::endl;

            anything_updated = false;

            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const auto value = grid[y][x];
                    if (value != Part::DAMAGED)
                        continue;

                    const auto next = determine_value(grid, x, y);
                    grid[y][x] = next;

                    if (!anything_updated && (next != value))
                        anything_updated = true;
                }
        }
    }


    Solver::Solution Day09Solver::part1(const std::string_view input)
    {
        auto grid = parse(input);
        fill_forced_connection(grid);

        return std::to_string(get_total_cost(grid));
    }


    constexpr static std::array POTENTIAL_CONNECTIONS = {
        Part::NE,
        Part::SE,
        Part::SW,
        Part::NW,
        Part::VERTICAL,
        Part::HORIZONTAL
    };

    struct Options
    {
        // Suggested by ChatGPT, use a struct and lookup table to speed up the option calculations
        std::array<Part, 6> values;
        std::uint8_t count = 0;

        constexpr void push_back(Part part)
        {
            values[count++] = part;
        }

        bool empty() const { return count == 0; }
        auto size() const { return count; }

        Part operator[](int i) const { return values[i]; }

        auto begin() const { return values.begin(); }
        auto end() const { return values.begin() + count; }
    };

    static constexpr Options determine_options(unsigned connections, unsigned blocks)
    {
        Options options{};
        for (const auto conn : POTENTIAL_CONNECTIONS)
        {
            // Check all connections for which both connections and blocks are consistent
            if (const auto mask = static_cast<unsigned>(conn);
                // full overlap for connections     && no overlap with blocking parts
                (mask & connections) == connections && (mask & blocks) == 0
            )
                options.push_back(conn);
        }

        return options;
    }

    constexpr static auto OPTIONS_LOOKUP = []
    {
        std::array<Options, 256> table{};
        for (unsigned i = 0; i < table.size(); ++i)
            table[i] = determine_options(i >> 4, i & 0b1111);

        return table;
    }();

    static Options potential_options(const std::vector<std::vector<Part>>& grid, const int x, const int y)
    {
        const std::array neighbors = {
            get_value(grid, x, y - 1), // n
            get_value(grid, x + 1, y), // e
            get_value(grid, x, y + 1), // s
            get_value(grid, x - 1, y), // w
        };
        unsigned connections = 0;
        unsigned blocks = 0;

        for (int i = 0; i < 4; ++i)
        {
            auto& neighbor = neighbors[i];
            if (neighbor == Part::DAMAGED)
                continue;

            const unsigned bit = 1u << i;

            if (neighbor == Part::OBSTRUCTION)
            {
                blocks |= bit;
                continue;
            }

            // For northern neighbor check if southern side is connected, etc
            const auto side_to_check = (i + 2) % 4;
            if (bool _side_has_connection = (static_cast<short>(neighbor) & (1u << side_to_check)) != 0)
                connections |= bit;
            else
                blocks |= bit;
        }

        return OPTIONS_LOOKUP[(connections << 4) | blocks];
    }

    constexpr std::array<std::pair<int, int>, 4> DIRECTIONS = {{
        { 0, -1}, // N
        { 1,  0}, // E
        { 0,  1}, // S
        {-1,  0}  // W
    }};

    static bool is_smaller_loop(const std::vector<std::vector<Part>>& grid, const int x, const int y, const int max_length)
    {
        // return true if (x, y) is part of a loop that does not span the full grid

        int cur_x = x;
        int cur_y = y;
        int length = 0;
        int outgoing_direction = -1; // index in [N, E, S, W]

        while (true)
        {
            const auto value = get_value(grid, cur_x, cur_y);
            if (value == Part::DAMAGED || value == Part::OBSTRUCTION)
                return false;

            auto mask = static_cast<unsigned>(value);
            if (outgoing_direction != -1) // Ensure we don't pick same direction as we came from
            {
                const auto incoming_direction = outgoing_direction ^ 2;
                const unsigned incoming_mask = 1u << incoming_direction;

                // un-connectable
                if (!(mask & incoming_mask))
                    return false;

                // Don't look at the direction we came from
                mask &= ~incoming_mask;
            }

            // Move onto the next entry
            outgoing_direction = std::countr_zero(mask);
            const auto [dx, dy] = DIRECTIONS[outgoing_direction];
            cur_x += dx;
            cur_y += dy;
            ++length;

            if (cur_x == x && cur_y == y)
                break; // We hit a loop
        }

        // Verify that the loop closes correctly
        const auto start = static_cast<unsigned>(grid[y][x]);
        const auto incoming_direction = outgoing_direction ^ 2;
        const bool closed_correctly = (start & (1u << incoming_direction)) != 0;

        return closed_correctly && length < max_length;
    }

    static bool fill_forced_connections_part2(std::vector<std::vector<Part>>& grid, const int max_length)
    {
        // Fill in all forced connections as before, but also check open/DAMAGED positions still have consistent options
        const auto w = grid[0].size();
        const auto h = grid.size();

        auto anything_updated = true;
        while (anything_updated)
        {
            anything_updated = false;

            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    if (grid[y][x] != Part::DAMAGED)
                        // This was a 20x speed up I found (my own mistake, but w/e)
                        continue;

                    const auto options = potential_options(grid, x, y);
                    if (options.empty())
                        return false;

                    if (options.size() == 1)
                    {
                        grid[y][x] = options[0];

                        if (is_smaller_loop(grid, x, y, max_length))
                            return false;

                        anything_updated = true;
                    }
                }
        }

        return true;
    }

    static bool populate_grid(std::vector<std::vector<Part>>& grid, const int max_length)
    {
        const bool all_consistent = fill_forced_connections_part2(grid, max_length);
        if (!all_consistent)
            return false;

        for (int y = 0; y < grid.size(); ++y)
            for (int x = 0; x < grid[0].size(); ++x)
            {
                if (grid[y][x] != Part::DAMAGED)
                    continue;

                for (const auto option : potential_options(grid, x, y))
                {
                    auto copy_grid = grid;
                    copy_grid[y][x] = option;

                    if (is_smaller_loop(copy_grid, x, y, max_length))
                        continue;

                    if (populate_grid(copy_grid, max_length)) // RECURSION
                    {
                        grid = std::move(copy_grid);
                        return true;
                    }
                }
                return false;
            }

        // No more free space, double check we don't have any other smaller loops (this should exit after 1 iteration)
        for (int y = 0; y < grid.size(); ++y)
            for (int x = 0; x < grid[0].size(); ++x)
                if (grid[y][x] != Part::OBSTRUCTION)
                    return !is_smaller_loop(grid, x, y, max_length);

        return false;
    }


    Solver::Solution Day09Solver::part2(std::string_view input)
    {
        auto grid = parse(input);

        int max_length = 0;
        for (const auto& row : grid)
            for (const auto part : row)
                if (part != Part::OBSTRUCTION)
                    ++max_length;

        populate_grid(grid, max_length);
        return std::to_string(get_total_cost(grid));
    }
}
