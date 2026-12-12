#include <stddef.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    unsigned char bytes[8] = {0};
    unsigned char *field = bytes + 3;
    memcpy(field, "C11", sizeof "C11");
    ptrdiff_t offset = field - bytes;
    printf("byte offset = %td, text at that offset = %s\n",
           offset, (const char *)(bytes + offset));
    return 0;
}
