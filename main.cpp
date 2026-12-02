#include <iostream>
#include <vector>

#include "solutions/day_1.h"
#include "input.h"

int main() {
    const std::vector<int> ids = read_ints("inputs/day_1.txt");

    std::cout << multiple_of_three_most_common(ids) << std::endl;
    std::cout << multiple_of_three_least_common(ids) << std::endl;

    return 0;
}
