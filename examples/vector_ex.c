#include "../include/genccontainers/vector.h"

#include <stdio.h>

VEC_DEFINE(int, IntVec);

void int_print(const int *a)
{
    printf("%d ", *a);
}

int main(void)
{
    IntVec v;
    IntVec_init(&v);

    for (int i = 0; i < 10; ++i) {
        IntVec_push(&v, i);
    }

    IntVec_print(&v, int_print);

    IntVec_remove(&v, 5);

    IntVec_print(&v, int_print);

    IntVec_deinit(&v);
    return 0;
}
