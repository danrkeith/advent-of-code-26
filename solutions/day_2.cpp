//
// Created by Daniel Keith on 2/12/2026.
//

#include "day_2.h"

#include <unordered_map>

constexpr std::string WAYPOINTS = "roygbv";

static std::unordered_map<char, int> get_waypoint_positions() {
    std::unordered_map<char, int> waypoint_positions;

    // Since the robot starts on the first waypoint, move this to the back.
    waypoint_positions[WAYPOINTS[0]] = WAYPOINTS.size();
    for (size_t i = 1; i < WAYPOINTS.size(); ++i) {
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

int distance_travelled_when_program_rearranged_for_max_distance(const std::string& program) {
    std::unordered_map<char, int> waypoint_positions = get_waypoint_positions();

    int earliest_waypoint_position = WAYPOINTS.size();
    int latest_waypoint_position = 1;

    for (char waypoint : program) {
        int waypoint_position = waypoint_positions[waypoint];

        earliest_waypoint_position = std::min(earliest_waypoint_position, waypoint_position);
        latest_waypoint_position = std::max(latest_waypoint_position, waypoint_position);

        // Break if the program visits every waypoint
        if (earliest_waypoint_position == 1 && latest_waypoint_position == WAYPOINTS.size()) {
            break;
        }
    }

    // Begin with assumption that every journey is max distance
    int distance = static_cast<int>(program.size()) * 6;

    // There will be a shorter journey when moving to an earlier position:
    // - When moving from beginning to first waypoint
    // - When moving from first waypoint to last gradually
    distance -= static_cast<int>(WAYPOINTS.size()) - latest_waypoint_position;
    distance -= latest_waypoint_position - earliest_waypoint_position;

    return distance;
}
