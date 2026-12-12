#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char *owner = malloc(sizeof "hello");
    if (owner == NULL) {
        return EXIT_FAILURE;
    }
    memcpy(owner, "hello", sizeof "hello");

    {
        const char *borrowed = owner + 1;
        printf("Owner: %s, borrowed suffix: %s\n", owner, borrowed);
    }

    char *replacement = realloc(owner, sizeof "hello, C");
    if (replacement == NULL) {
        free(owner);
        return EXIT_FAILURE;
    }
    owner = replacement;
    memcpy(owner + 5, ", C", sizeof ", C");
    puts(owner);
    free(owner);
    return EXIT_SUCCESS;
}
