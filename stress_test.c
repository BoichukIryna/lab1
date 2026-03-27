#include "stress_test.h"
#include "memory_core.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

// Структура для збереження інформації
typedef struct {
    void* ptr;
    size_t size;
    unsigned int hash;
} Cell;

// Обчислення простого checksum
static unsigned int calc_hash(unsigned char* data, size_t size) {
    unsigned int h = 0;

    for (size_t i = 0; i < size; i++)
        h = (h << 5) ^ (h >> 3) ^ data[i];

    return h;
}

// Заповнення памʼяті
static void fill_data(unsigned char* data, size_t size) {
    for (size_t i = 0; i < size; i++)
        data[i] = rand() % 256;
}

void run_test(void) {
    const int N = 100;
    const int ITER = 2000;

    Cell arr[N];

    // Ініціалізація
    for (int i = 0; i < N; i++)
        arr[i].ptr = NULL;

    printf("Старт тесту\n");

    for (int step = 0; step < ITER; step++) {

        // Перевірка всіх блоків
        for (int i = 0; i < N; i++) {
            if (arr[i].ptr) {
                unsigned int h = calc_hash(arr[i].ptr, arr[i].size);

                if (h != arr[i].hash) {
                    printf("Пошкодження памʼяті [%p]\n", arr[i].ptr);
                    return;
                }
            }
        }

        int id = rand() % N;

        if (!arr[id].ptr) {
            // ALLOC
            size_t size = rand() % 8000 + 1;

            void* p = mem_get(size);

            if (p) {
                fill_data(p, size);

                arr[id].ptr = p;
                arr[id].size = size;
                arr[id].hash = calc_hash(p, size);
            }

        } else if (rand() % 2) {
            // REALLOC
            size_t new_size = rand() % 8000 + 1;

            size_t min = (new_size < arr[id].size) ? new_size : arr[id].size;

            unsigned int old_hash =
                calc_hash(arr[id].ptr, min);

            void* p = mem_resize(arr[id].ptr, new_size);

            if (p) {
                if (calc_hash(p, min) != old_hash) {
                    printf("Помилка realloc зіпсував дані [%p]\n", p);
                    return;
                }

                fill_data(p, new_size);

                arr[id].ptr = p;
                arr[id].size = new_size;
                arr[id].hash = calc_hash(p, new_size);
            }

        } else {
            // FREE
            mem_release(arr[id].ptr);
            arr[id].ptr = NULL;
        }
    }

    // фінальна перевірка
    for (int i = 0; i < N; i++) {
        if (arr[i].ptr) {
            unsigned int h = calc_hash(arr[i].ptr, arr[i].size);

            if (h != arr[i].hash) {
                printf("Помилка в кінці [%p]\n", arr[i].ptr);
                return;
            }

            mem_release(arr[i].ptr);
        }
    }

    printf("Тест успішно пройдено\n");
}