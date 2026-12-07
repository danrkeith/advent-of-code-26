//
// Created by Daniel Keith on 6/12/2026.
//

#include "day_6.h"

#include <algorithm>
#include <queue>
#include <unordered_set>

using AdjList = std::unordered_map<int, std::unordered_set<int>>;
using CoordinateMap = std::unordered_map<int, std::pair<int, int>>;

static AdjList create_adj_list(
    const std::unordered_map<int, std::vector<int>>& connections
) {
    AdjList adj_list;

    for (std::pair<int, std::vector<int>> connection : connections) {
        for (const int adjacency : connection.second) {
            adj_list[connection.first].insert(adjacency);
            adj_list[adjacency].insert(connection.first);
        }
    }

    return adj_list;
}

int center_node(const std::unordered_map<int, std::vector<int>>& connections) {
    AdjList adj_list = create_adj_list(connections);

    // Collect corners
    std::vector<int> corners;
    for (const auto& [node, adj_nodes] : adj_list) {
        if (adj_nodes.size() == 2) {
            corners.push_back(node);
        }
    }

    // Start a BFS from corner nodes.
    std::queue<int> node_queue;
    std::unordered_map<int, int> dist_to_node;

    for (int corner : corners) {
        node_queue.push(corner);
        dist_to_node[corner] = 0;
    }

    while (!node_queue.empty()) {
        const int current = node_queue.front();
        node_queue.pop();

        for (const int adj_node : adj_list[current]) {
            if (!dist_to_node.contains(adj_node)) {
                dist_to_node[adj_node] = dist_to_node[current] + 1;
                node_queue.push(adj_node);
            }
        }
    }

    // Find the node furthest from the corners
    int max_dist = 0;
    int furthest_node;

    for (const auto& [node, dist] : dist_to_node) {
        if (dist > max_dist) {
            max_dist = dist;
            furthest_node = node;
        }
    }

    return furthest_node;
}

static std::pair<int, int> calculate_coordinate(
    const int node,
    const AdjList& adj_list,
    const CoordinateMap& coordinates
) {
    std::pair<int, int> coordinate = {0, 0};

    for (int adj_node : adj_list.at(node)) {
        if (coordinates.contains(adj_node)) {
            // For internal nodes, the max of found coordinates defines the node
            coordinate.first = std::max(coordinate.first, coordinates.at(adj_node).first);
            coordinate.second = std::max(coordinate.second, coordinates.at(adj_node).second);
        }
    }
    // For edge nodes, increment the edge it is on
    if (coordinate.first == 0) {
        ++coordinate.second;
    } else if (coordinate.second == 0) {
        ++coordinate.first;
    }

    return coordinate;
}

static CoordinateMap label_with_coordinates(
    const AdjList& adj_list
) {
    CoordinateMap coordinates;

    std::queue<int> node_queue;

    // Manually do origin and 1-distance nodes
    const int origin = std::ranges::find_if(
        adj_list.begin(),
        adj_list.end(),
        [](const auto& connection) {
            return connection.second.size() == 2;
        })->first;
    coordinates[origin] = {0, 0};

    auto one_dist_nodes_it = adj_list.at(origin).begin();
    coordinates[*one_dist_nodes_it] = {0, 1};
    node_queue.push(*one_dist_nodes_it);

    ++one_dist_nodes_it;

    coordinates[*one_dist_nodes_it] = {1, 0};
    node_queue.push(*one_dist_nodes_it);

    // Perform BFS for rest of grid
    while (!node_queue.empty()) {
        const int current = node_queue.front();
        node_queue.pop();

        for (int adj_node : adj_list.at(current)) {
            if (!coordinates.contains(adj_node)) {
                coordinates[adj_node] = calculate_coordinate(adj_node, adj_list, coordinates);
                node_queue.push(adj_node);
            }
        }
    }

    return coordinates;
}

std::pair<int, int> coordinate_of_node_2026(
    const std::unordered_map<int, std::vector<int>>& connections,
    std::pair<int, int> node_1_coordinate,
    std::pair<int, int> node_2_coordinate,
    std::pair<int, int> node_3_coordinate
) {
    const AdjList adj_list = create_adj_list(connections);

    const CoordinateMap coordinates = label_with_coordinates(adj_list);

    return {0, 0};
}
