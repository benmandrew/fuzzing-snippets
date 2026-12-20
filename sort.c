#include "sort.h"

#include <assert.h>
#include <stdbool.h>
#include <string.h>

static bool in_order(struct item x, struct item y) {
#ifdef WEAK
    return x.key <= y.key;
#else
    return x.key < y.key || (x.key == y.key && x.pos < y.pos);
#endif
}

static bool is_sorted(const struct item *xs, size_t n) {
    for (size_t i = 1; i < n; i++)
        if (!in_order(xs[i - 1], xs[i])) return false;
    return true;
}

/* How many of the sorted items go before this key? */
static size_t before(const struct item *xs, size_t n, int key) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
#ifdef FIXED
        if (xs[mid].key <= key) lo = mid + 1;
#else
        if (xs[mid].key < key) lo = mid + 1;
#endif
        else hi = mid;
    }
    return lo;
}

void merge(const struct item *a, size_t n,
           const struct item *b, size_t m, struct item *out) {
    assert(is_sorted(a, n) && is_sorted(b, m));

    size_t i = 0, j = 0, k = 0, streak = 0;
    while (i < n && j < m) {
        if (a[i].key <= b[j].key) {
            out[k++] = a[i++];
            streak++;
        } else {
            out[k++] = b[j++];
            streak = 0;
        }
        if (streak == 7) {
            size_t run = before(a + i, n - i, b[j].key);
            memcpy(out + k, a + i, run * sizeof *a);
            i += run;
            k += run;
            out[k++] = b[j++];
            streak = 0;
        }
    }
    while (i < n) out[k++] = a[i++];
    while (j < m) out[k++] = b[j++];

    assert(is_sorted(out, n + m));
}

void sort(struct item *xs, size_t n, struct item *tmp) {
    if (n < 2) return;
    size_t mid = n / 2;
    sort(xs, mid, tmp);
    sort(xs + mid, n - mid, tmp);
    merge(xs, mid, xs + mid, n - mid, tmp);
    memcpy(xs, tmp, n * sizeof *xs);
}
