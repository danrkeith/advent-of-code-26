//
// Created by Daniel Keith on 7/12/2026.
//

#include "day_7.h"

#include <flat_set>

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

static Point midpoint(const Point& a, const Point& b) {
    return (a + b) / 2;
}

static Point string_to_point(const std::string& s) {
    const std::vector<std::string> parts = split(s, ',');

    return {std::stoi(parts[0]), std::stoi(parts[1])};
}

using LocationMap = std::unordered_map<std::string, Point>;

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

        Rule() : operation(Operation::At) {
        }
    };

    struct RuleComparator {
        bool operator()(const Rule& a, const Rule& b) const {
            return a.operation == Operation::At || b.operation == Operation::Midpoint;
        }
    };

    enum class Status {
        Found,
        Unfindable
    };
}

using RuleMap = std::unordered_map<std::string, std::flat_set<Rule, RuleComparator>>;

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

static std::pair<Status, Point> find(const std::string& target, RuleMap& rule_map) {
    for (const Rule& rule : rule_map[target]) {
        switch (rule.operation) {
            case Operation::At: {
                return {Status::Found, rule.prereq_point};
            }

            case Operation::Midpoint: {
                const auto& [a_status, a] = find(rule.prereq_a, rule_map);
                const auto& [b_status, b] = find(rule.prereq_b, rule_map);

                if (a_status == Status::Unfindable || b_status == Status::Unfindable) {
                    break;
                }

                return {Status::Found, midpoint(a, b)};
            }

            case Operation::Translation: {
                const auto& [a_status, a] = find(rule.prereq_a, rule_map);

                if (a_status == Status::Unfindable) {
                    break;
                }

                return {Status::Found, a + rule.prereq_point};
            }
        }
    }

    return {Status::Unfindable, {}};
}

static Point coordinates_of(const std::string& target, const std::vector<std::string>& instructions) {
    RuleMap rule_map;
    LocationMap location_map;

    for (const std::string& instruction : instructions) {
        Rule rule = string_to_rule(instruction);

        rule_map[rule.resolves].insert(rule);
    }

    return find(target, rule_map).second;
}

Point coordinates_of_shovel(const std::vector<std::string>& instructions) {
    return coordinates_of("SHOVEL", instructions);
}

Point coordinates_of_x(const std::vector<std::string>& instructions) {
    return coordinates_of("X", instructions);
}
