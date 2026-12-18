//
// Created by Philipp Volkmer on 18.12.26.
//

#ifndef AOC_1_UTILS_H
#define AOC_1_UTILS_H

typedef struct {
    int key;
    int count;
} CountMapElement;

typedef struct {
    int size;
    int offset;
    CountMapElement* elem;
} CountMap;

CountMap create_map(const int size);

void free_map(CountMap* m);

int calc_map_key(int value);

int insert_map(CountMap* m, int value);

CountMapElement* get_map_element(CountMap* m, int key);

void print_map(CountMap* m);

void sort_map(CountMap* m);

#endif //AOC_1_UTILS_H
