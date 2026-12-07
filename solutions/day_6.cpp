//
// Created by Daniel Keith on 6/12/2026.
//

#include "day_6.h"

#include <algorithm>
#include <queue>
#include <ranges>
#include <unordered_set>

using AdjList = std::unordered_map<int, std::unordered_set<int>>;
using CoordinateMap = std::unordered_map<int, std::pair<int, int>>;
using Point = std::pair<int, int>;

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

static Point calculate_coordinate(
    const int node,
    const AdjList& adj_list,
    const CoordinateMap& coordinates
) {
    Point coordinate = {0, 0};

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

static void translate(CoordinateMap& coordinates, const Point& translate_by) {
    for (Point& coordinate : coordinates | std::views::values) {
        coordinate.first += translate_by.first;
        coordinate.second += translate_by.second;
    }
}

static void rotate(CoordinateMap& coordinates, const Point& pivot) {
    for (Point& coordinate : coordinates | std::views::values) {
        const int d_first = coordinate.first - pivot.first;
        const int d_second = coordinate.second - pivot.second;

        coordinate.first = pivot.first + d_second;
        coordinate.second = pivot.second - d_first;
    }
}

static void flip(CoordinateMap& coordinates, const Point& pivot) {
    for (Point& coordinate : coordinates | std::views::values) {
        const int d_first = coordinate.first - pivot.first;
        const int d_second = coordinate.second - pivot.second;

        coordinate.first = pivot.first + d_second;
        coordinate.second = pivot.second + d_first;
    }
}

static void reflect(
    CoordinateMap& coordinates,
    const Point& pivot,
    const Point& axis_point
) {
    const int d_first = axis_point.first - pivot.first;
    const int d_second = axis_point.second - pivot.second;
    const int length_squared = d_first * d_first + d_second * d_second;

    for (Point& coordinate : coordinates | std::views::values) {
        const int first = coordinate.first - pivot.first;
        const int second = coordinate.second - pivot.second;

        const int projection = 2 * (first * d_first + second * d_second) / length_squared;

        coordinate.first = pivot.first + projection * d_first - first;
        coordinate.second = pivot.second + projection * d_second - second;
    }
}

Point coordinate_of_node_2026(
    const std::unordered_map<int, std::vector<int>>& connections,
    const Point& node_1_coordinate,
    const Point& node_2_coordinate,
    const Point& node_3_coordinate
) {
    const AdjList adj_list = create_adj_list(connections);

    CoordinateMap coordinates = label_with_coordinates(adj_list);

    // Align node 1
    const Point translate_by {
        node_1_coordinate.first - coordinates[1].first,
        node_1_coordinate.second - coordinates[1].second
    };
    translate(coordinates, translate_by);

    // Align node 2
    for (int i = 0; i < 8; ++i) {
        if (coordinates[2] == node_2_coordinate) {
            break;
        }

        rotate(coordinates, coordinates[1]);
        if (i == 3) {
            flip(coordinates, coordinates[1]);
        }
    }

    // Align node 3
    if (coordinates[3] != node_3_coordinate) {
        reflect(coordinates, node_1_coordinate, node_2_coordinate);
    }

    return coordinates[2026];
}
