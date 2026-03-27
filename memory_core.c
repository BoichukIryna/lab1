#include <stdio.h>
#include <string.h>
#include "memory_core.h"
#include "mem_block.h"
#include "platform_mem.h"
#include "settings.h"

static struct mem_block* heap = NULL;

#define HEAP_SIZE (PAGE_COUNT * PAGE_SIZE)
#define MAX_DATA (HEAP_SIZE - BLOCK_SIZE)

// Ініціалізація всієї області памʼяті
static int init_heap() {
    heap = os_alloc(HEAP_SIZE);
    if (!heap) return -1;

    block_setup(heap, HEAP_SIZE - BLOCK_SIZE);
    return 0;
}

void* mem_get(size_t size) {
    if ((!heap && init_heap() < 0) || size > MAX_DATA)
        return NULL;

    size = ALIGN_UP(size);

    struct mem_block* cur = heap;

    while (1) {
        if (!block_busy(cur) && block_size(cur) >= size) {
            block_cut(cur, size);
            return block_data(cur);
        }

        if (block_is_last(cur)) break;
        cur = block_next(cur);
    }

    return NULL;
}

void mem_release(void* ptr) {
    if (!ptr) return;

    struct mem_block* b = data_to_block(ptr);
    block_set_free(b);

    if (!block_is_last(b)) {
        struct mem_block* r = block_next(b);
        if (!block_busy(r))
            block_join(b, r);
    }

    if (!block_is_first(b)) {
        struct mem_block* l = block_prev(b);
        if (!block_busy(l))
            block_join(l, b);
    }
}

void* mem_resize(void* ptr, size_t size) {
    if (!ptr) return mem_get(size);

    struct mem_block* b = data_to_block(ptr);
    size_t old = block_size(b);

    if (size <= old) return ptr;

    size = ALIGN_UP(size);

    struct mem_block* next = block_next(b);

    if (!block_is_last(b) && !block_busy(next) &&
        block_size(next) >= size - old) {

        block_join(b, next);
        block_cut(b, size);
        return block_data(b);
    }

    void* new_ptr = mem_get(size);
    if (new_ptr) {
        memcpy(new_ptr, ptr, old);
        mem_release(ptr);
    }

    return new_ptr;
}

void mem_debug(const char* msg) {
    printf("%s:\n", msg);

    if (!heap) {
        printf("Heap не ініціалізовано\n");
        return;
    }

    struct mem_block* cur = heap;

    printf("Адреса | Розмір | Попер. | Стан\n");

    while (1) {
        printf("%p | %6zu | %6zu | %s\n",
            (void*)cur,
            block_size(cur),
            block_prev_size(cur),
            block_busy(cur) ? "зайнятий" : "вільний"
        );

        if (block_is_last(cur)) break;
        cur = block_next(cur);
    }
}