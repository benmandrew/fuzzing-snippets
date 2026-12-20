#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX 256

extern size_t steps;
void quicksort(uint8_t *xs, size_t n);

/* The bound is FACTOR * n * ceil(log2(n)). */
#ifndef FACTOR
#define FACTOR 4
#endif

static size_t ceil_log2(size_t n) {
    size_t bits = 0;
    while (((size_t)1 << bits) < n) bits++;
    return bits;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size > MAX) return -1;
    uint8_t xs[MAX];
    memcpy(xs, data, size);
    steps = 0;
    quicksort(xs, size);
    if (steps > FACTOR * size * ceil_log2(size)) {
        fprintf(stderr, "too slow: %zu steps for %zu bytes\n", steps, size);
        abort();
    }
    return 0;
}
