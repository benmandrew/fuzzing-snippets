#include <stddef.h>

/* An item remembers where it started, so that a tie can be checked. */
struct item {
    int key;
    int pos;
};

void sort(struct item *xs, size_t n, struct item *tmp);
void merge(const struct item *a, size_t n,
           const struct item *b, size_t m, struct item *out);
