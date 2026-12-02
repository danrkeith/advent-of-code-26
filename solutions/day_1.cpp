//
// Created by Daniel Keith on 2/12/2026.
//

#include "day_1.h"

#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

static std::vector<std::pair<int, int>> get_frequencies(const std::vector<int>& nums) {
    std::unordered_map<int, int> counts;
    for (int num : nums) {
        counts[num]++;
    }

    return std::vector<std::pair<int, int>>(counts.begin(), counts.end());
}

int multiple_of_three_most_common(const std::vector<int>& ids) {
    std::vector<std::pair<int, int>> frequency_pairs = get_frequencies(ids);

    std::ranges::partial_sort(
        frequency_pairs,
        frequency_pairs.begin() + 3,
        [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second > b.second;
        }
    );

    return frequency_pairs[0].first * frequency_pairs[1].first * frequency_pairs[2].first;
}

int multiple_of_three_least_common(const std::vector<int>& ids) {
    std::vector<std::pair<int, int>> frequency_pairs = get_frequencies(ids);

    std::ranges::partial_sort(
        frequency_pairs,
        frequency_pairs.begin() + 3,
        [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second < b.second;
        }
    );

    return frequency_pairs[0].first * frequency_pairs[1].first * frequency_pairs[2].first;
}
