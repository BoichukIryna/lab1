#ifndef MEMORY_CORE_H
#define MEMORY_CORE_H

#include <stddef.h>

void* mem_get(size_t size);
void mem_release(void* ptr);
void* mem_resize(void* ptr, size_t size);
void mem_debug(const char* msg);

#endif