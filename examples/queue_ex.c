#include "genccontainers/queue.h"
#include <stdio.h>

// define a queue of any type and give it a name
QUEUE_DEFINE(int, IntQueue);

static void print_int(const int *a)
{
    printf("%d ", *a);
}

int main(void)
{
    IntQueue q;
    IntQueue_init(&q);

    IntQueue_push(&q, 1);
    IntQueue_push(&q, 2);
    IntQueue_push(&q, 54);
    IntQueue_push(&q, 9);

    IntQueue_print(&q, print_int);

    int first = 0;
    IntQueue_pop(&q, &first);

    printf("first item was: %d\n", first);

    IntQueue_print(&q, print_int);

    IntQueue_deinit(&q);
    return 0;
}
