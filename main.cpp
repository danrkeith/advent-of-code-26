#include <iostream>

#include "input.h"
#include "solutions/day_2.h"

int main() {
    const std::string program = read_string("inputs/day_2.txt");

    std::cout << distance_travelled_when_program_rearranged_for_max_distance(program) << std::endl;

    return 0;
}
