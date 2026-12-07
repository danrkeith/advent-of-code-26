//
// Created by Daniel Keith on 7/12/2026.
//

#include "day_7.h"
#include "../util.h"

#include <ranges>
#include <unordered_map>

using Point = std::pair<int, int>;
using InstructionMap = std::unordered_map<std::string, std::vector<std::string>>;
using LocationMap = std::unordered_map<std::string, Point>;

static InstructionMap map_instructions(const std::vector<std::string>& instructions) {
    InstructionMap mapped_instructions;

    for (const std::string& instruction : instructions) {
        std::vector<std::string> parts = split(instruction, " is ");
        mapped_instructions[parts[0]].push_back(parts[1]);
    }

    return mapped_instructions;
}

static Point string_to_point(const std::string& s) {
    const std::vector<std::string> parts = split(s, ',');

    return {std::stoi(parts[0]), std::stoi(parts[1])};
}

static Point find_with_location_map(
    const std::string& target,
    LocationMap& location_map,
    InstructionMap& instruction_map
);

static Point find(const std::string& target, LocationMap& location_map, InstructionMap& instruction_map) {
    for (const std::string& instruction : instruction_map[target]) {
        switch (instruction[0]) {
            // At
            case 'a':
                return string_to_point(instruction.substr(3));

            // Between
            case 'b': {
                const std::vector<std::string> instruction_parts = split(instruction.substr(8), " and ");

                const Point a = find_with_location_map(instruction_parts[0], location_map, instruction_map);
                const Point b = find_with_location_map(instruction_parts[1], location_map, instruction_map);

                if (a == Point{-1, -1} || b == Point{-1, -1}) {
                    break;
                }

                return {(a.first + b.first) / 2, (a.second + b.second) / 2};
            }

            // From
            default: {
                const std::vector<std::string> instruction_parts = split(instruction, " from ");

                const Point from = find_with_location_map(instruction_parts[1], location_map, instruction_map);
                if (from == Point{-1, -1}) {
                    break;
                }

                const Point translation = string_to_point(instruction_parts[0]);

                return {from.first + translation.first, from.second + translation.second};
            }
        }
    }

    return {-1, -1};
}

static Point find_with_location_map(
    const std::string& target,
    LocationMap& location_map,
    InstructionMap& instruction_map
) {
    if (location_map.contains(target)) {
        return location_map[target];
    }

    Point point = find(target, location_map, instruction_map);

    location_map[target] = point;
    return point;
}

Point coordinates_of_shovel(const std::vector<std::string>& instructions) {
    InstructionMap instruction_map = map_instructions(instructions);

    LocationMap location_map;

    return find_with_location_map("SHOVEL", location_map, instruction_map);
}
