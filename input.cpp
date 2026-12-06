//
// Created by Daniel Keith on 2/12/2026.
//

#include "input.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

static std::vector<std::string> split(const std::string& str, const char del) {
    std::stringstream ss(str);
    std::vector<std::string> tokens;

    std::string token;
    while (std::getline(ss, token, del)) {
        tokens.push_back(token);
    }

    return tokens;
}

static void print_file_not_open_error(const std::string& file_path) {
    std::cerr << "Error: Could not open file at " << std::filesystem::absolute(file_path) << "\n";
}

std::vector<int> read_ints(const std::string& file_path) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        print_file_not_open_error(file_path);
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
        print_file_not_open_error(file_path);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

std::vector<std::string> read_string_and_split(const std::string& file_path, const char delimiter) {
    return split(read_string(file_path), delimiter);
}

std::vector<std::string> read_strings(const std::string& file_path) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        print_file_not_open_error(file_path);
    }

    std::vector<std::string> strings;

    std::string line;
    while (std::getline(file, line)) {
        strings.push_back(std::move(line));
    }

    return strings;
}

std::vector<std::vector<bool>> read_boolean_grid(const std::string& file_path, const char true_char) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        print_file_not_open_error(file_path);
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

std::unordered_map<int, std::vector<int>> read_map_of_vectors(
    const std::string& file_path,
    const char map_separator,
    const char vector_separator
) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        print_file_not_open_error(file_path);
    }

    std::unordered_map<int, std::vector<int>> map_of_vectors;

    std::string line;
    while (std::getline(file, line)) {
        std::vector<std::string> map_parts = split(line, map_separator);
        int key = std::stoi(map_parts[0]);

        std::vector<std::string> vector_parts = split(map_parts[1], vector_separator);
        std::vector<int> value;
        value.reserve(vector_parts.size());
        for (const std::string& part : vector_parts) {
            value.push_back(std::stoi(part));
        }

        map_of_vectors[key] = value;
    }

    return map_of_vectors;
}
