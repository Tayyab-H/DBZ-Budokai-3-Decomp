#ifndef DBZ_COMPILER_SWEEP_STRING_H
#define DBZ_COMPILER_SWEEP_STRING_H

#include <stddef.h>

void *memcpy(void *destination, const void *source, size_t count);
void *memset(void *destination, int value, size_t count);
int memcmp(const void *left, const void *right, size_t count);
char *strcpy(char *destination, const char *source);
char *strncpy(char *destination, const char *source, size_t count);

#endif
