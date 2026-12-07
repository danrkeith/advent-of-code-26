//
// Created by Daniel Keith on 7/12/2026.
//

#include "day_7.h"
#include "../util.h"

#include <ranges>
#include <unordered_map>

using Point = std::pair<int, int>;

static Point operator+(const Point& a, const Point& b) {
    return {a.first + b.first, a.second + b.second};
}

static Point operator/(const Point& a, const int b) {
    return {a.first / b, a.second / b};
}

namespace {
    enum class Operation {
        At,
        Translation,
        Midpoint
    };

    struct Rule {
        std::string resolves;
        Operation operation;
        std::string prereq_a;
        std::string prereq_b;
        Point prereq_point;

        Rule() : operation(Operation::At) {}
    };
}

using RuleMap = std::unordered_map<std::string, std::vector<Rule>>;
using LocationMap = std::unordered_map<std::string, Point>;

static Point string_to_point(const std::string& s) {
    const std::vector<std::string> parts = split(s, ',');

    return {std::stoi(parts[0]), std::stoi(parts[1])};
}

static Rule string_to_rule(const std::string& s) {
    Rule rule;

    const std::vector<std::string> parts = split(s, " is ");
    rule.resolves = parts[0];

    switch (parts[1][0]) {
        case 'a': {
            rule.operation = Operation::At;
            rule.prereq_point = string_to_point(parts[1].substr(3));
            break;
        }
        case 'b': {
            rule.operation = Operation::Midpoint;

            const std::vector<std::string> inner_parts = split(parts[1].substr(8), " and ");
            rule.prereq_a = inner_parts[0];
            rule.prereq_b = inner_parts[1];

            break;
        }
        default: {
            rule.operation = Operation::Translation;

            const std::vector<std::string> inner_parts = split(parts[1], " from ");
            rule.prereq_point = string_to_point(inner_parts[0]);
            rule.prereq_a = inner_parts[1];

            break;
        }
    }

    return rule;
}

static Point find_with_location_map(
    const std::string& target,
    LocationMap& location_map,
    RuleMap& rule_map
);

static Point find(const std::string& target, LocationMap& location_map, RuleMap& rule_map) {
    for (const Rule& rule : rule_map[target]) {
        switch (rule.operation) {
            case Operation::At:
                return rule.prereq_point;

            case Operation::Midpoint:
                return (
                           find_with_location_map(rule.prereq_a, location_map, rule_map)
                           + find_with_location_map(rule.prereq_b, location_map, rule_map)
                       ) / 2;

            case Operation::Translation: {
                return find_with_location_map(rule.prereq_a, location_map, rule_map) + rule.prereq_point;
            }
        }
    }

    return {-1, -1};
}

static Point find_with_location_map(
    const std::string& target,
    LocationMap& location_map,
    RuleMap& rule_map
) {
    if (location_map.contains(target)) {
        return location_map[target];
    }

    Point point = find(target, location_map, rule_map);

    location_map[target] = point;
    return point;
}

Point coordinates_of_shovel(const std::vector<std::string>& instructions) {
    RuleMap rule_map;
    LocationMap location_map;


    for (const std::string& instruction : instructions) {
        Rule rule = string_to_rule(instruction);

        if (rule.operation == Operation::At) {
            // Resolve At operations on this pass through
            location_map[rule.resolves] = rule.prereq_point;
        } else {
            rule_map[rule.resolves].push_back(rule);
        }
    }


    return find_with_location_map("SHOVEL", location_map, rule_map);
}
