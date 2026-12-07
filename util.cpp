//
// Created by Daniel Keith on 7/12/2026.
//

#include "util.h"

#include <ranges>
#include <string>
#include <vector>

std::vector<std::string> split(const std::string& str, const std::string& delim) {
    return str
        | std::views::split(delim)
        | std::ranges::to<std::vector<std::string>>();
}

std::vector<std::string> split(const std::string& str, const char delim) {
    return split(str, std::string(1, delim));
}
