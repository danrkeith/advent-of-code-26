//
// Created by Daniel Keith on 2/12/2026.
//

#include "input.h"

#include <fstream>
#include <iostream>
#include <sstream>

std::vector<int> read_ints(const std::string& file_path) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file at " << std::filesystem::absolute(file_path) << "\n";
    }

    std::vector<int> ints;

    int current;
    while (file >> current) {
        ints.push_back(current);
    }

    return ints;
}

std::string read_string(const std::string& file_path) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file at " << std::filesystem::absolute(file_path) << "\n";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}
