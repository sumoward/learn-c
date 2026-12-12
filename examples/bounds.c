#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int last_byte(size_t length, size_t index)
{
    unsigned char *bytes = malloc(length);
    if (bytes == NULL) {
        return EXIT_FAILURE;
    }

    memset(bytes, 0, length);
    bytes[index] = 42;
    printf("bytes[%zu] = %u\n", index, (unsigned)bytes[index]);
    free(bytes);
    return EXIT_SUCCESS;
}

int main(int argc, char **argv)
{
    if (argc == 1) {
        return last_byte(8, 7);
    }
    if (argc == 2 && strcmp(argv[1], "--out-of-bounds") == 0) {
        return last_byte(8, 8);
    }
    fprintf(stderr, "Usage: %s [--out-of-bounds]\n", argv[0]);
    return EXIT_FAILURE;
}
