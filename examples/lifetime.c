#include <stdio.h>
#include <stdlib.h>

static int *make_counter(int initial)
{
    int copy = initial;
    int *counter = malloc(sizeof *counter);
    if (counter != NULL) {
        *counter = copy;
    }
    return counter;
}

int main(void)
{
    int *counter = make_counter(41);
    if (counter == NULL) {
        return EXIT_FAILURE;
    }
    ++*counter;
    printf("Counter survives make_counter(): %d\n", *counter);
    free(counter);
    return EXIT_SUCCESS;
}
