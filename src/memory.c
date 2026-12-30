#include <stdio.h>
#include <stddef.h>
#include <sys/mman.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "yggdrasil.h"

union allocation_header {
    struct
    {
        char magic;
        size_t size;
    }metadata;

    max_align_t alignment;
};

void *yggs_malloc(size_t size)
{
    size_t region_size = 0;
    if (size <= SIZE_MAX - sizeof(union allocation_header))
    {
        region_size = size + sizeof(union allocation_header);
    }
    else
    {
        return NULL;
    }

    void *region = mmap(
        NULL,
        region_size,
        PROT_READ | PROT_WRITE,
        MAP_ANONYMOUS | MAP_PRIVATE,
        -1,
        0
    );
    if (region == MAP_FAILED)
    {
        perror("mmap");
        return NULL;
    }
    union allocation_header *header = region;
    header->metadata.size = region_size;
    header->metadata.magic = 'M';
    return (char *)region + sizeof(union allocation_header);





}

int yggs_free(void *region)
{
    if (region == NULL)
    {
        return -1;
    }
    void *drfpoint = (char *)region - sizeof(union allocation_header);
    union allocation_header *header = (union allocation_header *)drfpoint;
    if (header->metadata.magic != 'M' || header->metadata.size < sizeof(union allocation_header)) {
        return -1;
    }
    size_t fsize = header->metadata.size;
    return munmap(drfpoint, fsize);


}

void *yggs_calloc(size_t count, size_t size)
{
    if (count > SIZE_MAX / size)
    {
        return NULL;
        perror("calloc");
    }
    void *ptr =  yggs_malloc(size * count);
    memset(ptr, 0, size * count);
    return ptr;
}

void *yggs_realloc(void *ptr, size_t size)
{
    if (ptr == NULL)
    {
        return yggs_malloc(size);
    }
    union allocation_header *header =
    (union allocation_header *)((char *)ptr - sizeof(union allocation_header));
    size_t old_size = header->metadata.size;
    void *newptr = yggs_calloc(1, size);
    size_t copy_size = old_size < size ? old_size : size;
    memcpy(newptr, ptr, copy_size);
    if (size == 0 || header->metadata.magic != 'M')
    {
        perror("realloc");
        return NULL;
    }

    yggs_free(ptr);
    return newptr;
}