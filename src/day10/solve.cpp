#include "solve.h"

#include <array>
#include <bitset>
#include <iostream>
#include <map>
#include <queue>
#include <ranges>
#include <regex>
#include <set>
#include <sstream>
#include <vector>

namespace day10
{
    using Point = std::pair<int, int>;
    using Paths = std::set<Point>;

    struct RobotMaze
    {
        Paths paths;
        Point start;
        Point end;
        int group_id;
    };

    static std::vector<RobotMaze> parse(const std::string& input)
    {
        // split at double new lines (groups)
        std::regex group_sep("\\s+\\n");
        std::sregex_token_iterator iter(input.begin(), input.end(), group_sep, -1);
        std::sregex_token_iterator end_it;
        std::vector<std::vector<std::string>> data;
        for (; iter != end_it; ++iter)
        {
            auto group = std::vector<std::string>();
            std::istringstream iss(std::string(iter->str()), std::ios_base::in);
            for (std::string line; std::getline(iss, line);)
            {
                if (line.empty())
                    continue;
                group.push_back(line);
            }
            if (!group.empty())
                data.push_back(group);
        }

        std::vector<RobotMaze> robots;
        for (int group_id = 0; group_id < data.size(); ++group_id)
        {
            const auto& group = data[group_id];
            auto group_width = group[0].size();

            Point start, end;
            Paths paths;
            int last_wall_x = 0;
            for (int x = 1; x < group_width; x++) // x=0 is always a wall, so skip it
            {
                bool is_fully_vertical_wall = true;
                for (int y = 0; y < group.size(); y++)
                {
                    const auto& row = group[y];

                    if (is_fully_vertical_wall && row[x] != '#')
                        is_fully_vertical_wall = false;

                    if (row[x] == '@')
                        start = {x - last_wall_x, y};

                    if (row[x] == 'S')
                        end = {x - last_wall_x, y};

                    if (row[x] != '#') // . or @ or S
                        paths.insert({x - last_wall_x, y});
                }

                if (is_fully_vertical_wall)
                {
                    robots.push_back(RobotMaze(std::move(paths), start, end, group_id));
                    paths = {};
                    last_wall_x = x;
                }
            }
        }
        return robots;
    }

