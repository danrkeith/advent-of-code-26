//
// Created by Daniel Keith on 6/12/2026.
//

#include "day_6.h"

#include <queue>
#include <unordered_set>

int center_node(const std::unordered_map<int, std::vector<int>>& connections) {
    std::unordered_map<int, std::vector<int>> complete_connections;

    for (std::pair<int, std::vector<int>> connection : connections) {
        for (const int adjacency : connection.second) {
            complete_connections[connection.first].push_back(adjacency);
            complete_connections[adjacency].push_back(connection.first);
        }
    }

    // Collect corners
    std::vector<int> corners;
    for (const auto& [node, connected_nodes] : complete_connections) {
        if (connected_nodes.size() == 2) {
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

        for (const int connected_node : complete_connections[current]) {
            if (!dist_to_node.contains(connected_node)) {
                dist_to_node[connected_node] = dist_to_node[current] + 1;
                node_queue.push(connected_node);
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
