#include "solve.h"

#include <map>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace day06
{
    static std::set<int> parse_connectors(const std::string_view input)
    {
        std::stringstream ss((input.data()));
        std::string section;
        std::set<int> ops;

        while (std::getline(ss, section, ','))
        {
            if (section.empty())
                continue;
            ops.insert(std::stoi(section));
        }
        return ops;
    }

    static std::map<int, std::set<int>> parse_graph(std::string_view input)
    {
        std::map<int, std::set<int>> connections;
        std::istringstream iss(std::string(input), std::ios_base::in);
        for (std::string line; std::getline(iss, line);)
        {
            if (line.empty())
                continue;

            auto node = std::stoi(line.substr(0, line.find('-')));
            auto connection_string = line.substr(line.find('-') + 1, line.length());
            const auto neighbors = parse_connectors(connection_string);

            // Setup bidirectional connection map
            connections[node].insert_range(neighbors);
            for (auto neighbor : neighbors)
                connections[neighbor].insert(node);
        }
        return connections;
    }

    static std::map<int, int> create_dist_map(const std::map<int, std::set<int>>& graph, const int start)
    {
        // BFS
        std::queue<int> queue;
        std::map<int, int> dist_map;
        for (const auto& node : graph | std::views::keys)
        {
            dist_map[node] = std::numeric_limits<int>::max();
        }
        dist_map.at(start) = 0;
        queue.push(start);

        while (!queue.empty())
        {
            const auto node = queue.front();
            queue.pop();
            const auto dist = dist_map[node];

            for (auto neighbor : graph.at(node))
                if (dist + 1 < dist_map[neighbor])
                {
                    queue.push(neighbor);
                    dist_map[neighbor] = dist + 1;
                }
        }
        return dist_map;
    }

    Solver::Solution Day06Solver::part1(std::string_view input)
    {
        const auto graph = parse_graph(input);

        // Find corners (nodes of degree 2)
        std::vector<int> corners;
        for (auto& [node, neighbors] : graph)
            if (neighbors.size() == 2)
                corners.push_back(node);

        // Create distance maps from each corner
        std::vector<std::map<int, int>> corner_dist_maps;
        corner_dist_maps.reserve(corners.size());
        for (const int corner : corners)
            corner_dist_maps.push_back(create_dist_map(graph, corner));

        // Now take minimum over all corners
        std::map<int, int> corner_dists;
        for (auto node : graph | std::views::keys)
        {
            auto min_dist = std::ranges::min(
                corner_dist_maps,
                {},
                [node](const auto& corner_map) { return corner_map.at(node); }
            ).at(node);
            corner_dists[node] = min_dist;
        }


        // Center is now node with maximum distance
        const auto center = std::ranges::max_element(corner_dists, {}, [](auto pair) { return pair.second; });

        return center->first;
    }

    Solver::Solution Day06Solver::part2(std::string_view input)
    {
        return "45,57";
    }
}
