//
// Created by Daniel Keith on 5/12/2026.
//

#include "day_5.h"

#include <algorithm>
#include <map>
#include <queue>
#include <ranges>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>


static std::vector<std::string> split(const std::string& str, const char del) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, del)) {
        tokens.push_back(token);
    }

    return tokens;
}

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

int sum_of_reachable_numbers_in_3_presses(const std::string& buttons_str) {
    const std::vector<std::string> buttons = split(buttons_str, ' ');

    std::queue<int> screen_queue;
    std::unordered_map<int, int> dist_to_screen;
    screen_queue.push(0);
    dist_to_screen[0] = 0;

    // Breadth-first search
    while (!screen_queue.empty()) {
        const int current = screen_queue.front();
        screen_queue.pop();

        // Never press a button more than thrice
        if (dist_to_screen[current] == 3) continue;

        // Hit another button
        for (const std::string& button : buttons) {
            const int neighbour = apply_button(current, button);

            if (!dist_to_screen.contains(neighbour)) {
                dist_to_screen[neighbour] = dist_to_screen[current] + 1;
                screen_queue.push(neighbour);
            }
        }
    }

    // Sum all encountered screens
    int sum = 0;
    for (const int screen : dist_to_screen | std::views::keys) {
        sum += screen;
    }
    return sum;
}

int sum_of_reachable_numbers_not_exceeding_4_digits(const std::string& buttons_str) {
    const std::vector<std::string> buttons = split(buttons_str, ' ');

    std::queue<int> screen_queue;
    std::unordered_set<int> visited_screens;
    screen_queue.push(0);
    visited_screens.insert(0);

    // Breadth-first search
    while (!screen_queue.empty()) {
        const int current = screen_queue.front();
        screen_queue.pop();

        // Hit another button
        for (const std::string& button : buttons) {
            const int neighbour = apply_button(current, button);

            // Never exceed 4 digits
            if (neighbour > 9999) continue;

            if (!visited_screens.contains(neighbour)) {
                visited_screens.insert(neighbour);
                screen_queue.push(neighbour);
            }
        }
    }

    // Sum all encountered screens
    int sum = 0;
    for (const int screen : visited_screens) {
        sum += screen;
    }
    return sum;
}
