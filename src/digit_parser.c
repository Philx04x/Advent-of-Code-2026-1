//
// Created by Philipp Volkmer on 18.12.26.
//

#include "../include/digit_parser.h"

int parse_digits(const char* file_buffer, int* digit_buffer, int size) {
    int counter = 0;

    for (int it = 0; it < size - 3; it += 4) {
        const int hundreds = (file_buffer[it] - '0') * 100;
        const int tens = (file_buffer[it + 1] - '0') * 10;
        const int ones = file_buffer[it + 2] - '0';

        digit_buffer[counter++] = hundreds + tens + ones;
    }

    return counter;
}
