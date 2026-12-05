//
// Created by Daniel Keith on 5/12/2026.
//

#include "day_5.h"

#include <algorithm>
#include <format>


static void append(std::string& screen, const char c) {
    if (screen == "0") {
        screen = c;
    } else {
        screen += c;
    }
}

static void multiply(std::string& screen, const char c) {
    int screen_value = std::stoi(screen);
    screen_value *= c - '0';
    screen = std::to_string(screen_value);
}

static void divide(std::string& screen, const char c) {
    int screen_value = std::stoi(screen);
    screen_value /= c - '0';
    screen = std::to_string(screen_value);
}

static void convert_to_octal(std::string& screen) {
    int screen_value = std::stoi(screen);
    screen = std::format("{:o}", screen_value);
}

static void backspace(std::string& screen) {
    if (screen.size() == 1) {
        screen = "0";
    } else {
        screen.pop_back();
    }
}

static void apply_button(std::string& screen, const std::string& button) {
    switch (button[1]) {
        case '*':
            multiply(screen, button[2]);
            break;
        case '/':
            divide(screen, button[2]);
            break;
        case 'o':
            convert_to_octal(screen);
            break;
        case 'b':
            backspace(screen);
            break;
        default:
            switch (button[2]) {
                case '-':
                    std::ranges::replace(screen, button[1], button[4]);
                    break;
                default:
                    append(screen, button[1]);
            }
    }
}

int sum_of_reachable_numbers(const std::string& buttons) {
    std::string screen = "0";

    return 0;
}
