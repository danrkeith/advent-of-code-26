//
// Created by Daniel Keith on 3/12/2026.
//

#include "day_3.h"

#include <iostream>

static bool is_node(const std::vector<std::vector<bool>>& grid, const int x, const int y) {
    return y < grid.size()
           && x < grid[y].size()
           && grid[y][x];
}

int number_of_squares(const std::vector<std::vector<bool>>& grid) {
    int count = 0;

    for (int y = 0; y < grid.size(); y++) {
        std::vector<int> previous_nodes_in_row;

        for (int x = 0; x < grid[y].size(); x++) {
            if (grid[y][x]) {
                // Assume this is the top-right node - try to make a square with each possible top-left node
                for (const int left_x : previous_nodes_in_row) {
                    const int square_size = x - left_x;
                    const int bottom_y = y + square_size;

                    if (
                        is_node(grid, left_x, bottom_y)
                        && is_node(grid, x, bottom_y)
                    ) {
                        count++;
                    }
                }

                previous_nodes_in_row.push_back(x);
            }
        }
    }

    return count;
}

int number_of_squares_including_rotations(const std::vector<std::vector<bool>>& grid) {
    int count = 0;

    std::vector<std::vector<int>> previous_nodes_in_cols(grid.size());

    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[y].size(); x++) {
            if (grid[y][x]) {
                // Assume this is the higher right-most node (i.e. top-right) - find the top-left in earlier columns
                for (int top_left_x = 0; top_left_x < x; top_left_x++) {
                    for (const int top_left_y : previous_nodes_in_cols[top_left_x]) {
                        const int top_side_x_offset = x - top_left_x;
                        const int top_side_y_offset = y - top_left_y;

                        const int bottom_left_x = top_left_x - top_side_y_offset;
                        const int bottom_left_y = top_left_y + top_side_x_offset;

                        const int bottom_right_x = x - top_side_y_offset;
                        const int bottom_right_y = y + top_side_x_offset;

                        if (
                            is_node(grid, bottom_left_x, bottom_left_y)
                            && is_node(grid, bottom_right_x, bottom_right_y)
                        ) {
                            count++;
                        }
                    }
                }

                previous_nodes_in_cols[x].push_back(y);
            }
        }
    }

    return count;
}
