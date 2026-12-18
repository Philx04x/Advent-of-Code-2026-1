#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/errno.h>

#include "./include/file_parser.h"
#include "include/digit_parser.h"
#include "include/utils.h"

#define INPUT_SIZE 8028
#define DIGIT_AMOUNT 2007

int main() {

    char file_buffer[INPUT_SIZE] = { 0 };
    const char* path = "<Full Path>/data/data.txt";

    const int parse_result = parse_file(path, file_buffer, sizeof(file_buffer));
    if (parse_result > 1) {
        printf("[main] Error: %s\n", strerror(errno));
        exit(1);
    }

    int digit_buffer[DIGIT_AMOUNT] = { 0 };
    const int digit_result = parse_digits(file_buffer, digit_buffer, INPUT_SIZE);
    if (digit_result < DIGIT_AMOUNT) {
        printf("[main] Error: Invalid Number of digits read: %d\n", digit_result);
        exit(1);
    }

    CountMap m = create_map(501);
    if (m.size == 0) {
        printf("[main] Error: %s\n", strerror(errno));
        exit(1);
    }


    for (int i = 0; i < DIGIT_AMOUNT; i++) {
        insert_map(&m, digit_buffer[i]);
    }

    sort_map(&m);

    puts("Most often:");
    for (int i = 0; i < 3; ++i) {
        const int elem = m.elem[i].key;
        const int count = m.elem[i].count;

        printf("#%d: %d mit Count: %d\n", i+1, elem, count);
    }

    puts("Least Often:");
    const int offset = m.offset;
    for (int i = 0; i < 3; ++i) {
        const int elem = m.elem[offset - 1 - i].key;
        const int count = m.elem[offset - 1 - i].count;

        printf("#%d: %d mit Count: %d\n", i+1, elem, count);
    }

    free_map(&m);

    return 0;
}
