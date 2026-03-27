#ifndef PLATFORM_MEM_H
#define PLATFORM_MEM_H

#include <stddef.h>

void* os_alloc(size_t size);
void os_free(void* ptr, size_t size);

#endif