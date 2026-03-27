#include "mem_block.h"

// Ініціалізація першого блоку
void block_setup(struct mem_block* b, size_t size) {
    b->size = size;
    b->prev_size = 0;
    b->used = false;
    b->first = true;
    b->last = true;
}

// Розділення блоку
void block_cut(struct mem_block* b, size_t size) {
    size_t rest = b->size - size;

    if (rest > BLOCK_SIZE) {
        struct mem_block* newb =
            (struct mem_block*)((char*)b + BLOCK_SIZE + size);

        newb->size = rest - BLOCK_SIZE;
        newb->prev_size = size;
        newb->used = false;
        newb->first = false;
        newb->last = b->last;

        b->size = size;
        b->last = false;

        if (!newb->last) {
            struct mem_block* next = block_next(newb);
            next->prev_size = newb->size;
        }
    }

    b->used = true;
}

// Обʼєднання двох блоків
void block_join(struct mem_block* a, struct mem_block* b) {
    a->size += b->size + BLOCK_SIZE;
    a->last = b->last;

    if (!a->last) {
        struct mem_block* next = block_next(a);
        next->prev_size = a->size;
    }
}