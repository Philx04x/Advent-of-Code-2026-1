//
// Created by Philipp Volkmer on 18.12.26.
//
#include "../include/utils.h"

#include <stdio.h>
#include <stdlib.h>

CountMap create_map(const int size) {
    CountMap m = { 0 };

    void* map_elem = calloc(size, sizeof(CountMapElement));
    if (map_elem == NULL || map_elem == nullptr) {
        perror("[utils] Error: failed to allocate map on the heap");
        return m;
    }

    m.size = size;
    m.offset = 0;
    m.elem = map_elem;

    return m;

}

void free_map(CountMap* m) {
    free(m->elem);
}

int insert_map(CountMap* m, int value) {
    const int key = calc_map_key(value);

    CountMapElement* el = get_map_element(m, key);

    if (el == nullptr) {
        const CountMapElement me = {
            .key = key,
            .count = 1
        };

        m->elem[m->offset] = me;
        m->offset++;

        return 1;
    }

    el->count++;

    return 0;
}

CountMapElement* get_map_element(CountMap* m, int key) {
    for (int i = 0; i < m->offset; i++) {
        if (m->elem[i].key == key) {
            return &m->elem[i];
        }
    }

    return nullptr;
}

int calc_map_key(int value) {
    return value;
}

int comp_map_elem(const void* a, const void* b) {
    const CountMapElement* el_a = a;
    const CountMapElement* el_b = b;

    return (el_b->count > el_a->count) - (el_b->count < el_a->count);
}

void sort_map(CountMap* m) {
    qsort(
        m->elem,
        m->offset,
        sizeof(CountMapElement),
        comp_map_elem
    );
}

void print_map(CountMap* m) {
    for (int i = 0; i < m->offset; ++i) {
        printf("Digit: %d; Counter: %d\n", m->elem[i].key, m->elem[i].count);
    }
}