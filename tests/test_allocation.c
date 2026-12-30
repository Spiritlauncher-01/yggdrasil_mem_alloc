#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdint.h>
#include "yggdrasil.h"

void test_calloc(void)
{
    printf("\nTesting calloc...\n");

    int *numbers = yggs_calloc(5, sizeof(int));

    assert(numbers != NULL);

    for (int i = 0; i < 5; i++)
    {
        assert(numbers[i] == 0);
    }

    printf("[PASS] Allocates memory\n");
    printf("[PASS] Initializes memory to zero\n");

    yggs_free(numbers);

    // Test multiplication overflow
    void *overflow = yggs_calloc(SIZE_MAX, 2);
    assert(overflow == NULL);

    printf("[PASS] Detects multiplication overflow\n");
}
void test_realloc(void)
{
    printf("\nTesting realloc...\n");

    char *data = yggs_malloc(10);
    assert(data != NULL);

    strcpy(data, "Yggdrasil");

    // Grow allocation
    char *bigger = yggs_realloc(data, 100);
    assert(bigger != NULL);
    assert(strcmp(bigger, "Yggdrasil") == 0);

    printf("[PASS] Grows allocation\n");
    printf("[PASS] Preserves old data when growing\n");

    // Shrink allocation
    char *smaller = yggs_realloc(bigger, 10);
    assert(smaller != NULL);
    assert(strcmp(smaller, "Yggdrasil") == 0);

    printf("[PASS] Shrinks allocation\n");
    printf("[PASS] Preserves data when shrinking\n");

    yggs_free(smaller);

    // NULL pointer behaves like malloc
    char *null_test = yggs_realloc(NULL, 20);
    assert(null_test != NULL);

    printf("[PASS] Handles NULL pointer\n");

    yggs_free(null_test);
}
int main(void)
{
    test_calloc();
    test_realloc();

    printf("\n========================\n");
    printf("ALL TESTS PASSED!\n");
    printf("========================\n");

    return 0;
}