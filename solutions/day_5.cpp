//
// Created by Daniel Keith on 5/12/2026.
//

#include "day_5.h"

#include <algorithm>
#include <format>
#include <map>


static int value_of(const char c) {
    return c - '0';
}

static int append(const int screen, const char c) {
    return screen * 10 + value_of(c);
}

static int multiply(const int screen, const char c) {
    return screen * value_of(c);
}

static int divide(const int screen, const char c) {
    return screen / value_of(c);
}

static int find_and_replace(const int screen, const char find, const char replace) {
    std::string screen_rep = std::to_string(screen);
    std::ranges::replace(screen_rep, find, replace);
    return std::stoi(screen_rep);
}

static int convert_to_octal(int screen) {
    int result = 0;
    int place = 1;

    while (screen != 0) {
        result += (screen % 8) * place;
        screen /= 8;
        place *= 10;
    }

    return result;
}

static int backspace(const int screen) {
    return screen / 10;
}

static int apply_button(const int screen, const std::string& button) {
    switch (button[1]) {
        case '*':
            return multiply(screen, button[2]);
        case '/':
            return divide(screen, button[2]);
        case 'o':
            return convert_to_octal(screen);
        case 'b':
            return backspace(screen);
        default:
            switch (button[2]) {
                case '-':
                    return find_and_replace(screen, button[1], button[4]);
                default:
                    return append(screen, button[1]);
            }
    }
}

int sum_of_reachable_numbers(const std::string& buttons) {
    int screen = 0;

    screen = apply_button(screen, "[9]");
    screen = apply_button(screen, "[*6]");
    screen = apply_button(screen, "[/3]");
    screen = apply_button(screen, "[1->3]");
    screen = apply_button(screen, "[oct]");
    screen = apply_button(screen, "[bksp]");

    return 0;
}