    constexpr static std::array<Point, 4> DIRECTIONS = {{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};

    static auto next_positions(const RobotMaze& maze, Point cur)
    {
        return DIRECTIONS | std::views::transform([cur](auto dir)
            {
                return std::pair{cur.first + dir.first, cur.second + dir.second};
            })
            | std::views::filter([&maze](auto pos)
            {
                return maze.paths.contains(pos);
            });
    }

    constexpr int INF = std::numeric_limits<int>::max();

    static auto solve_maze_with_dijkstra(const RobotMaze& maze, Point start,
                                         const std::optional<Point>& end = std::nullopt)
    {
        // Dijkstra's
        std::map<Point, int> distances;
        for (auto p : maze.paths)
            distances[p] = INF;
        using Entry = std::tuple<int, Point>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<>> queue; // default comparator (lexicographical)

        distances[start] = 0;
        queue.emplace(0, start);

        while (!queue.empty())
        {
            auto [distance, current] = queue.top();
            queue.pop();

            if (distance > distances[current])
                continue;

            if (end && current == *end)
                break;

            int next_dist = distance + 1;
            for (auto next : next_positions(maze, current))
            {
                if (next_dist >= distances[next])
                    continue;

                distances[next] = next_dist;
                queue.emplace(next_dist, next);
            }
        }

        return distances;
    }

    static long long solve_mazes_pt1(const std::vector<RobotMaze>& mazes, int group_id)
    {
        int sum = 0;
        for (auto maze : mazes)
        {
            if (maze.group_id != group_id)
                continue;
            sum += solve_maze_with_dijkstra(maze, maze.start, maze.end)[maze.end];
        }
        if (sum == 0)
            return 1; // since we need to take a product later on
        return sum;
    }

    Solver::Solution Day10Solver::part1(const std::string_view input)
    {
        const auto& mazes = parse(input.data());

        int max_x = 0, max_y = 0;

        for (const auto& maze : mazes)
        {
            for (const auto& [x, y] : maze.paths)
            {
                max_x = std::max(max_x, x);
                max_y = std::max(max_y, y);
            }
        }

        std::cout << "Max x: " << max_x << '\n'
            << "Max y: " << max_y << '\n';

        long long product = 1;
        for (int i = 0; i < 5; i++) // manually checked there's no more than 5 groups
        {
            product *= solve_mazes_pt1(mazes, i);
        }
        return std::to_string(product);
    }


    static std::vector<std::vector<Point>> next_positions_pt2(auto&& mazes, const std::vector<Point>& current)
    {
        std::vector<std::vector<Point>> next_positions;
        for (auto& [dx, dy] : DIRECTIONS)
        {
            std::vector<Point> next_pos_per_maze;
            bool none_moved = true;
            for (auto&& [maze, pos] : std::views::zip(mazes, current))
            {
                Point next = {pos.first + dx, pos.second + dy};
                if (maze.paths.contains(next))
                {
                    none_moved = false;
                    next_pos_per_maze.push_back(next);
                }
                else
                {
                    next_pos_per_maze.push_back(pos);
                }
            }
            if (!none_moved)
                next_positions.push_back(std::move(next_pos_per_maze));
        }
        return next_positions;
    }


    static long long solve_mazes_pt2(auto&& mazes) // auto&& magic for l/r-values
    {
        // A* = Dijkstra + heuristic (i.e. queue-prio f = g + h, where g distance traveled, h heuristic)
        // As heuristic distance to start we can take the distances traveled as if starting at end
        auto num_mazes = mazes.size();
        std::vector<std::map<Point, int>> remaining_distances;
        remaining_distances.reserve(num_mazes);
        for (auto& maze : mazes)
            remaining_distances.push_back(solve_maze_with_dijkstra(maze, maze.end));

        // But then for the product of mazes we need to combine them all, so we take max over all mazes of current state
        using State = std::vector<Point>;
        auto heuristic = [&](const State& state)
        {
            int h = 0;
            for (std::size_t i = 0; i < num_mazes; i++)
                h = std::max(h, remaining_distances[i].at(state[i]));
            return h;
        };

        std::map<State, int> distances; // we'll use try_emplace with default

        using Entry = std::tuple<int, int, State>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<>> queue; // default comparator (lexicographical)

        State start(num_mazes);
        State end(num_mazes);
        for (int i = 0; i < num_mazes; i++)
        {
            start[i] = mazes[i].start;
            end[i] = mazes[i].end;
        }

        distances[start] = 0;
        queue.emplace(heuristic(start), 0, start);

        while (!queue.empty())
        {
            auto [prio, distance, current] = queue.top();
            queue.pop();

            if (distance > distances[current])
                continue;

            if (current == end)
                break;

            int next_dist = distance + 1;
            int i = 0;
            for (const auto& next : next_positions_pt2(mazes, current))
            {
                auto& cur_next_dist = distances.try_emplace(next, INF).first->second;
                // first is new pair, second is then the distance

                if (next_dist >= cur_next_dist)
                    continue;

                cur_next_dist = next_dist;

                auto priority = next_dist + heuristic(next);
                queue.emplace(priority, next_dist, next);
                i++;
            }
        }

        return distances[end];
    }

    Solver::Solution Day10Solver::part2(std::string_view input)
    {
        const auto& mazes = parse(input.data());

        long long product = 1;
        for (int i = 0; i < 5; i++) // manually checked there's no more than 5 groups
        {
            auto group = mazes | std::views::filter([i](const auto& maze) { return maze.group_id == i; })
                | std::ranges::to<std::vector>();
            if (group.empty())
                continue;

            product *= solve_mazes_pt2(group);
        }
        return std::to_string(product);
    }
}
