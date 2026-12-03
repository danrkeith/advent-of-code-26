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

std::vector<std::vector<bool>> read_boolean_grid(const std::string& file_path, const char true_char) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file at " << std::filesystem::absolute(file_path) << "\n";
    }

    std::vector<std::vector<bool>> grid;

    std::string line;
    while (std::getline(file, line)) {
        std::vector<bool> row;

        for (const char c : line) {
            row.push_back(c == true_char);
        }

        grid.push_back(row);
    }

    return grid;
}
