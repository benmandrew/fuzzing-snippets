#include <stdint.h>

#include "sort.h"

#define MAX 256

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t n) {
    if (n > MAX) return -1;
    struct item xs[MAX], tmp[MAX];
    for (size_t i = 0; i < n; i++)
        xs[i] = (struct item){.key = data[i], .pos = (int)i};
#ifdef RAW
    /* Breaks merge's precondition, so every crash is a false alarm. */
    merge(xs, n / 2, xs + n / 2, n - n / 2, tmp);
#else
    sort(xs, n, tmp);
#endif
    return 0;
}
