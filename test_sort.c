/* The tests a careful person writes by hand. They all pass. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sort.h"

#define MAX 1000

static int by_key_then_pos(const void *p, const void *q) {
    const struct item *x = p, *y = q;
    if (x->key != y->key) return x->key < y->key ? -1 : 1;
    return (x->pos > y->pos) - (x->pos < y->pos);
}

/* Checks the sorted output against the C library's, positions included. */
static void check(const int *keys, size_t n) {
    static struct item got[MAX], want[MAX], tmp[MAX];
    for (size_t i = 0; i < n; i++)
        got[i] = want[i] = (struct item){.key = keys[i], .pos = (int)i};
    sort(got, n, tmp);
    qsort(want, n, sizeof *want, by_key_then_pos);
    if (n > 0 && memcmp(got, want, n * sizeof *got) != 0) {
        printf("wrong order for %zu items\n", n);
        exit(1);
    }
}

#define CHECK(...) check((int[]){__VA_ARGS__}, \
                         sizeof((int[]){__VA_ARGS__}) / sizeof(int))

int main(void) {
    static int xs[MAX];
    check(xs, 0);
    CHECK(1);
    CHECK(2, 1);
    CHECK(3, 1, 2);
    CHECK(5, 4, 3, 2, 1);
    CHECK(-1, 0, -5, 3, -2);
    CHECK(1, 1, 1, 1);                 /* all equal */
    CHECK(2, 1, 2, 1, 3, 1, 2);        /* ties keep their order */
    CHECK(3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7, 9, 3);
    for (int i = 0; i < MAX; i++) xs[i] = i;
    check(xs, MAX);                    /* already sorted */
    for (int i = 0; i < MAX; i++) xs[i] = MAX - i;
    check(xs, MAX);                    /* reversed */
    puts("11 hand-written tests passed");

    srand(1);
    for (int round = 0; round < 10000; round++) {
        for (int i = 0; i < MAX; i++) xs[i] = rand();
        check(xs, MAX);
    }
    puts("10000 random arrays of 1000 numbers passed");
    return 0;
}
