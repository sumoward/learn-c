#include <stdio.h>

static void increment(int *value)
{
    ++*value;
}

int main(void)
{
    int count = 41;
    int *alias = &count;
    increment(alias);
    printf("count = %d, *alias = %d, address = %p\n", count, *alias, (void *)alias);
    return 0;
}
