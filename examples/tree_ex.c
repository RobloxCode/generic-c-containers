#include "../include/genccontainers/tree.h"

TREE_DEFINE(int, IntTree, IntNode)

int int_compare(const int *a, const int *b)
{
    if (*a < *b) {
        return -1;
    }

    if (*a == *b) {
        return 0;
    }

    return 1;
}

void int_print(const int *a)
{
    printf("%d ", *a);
}

int main(void)
{
    IntTree t;
    IntTree_init(&t);

    IntTree_insert(&t, 10, int_compare);
    IntTree_insert(&t, 14, int_compare);
    IntTree_insert(&t, 5, int_compare);
    IntTree_insert(&t, 38, int_compare);
    IntTree_insert(&t, 3, int_compare);

    IntTree_print_inorder(&t, int_print);

    IntTree_deinit(&t);
    return 0;
}
