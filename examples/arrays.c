#include <stddef.h>
#include <stdio.h>

static int sum(const int *values, size_t length)
{
    int total = 0;
    for (size_t i = 0; i < length; i++) {
        total += values[i];
    }
    return total;
}

int main(void)
{
    int values[] = {2, 4, 8, 16};
    const int *first = values;
    size_t length = sizeof values / sizeof values[0];
    printf("array bytes: %zu, pointer bytes: %zu, elements: %zu\n",
           sizeof values, sizeof first, length);
    printf("values[2] = %d, *(first + 2) = %d, sum = %d\n",
           values[2], *(first + 2), sum(first, length));
    return 0;
}
