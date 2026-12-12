#include <stddef.h>
#include <stdio.h>

struct Record {
    char kind;
    double value;
    char flags;
};

int main(void)
{
    printf("Record: size = %zu, alignment = %zu\n",
           sizeof(struct Record), _Alignof(struct Record));
    printf("member offsets: kind = %zu, value = %zu, flags = %zu\n",
           offsetof(struct Record, kind), offsetof(struct Record, value),
           offsetof(struct Record, flags));
    return 0;
}
