#include <stddef.h>
#include <stdint.h>

size_t steps;

void quicksort(uint8_t *xs, size_t n) {
    if (n < 2) return;
    uint8_t pivot = xs[0];
    size_t mid = 0;
    for (size_t i = 1; i < n; i++) {
        steps++;
        if (xs[i] < pivot) {
            uint8_t x = xs[i];
            xs[i] = xs[++mid];
            xs[mid] = x;
        }
    }
    xs[0] = xs[mid];
    xs[mid] = pivot;
    quicksort(xs, mid);
    quicksort(xs + mid + 1, n - mid - 1);
}
