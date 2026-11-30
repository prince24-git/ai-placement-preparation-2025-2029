#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Open-addressed hash set storing integer values.
typedef struct {
    int value;
    int occupied;
} Entry;

static size_t hash_int(int value, size_t mask) {
    uint32_t x = (uint32_t)value;
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return (size_t)x & mask;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Enter a non-negative array size.\n");
        return 1;
    }
    if (n == 0) {
        puts("No duplicate found");
        return 0;
    }

    size_t capacity = 1;
    unsigned long long target = 2ULL * (unsigned)n;
    while ((unsigned long long)capacity < target) {
        if (capacity > SIZE_MAX / 2) {
            fprintf(stderr, "Input is too large.\n");
            return 1;
        }
        capacity *= 2;
    }
    if (capacity > SIZE_MAX / sizeof(Entry)) {
        fprintf(stderr, "Input is too large.\n");
        return 1;
    }

    Entry *table = calloc(capacity, sizeof(*table));
    if (table == NULL) {
        fprintf(stderr, "Unable to allocate hash table.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        int value;
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Could not read array element %d.\n", i + 1);
            free(table);
            return 1;
        }

        size_t index = hash_int(value, capacity - 1);
        while (table[index].occupied) {
            if (table[index].value == value) {
                printf("First duplicate: %d\n", value);
                free(table);
                return 0;
            }
            index = (index + 1) & (capacity - 1);
        }
        table[index].value = value;
        table[index].occupied = 1;
    }

    puts("No duplicate found");
    free(table);
    return 0;
}
