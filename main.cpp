#include <iostream>
#include <vector>

#include "input.h"


int main() {
    std::vector<int> ints = read_ints("inputs/day_1.txt");

    for (int n : ints) {
        std::cout << n << std::endl;
    }

    return 0;
}
