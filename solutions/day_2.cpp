//
// Created by Daniel Keith on 2/12/2026.
//

#include "day_2.h"

#include <unordered_map>

constexpr std::string WAYPOINTS = "roygbv";

int distance_travelled_given_program(const std::string& program) {
    std::unordered_map<char, int> waypoint_positions;

    // Since the robot starts on the first waypoint, move this to the back.
    waypoint_positions[WAYPOINTS[0]] = WAYPOINTS.size();
    for (size_t i = 1; i < WAYPOINTS.size(); ++i) {
        waypoint_positions[WAYPOINTS[i]] = static_cast<int>(i);
    }

    int distance = 0;
    int previous_waypoint_position = 0;

    for (char waypoint : program) {
        const int current_waypoint_position = waypoint_positions[waypoint];
        const int difference = current_waypoint_position - previous_waypoint_position;

        distance += difference;
        if (difference <= 0) {
            distance += WAYPOINTS.size();
        }

        previous_waypoint_position = current_waypoint_position;
    }

    return distance;
}
