//
// Created by Daniel Keith on 3/12/2026.
//

#include "day_3.h"

int number_of_squares(const std::vector<std::vector<bool>>& grid) {
    int count = 0;

    for (int y = 0; y < grid.size(); y++) {
        std::vector<int> previous_indices_in_row;

        for (int x = 0; x < grid[y].size(); x++) {
            if (grid[y][x]) {
                // Try to make a square with each previous node in the row, checking below
                for (const int prev_x : previous_indices_in_row) {
                    const int square_size = x - prev_x;
                    const int lower_y = y + square_size;

                    if (
                        lower_y < grid.size()
                        && grid[lower_y][prev_x]
                        && grid[lower_y][x]
                    ) {
                        count++;
                    }
                }

                previous_indices_in_row.push_back(x);
            }
        }
    }

    return count;
}
