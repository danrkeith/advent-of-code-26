//
// Created by Daniel Keith on 2/12/2026.
//

#include "day_2.h"

#include <unordered_map>

constexpr std::string WAYPOINTS = "roygbv";
constexpr int MAX_WAYPOINT_POSITION = WAYPOINTS.size() - 1;

static std::unordered_map<char, int> get_waypoint_positions() {
    std::unordered_map<char, int> waypoint_positions;

    for (size_t i = 0; i < WAYPOINTS.size(); ++i) {
        waypoint_positions[WAYPOINTS[i]] = static_cast<int>(i);
    }

    return waypoint_positions;
}

int distance_travelled_given_program(const std::string& program) {
    std::unordered_map<char, int> waypoint_positions = get_waypoint_positions();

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

int distance_travelled_when_program_is_rearranged_for_max_distance(const std::string& program) {
    std::unordered_map<char, int> waypoint_positions = get_waypoint_positions();

    int earliest_waypoint_position = MAX_WAYPOINT_POSITION;

    for (char waypoint : program) {
        int waypoint_position = waypoint_positions[waypoint];

        earliest_waypoint_position = std::min(earliest_waypoint_position, waypoint_position);

        if (earliest_waypoint_position == 0) {
            break;
        }
    }

    // Begin with assumption that every journey is max distance
    int distance = static_cast<int>(program.size()) * 6;

    // There will be a shorter journey when moving to an earlier position
    distance -= MAX_WAYPOINT_POSITION - earliest_waypoint_position;

    return distance;
}
