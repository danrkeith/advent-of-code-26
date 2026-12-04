//
// Created by Daniel Keith on 4/12/2026.
//

#include "day_4.h"

constexpr char WILDCARD = '?';

static bool matches(const char a, const char b) {
    return a == b || a == WILDCARD || b == WILDCARD;
}

static bool instructions_are_valid(const std::string& barcode, std::string instructions, const int start) {
    for (int bar_i = start; bar_i < barcode.size(); ++bar_i) {
        const int ins_i = bar_i % static_cast<int>(instructions.size());

        if (instructions[ins_i] == WILDCARD) {
            instructions[ins_i] = barcode[bar_i];
        }

        if (!matches(barcode[bar_i], instructions[ins_i])) {
            return false;
        }
    }

    return true;
}

static int minimum_instructions(const std::string& barcode) {
    std::string instructions{barcode[0]};

    for (int i = 1; i < barcode.size(); ++i) {
        if (matches(barcode[i], instructions[0])) {
            // Try pattern on rest of barcode
            if (instructions_are_valid(barcode, instructions, i)) {
                return static_cast<int>(instructions.size());
            }
        }

        instructions.push_back(barcode[i]);
    }

    return static_cast<int>(instructions.size());
}

int minimum_instructions(const std::vector<std::string>& barcodes) {
    int sum = 0;

    for (const std::string& barcode : barcodes) {
        sum += minimum_instructions(barcode);
    }

    return sum;
}

int minimum_instructions_as_one_barcode(const std::vector<std::string>& barcodes) {
    std::string barcode;

    for (const std::string& segment : barcodes) {
        barcode += segment;
    }

    return minimum_instructions(barcode);
}
