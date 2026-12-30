#include <stdio.h>
#include <assert.h>
#include "yggdrasil.h"

int main(void)
{
    printf("Testing Yggdrasil...\n");

    // Test 1: Allocate memory
    char *ptr = yggs_malloc(16);
    assert(ptr != NULL);
    printf("[PASS] Memory allocation\n");

    // Test 2: Write and read data
    ptr[0] = 'Y';
    ptr[1] = 'G';
    assert(ptr[0] == 'Y');
    assert(ptr[1] == 'G');
    printf("[PASS] Memory read/write\n");

    // Test 3: Allocate another block
    char *ptr2 = yggs_malloc(128);
    assert(ptr2 != NULL);
    assert(ptr != ptr2);
    printf("[PASS] Multiple allocations\n");

    // Test 4: Free memory
    assert(yggs_free(ptr) == 0);
    assert(yggs_free(ptr2) == 0);
    printf("[PASS] Memory deallocation\n");

    printf("\nAll tests passed!\n");

    return 0;
}