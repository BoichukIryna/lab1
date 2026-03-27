#include "platform_mem.h"
#include <stdlib.h>

void* os_alloc(size_t size) {
    return malloc(size);
}

// Звільнення
void os_free(void* ptr, size_t size) {
    (void)size;
    free(ptr);
}