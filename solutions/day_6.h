//
// Created by Daniel Keith on 6/12/2026.
//

#ifndef ADVENT_OF_CODE_26_DAY_6_H
#define ADVENT_OF_CODE_26_DAY_6_H
#include <unordered_map>
#include <vector>


int center_node(const std::unordered_map<int, std::vector<int>>& connections);

std::pair<int, int> coordinate_of_node_2026(
    const std::unordered_map<int, std::vector<int>>& connections,
    const std::pair<int, int>& node_1_coordinate = {47, 30},
    const std::pair<int, int>& node_2_coordinate = {29, 59},
    const std::pair<int, int>& node_3_coordinate = {56, 35}
);


#endif //ADVENT_OF_CODE_26_DAY_6_H
