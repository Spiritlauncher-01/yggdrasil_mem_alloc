#ifndef YGGDRASIL_H
#define YGGDRASIL_H
#include <stddef.h>

void *yggs_malloc(size_t size);
int yggs_free(void *ptr);
void *yggs_realloc(void *ptr, size_t size);
void *yggs_calloc(size_t nmemb, size_t size);

#endif
