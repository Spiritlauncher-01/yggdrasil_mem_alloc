#include <stdio.h>
#include <stddef.h>

union allocation_header {
    struct {
        char magic;
        size_t size;
    } metadata;

    max_align_t alignment;
};

int main(void)
{
    printf("Header size: %zu\n",
           sizeof(union allocation_header));

    printf("Header alignment: %zu\n",
           _Alignof(union allocation_header));

    printf("Maximum fundamental alignment: %zu\n",
           _Alignof(max_align_t));

    return 0;
}