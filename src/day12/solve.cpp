#include "solve.h"

#include <array>
#include <iostream>
#include <map>
#include <optional>
#include <queue>
#include <ranges>
#include <spanstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace day12
{
    struct Room
    {
        std::string id;
        std::vector<std::string> mundane;
        std::vector<std::string> recursive;
    };

    static std::vector<std::string> get_map(std::istream& input)
    {
        std::vector<std::string> map;
        std::string line;

        while (std::getline(input, line))
        {
            if (line.empty())
            {
                if (map.empty())
                    continue;
                break;
            }

            map.push_back(line);
        }

        return map;
    }

    static std::map<std::string, Room> parse(std::string_view input)
    {
        std::map<std::string, Room> rooms;

        std::string line;
        constexpr std::string_view prefix = "Room \"";
        constexpr std::string_view suffix = "\":";
        std::istringstream iss{std::string(input)};

        while (std::getline(iss, line))
        {
            const auto& view = line;

            if (view.empty() || view == "|")
                continue;

            if (!view.starts_with(prefix) ||
                !view.ends_with(suffix) ||
                view.size() <= prefix.size() + suffix.size())
            {
                throw std::runtime_error("Invalid room header");
            }

            Room room;

            room.id = view.substr(
                prefix.size(),
                view.size() - prefix.size() - suffix.size()
            );

            room.recursive = get_map(iss);
            room.mundane = get_map(iss);

            rooms[room.id] = room;
        }

        return rooms;
    }

    enum class Dir { N, E, S, W };
    constexpr std::array<Dir, 4> DIRS = {{Dir::N, Dir::E, Dir::S, Dir::W}};
    constexpr std::array<std::pair<Dir, Dir>, 6> dir_pairs = {
        {
            {Dir::N, Dir::E},
            {Dir::N, Dir::S},
            {Dir::N, Dir::W},
            {Dir::E, Dir::S},
            {Dir::E, Dir::W},
            {Dir::S, Dir::W},
        }
    };
    using Dist = long long;
    using RoomDistances = std::map<std::pair<Dir, Dir>, Dist>;
    using AllDistances = std::map<std::string, RoomDistances>;
    using Point = std::pair<int, int>;
    constexpr std::array<Point, 4> DIR_VECTS = {
        {
            {0, -1}, {1, 0}, {0, 1}, {-1, 0}
        }
    };

    static Point find_edge_path(const Room& room, Dir dir)
    {
        const auto& map = room.mundane;
        const int height = static_cast<int>(map.size());
        const int width = static_cast<int>(map.front().size());

        if (dir == Dir::N)
        {
            auto x = map.front().find('.');
            if (x != std::string::npos)
                return {static_cast<int>(x), 0};
        }
        if (dir == Dir::S)
        {
            auto x = map.back().find('.');
            if (x != std::string::npos)
                return {static_cast<int>(x), height - 1};
        }
        if (dir == Dir::E)
        {
            for (int y = 0; y < height; ++y)
                if (map[y].back() == '.')
                    return {width - 1, y};
        }
        if (dir == Dir::W)
        {
            for (int y = 0; y < height; ++y)
                if (map[y].front() == '.')
                    return {0, y};
        }

        throw std::runtime_error("No edge path found");
    }

    static std::optional<int> calc_min_dist(const Room& room, Dir from, Dir to)
    {
        const auto start = find_edge_path(room, from);
        const auto end = find_edge_path(room, to);

        const auto& map = room.mundane;
        const int height = static_cast<int>(map.size());
        const int width = static_cast<int>(map.front().size());

        // BFS
        std::map<Point, int> dist;
        std::queue<Point> queue;
        queue.push(start);
        dist[start] = 0;

        while (!queue.empty())
        {
            auto [x, y] = queue.front();
            queue.pop();

            if (Point{x, y} == end)
                return dist[end];

            for (auto [dx, dy] : DIR_VECTS)
            {
                int nx = x + dx;
                int ny = y + dy;
                if (nx < 0 || nx >= width || ny < 0 || ny >= height)
                    continue;
                Point next = {nx, ny};

                if (map[ny][nx] != '.' || dist.contains(next))
                    continue;

                dist[next] = dist[{x, y}] + 1;
                queue.push(next);
            }
        }
        return std::nullopt;
    }

    static AllDistances calc_distances(const std::map<std::string, Room>& rooms)
    {
        AllDistances distances;
        for (const auto& room : rooms | std::views::values)
        {
            RoomDistances dists;
            for (auto& [from, to] : dir_pairs)
            {
                if (auto dist = calc_min_dist(room, from, to))
                {
                    dists[{from, to}] = *dist;
                }
            }
            distances[room.id] = dists;
        }
        return distances;
    }

    // static int recursive_enterable_from(
    //     const std::string& room_id,
    //     const Dir from_dir,
    //     const std::map<std::string, Room>& rooms,
    //     const AllDistances& dists
    // )
    // {
    //     const Room& room = rooms.find(room_id)->second;
    //     if (from_dir == Dir::W)
    //     {
    //         int i = 0;
    //         for (auto& row : room.recursive)
    //         {
    //             std::string cell = std::string{(row.front())};
    //             const RoomDistances& dist_map = dists.find(cell)->second;
    //             for (const auto& pair : dist_map | std::views::keys)
    //                 if (auto& [from, to] = pair; from == from_dir || to == from_dir)
    //                     return i;
    //             i++;
    //         }
    //     }
    //     if (from_dir == Dir::E)
    //     {
    //         int i = 0;
    //         for (auto& row : room.recursive)
    //         {
    //             std::string cell = std::string{(row.back())};
    //             const RoomDistances& dist_map = dists.find(cell)->second;
    //             for (const auto& pair : dist_map | std::views::keys)
    //                 if (auto& [from, to] = pair; from == from_dir || to == from_dir)
    //                     return i;
    //             i++;
    //         }
    //     }
    //     return -1;
    // }

    using Node = std::tuple<int, int, Dir>;

    static Dir opposite(Dir dir)
    {
        return static_cast<Dir>((static_cast<int>(dir) + 2) % 4);
    }

    static Node edge_node(const int width, const int height, Dir dir)
    {
        switch (dir)
        {
        case Dir::N:
            return {width / 2, 0, dir};
        case Dir::E:
            return {width - 1, height / 2, dir};
        case Dir::S:
            return {width / 2, height - 1, dir};
        case Dir::W:
            return {0, height / 2, dir};
        }
        throw std::invalid_argument("Invalid direction");
    }

    static std::optional<Dist> get_distance(const RoomDistances& distances, const Dir from, const Dir to)
    {
        if (from == to)
            return 0;

        const auto dist = distances.find({std::min(from, to), std::max(from, to)});
        if (dist == distances.end())
            return std::nullopt;
        return dist->second;
    }

    static std::optional<Dist> calc_min_distance_in_recursive_maze(const Room& room, const Dir from, const Dir to, const AllDistances& all_distances)
    {
        const auto& map = room.recursive;
        const int height = static_cast<int>(map.size());
        const int width = static_cast<int>(map.front().size());

        // We know start and end always in the middle:
        const Node start = edge_node(width, height, from);
        const Node end = edge_node(width, height, to);

        // Dijkstra
        using Entry = std::pair<Dist, Node>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<>> queue;
        std::map<Node, Dist> distances; // Use find (or try emplace) instead of INF defaults

        distances[start] = 0;
        queue.emplace(0, start);

        while (!queue.empty())
        {
            auto [dist, node] = queue.top();
            queue.pop();
            auto [x, y, dir] = node;

            if (dist > distances.at(node))
                continue;

            if (node == end)
                return dist;

            // Move within this maze
            const auto room_id = std::string{map[y][x]};
            const auto& room_dists = all_distances.at(room_id);
            for (auto next_dir : DIRS)
            {
                if (next_dir == dir)
                    continue;

                if (auto dist_to_move = get_distance(room_dists, dir, next_dir))
                {
                    Node next = {x, y, next_dir};
                    Dist new_dist = dist + *dist_to_move;
                    if (auto iter = distances.find(next); iter == distances.end() || new_dist < iter->second)
                    {
                        distances[next] = new_dist;
                        queue.emplace(new_dist, next);
                    }
                }
            }

            // Add 1 when we move into next maze
            const auto [dx, dy] = DIR_VECTS[static_cast<int>(dir)];
            const int nx = x + dx;
            const int ny = y + dy;
            if (nx >= 0 && nx < width && ny >= 0 && ny < height)
            {
                Node next = {nx, ny, opposite(dir)};
                Dist new_dist = dist + 1;
                if (auto iter = distances.find(next); iter == distances.end() || new_dist < iter->second)
                {
                    distances[next] = new_dist;
                    queue.emplace(new_dist, next);
                }
            }
        }
        return std::nullopt;
    }

    static AllDistances get_recursed_dists(const std::map<std::string, Room>& rooms, const AllDistances& previous)
    {
        AllDistances all_distances;
        for (const auto& room : rooms | std::views::values)
        {
            RoomDistances dists;
            for (const auto& [from, to] : dir_pairs)
                if (auto dist = calc_min_distance_in_recursive_maze(room, from, to, previous))
                    dists[{from, to}] = *dist;

            all_distances[room.id] = std::move(dists);
        }
        return all_distances;
    }


    Solver::Solution Day12Solver::part1(std::string_view input)
    {
        const auto rooms = parse(input);

        // // Looked at input, seems for very few mazes there's actually any sides that are connected
        // auto distances = calc_distances(rooms);
        // // Every maze (mundane) is exactly enterable in one place from east and from west (also assumed for n and s)
        // for (const auto& room_id : rooms | std::views::keys)
        // {
        //     auto is_enterable_from_east = recursive_enterable_from(room_id, Dir::E, rooms, distances);
        //     auto is_enterable_from_west = recursive_enterable_from(room_id, Dir::W, rooms, distances);
        //     std::cout << "Room " << room_id << " is enterable from west: " << is_enterable_from_west << " and east: " << is_enterable_from_east << std::endl;
        // }

        // For each level of recursion we calculate distance to from any edge (N, E, S or W) to any other
        auto distances = calc_distances(rooms);

        for (int i = 0; i <= 8; ++i)
        {
            // Update distances by one recursive step
            distances = get_recursed_dists(rooms, distances);
            // std::cout << "Level " << i << " = " << *get_distance(distances.at("T"), Dir::W, Dir::E) << std::endl;
        }
        const auto total_dist = distances.at("T").at({Dir::E, Dir::W});
        return std::to_string(total_dist);
    }

    Solver::Solution Day12Solver::part2(std::string_view input)
    {
        return 0;
    }
}
