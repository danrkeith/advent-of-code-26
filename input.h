//
// Created by Daniel Keith on 2/12/2026.
//

#ifndef ADVENT_OF_CODE_26_INPUT_H
#define ADVENT_OF_CODE_26_INPUT_H
#include <unordered_map>
#include <vector>


std::vector<int> read_ints(const std::string& file_path);

std::string read_string(const std::string& file_path);

std::vector<std::string> read_string_and_split(const std::string& file_path, char delimiter = ' ');

std::vector<std::string> read_strings(const std::string& file_path);

std::vector<std::vector<bool>> read_boolean_grid(const std::string& file_path, char true_char = '#');

std::unordered_map<int, std::vector<int>> read_map_of_vectors(
    const std::string& file_path,
    char map_separator = '-',
    char vector_separator = ','
);


#endif //ADVENT_OF_CODE_26_INPUT_H
