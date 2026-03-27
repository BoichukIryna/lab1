#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include "memory_core.h"
#include "stress_test.h"

// Заповнення памʼяті випадковими байтами
static void* generate_data(size_t size) {
    unsigned char* ptr = mem_get(size);

    if (ptr) {
        for (size_t i = 0; i < size; i++)
            ptr[i] = (unsigned char)(rand() % 256);
    }

    return ptr;
}

int main(void) {
    srand((unsigned)time(NULL));

    void *x, *y, *z;

    generate_data(SIZE_MAX);
    mem_debug("Початковий стан");

    x = generate_data(1);
    mem_debug("\nВиділення 1 байта");

    y = generate_data(100);
    mem_debug("\nВиділення 100 байт");

    z = generate_data(20000);
    mem_debug("\nВиділення 20000 байт");

    y = mem_resize(y, 200);
    if (y)
        mem_debug("\nРозширення y до 200 байт");
    else
        printf("\nПомилка realloc для y\n");

    mem_release(y);
    mem_debug("\nЗвільнення y");

    mem_release(z);
    mem_debug("\nЗвільнення z");

    mem_release(x);
    mem_debug("\nЗвільнення x");

    // run_test();

    return 0;
}