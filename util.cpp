//
// Created by Daniel Keith on 7/12/2026.
//

#include "util.h"

#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> split(const std::string& str, const char del) {
    std::stringstream ss(str);
    std::vector<std::string> tokens;

    std::string token;
    while (std::getline(ss, token, del)) {
        tokens.push_back(token);
    }

    return tokens;
}
