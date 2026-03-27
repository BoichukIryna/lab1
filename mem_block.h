#ifndef MEM_BLOCK_H
#define MEM_BLOCK_H

#include <stdbool.h>
#include <stddef.h>

#define ALIGN sizeof(void*)
#define ALIGN_UP(x) (((x) + (ALIGN - 1)) & ~(ALIGN - 1))

struct mem_block {
    size_t size;
    size_t prev_size;
    bool used;
    bool first;
    bool last;
};

#define BLOCK_SIZE ALIGN_UP(sizeof(struct mem_block))

void block_cut(struct mem_block*, size_t);
void block_join(struct mem_block*, struct mem_block*);
void block_setup(struct mem_block*, size_t);

static inline void* block_data(struct mem_block* b) {
    return (char*)b + BLOCK_SIZE;
}

static inline struct mem_block* data_to_block(void* p) {
    return (struct mem_block*)((char*)p - BLOCK_SIZE);
}

static inline size_t block_size(struct mem_block* b) { return b->size; }
static inline size_t block_prev_size(struct mem_block* b) { return b->prev_size; }

static inline bool block_busy(struct mem_block* b) { return b->used; }
static inline void block_set_free(struct mem_block* b) { b->used = false; }

static inline bool block_is_first(struct mem_block* b) { return b->first; }
static inline bool block_is_last(struct mem_block* b) { return b->last; }

static inline struct mem_block* block_next(struct mem_block* b) {
    return (struct mem_block*)((char*)b + BLOCK_SIZE + b->size);
}

static inline struct mem_block* block_prev(struct mem_block* b) {
    return (struct mem_block*)((char*)b - BLOCK_SIZE - b->prev_size);
}

#endif