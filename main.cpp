#include <iostream>

#include "input.h"
#include "solutions/day_1.h"
#include "solutions/day_2.h"
#include "solutions/day_3.h"
#include "solutions/day_4.h"
#include "solutions/day_5.h"
#include "solutions/day_6.h"
#include "solutions/day_7.h"

static void day_1() {
    const std::vector<int> ids = read_ints("inputs/day_1.txt");

    std::cout << "Product of three most common ids: " << product_of_three_most_common(ids) << std::endl;
    std::cout << "Product of three least common ids: " << product_of_three_least_common(ids) << std::endl;
}

static void day_2() {
    const std::string program = read_string("inputs/day_2.txt");

    std::cout << "Distance travelled given program: " << distance_travelled_given_program(program) << std::endl;
    std::cout << "Distance travelled when program is rearranged for max distance: " <<
            distance_travelled_when_program_is_rearranged_for_max_distance(program) << std::endl;
}

static void day_3() {
    const std::vector<std::vector<bool>> grid = read_boolean_grid("inputs/day_3.txt");

    std::cout << "Number of squares: " << number_of_squares(grid) << std::endl;
    std::cout << "Number of squares including rotations: " << number_of_squares_including_rotations(grid) << std::endl;
}

static void day_4() {
    const std::vector<std::string> barcodes = read_strings("inputs/day_4.txt");

    std::cout << "Minimum instructions as separate barcodes: " << minimum_instructions(barcodes) << std::endl;
    std::cout << "Minimum instructions as one barcode: " << minimum_instructions_as_one_barcode(barcodes) << std::endl;
}

static void day_5() {
    const std::vector<std::string> buttons = read_string_and_split("inputs/day_5.txt");

    std::cout << "Sum of reachable numbers in 3 presses: " << sum_of_reachable_numbers_in_3_presses(buttons) << std::endl;
    std::cout << "Sum of reachable numbers not exceeding 4 digits: " << sum_of_reachable_numbers_not_exceeding_4_digits(buttons) << std::endl;
}

static void day_6() {
    const std::unordered_map<int, std::vector<int>> connections = read_map_of_vectors("inputs/day_6.txt");

    std::cout << "Center node: " << center_node(connections) << std::endl;

    const std::pair<int, int> coordinates = coordinate_of_node_2026(connections);
    std::cout << "Coordinate of node 2026: " << coordinates.first << "," << coordinates.second << std::endl;
}

static void day_7() {
    const std::vector<std::string> instructions = read_strings("inputs/day_7.txt");

    const std::pair<int, int> shovel_coordinates = coordinates_of_shovel(instructions);
    std::cout << "Coordinates of shovel: " << shovel_coordinates.first << "," << shovel_coordinates.second << std::endl;

    const std::pair<int, int> x_coordinates = coordinates_of_x(instructions);
    std::cout << "Coordinates of x: " << x_coordinates.first << "," << x_coordinates.second << std::endl;
}

int main() {
    int day;

    while (
        std::cout << "Day: "
        && std::cin >> day
        && day != -1
    ) {
        switch (day) {
            case 1:
                day_1();
                break;
            case 2:
                day_2();
                break;
            case 3:
                day_3();
                break;
            case 4:
                day_4();
                break;
            case 5:
                day_5();
                break;
            case 6:
                day_6();
                break;
            case 7:
                day_7();
                break;
            default:
                std::cout << "Invalid day" << std::endl;
        }

        std::cout << std::endl;
    }

    return 0;
}
