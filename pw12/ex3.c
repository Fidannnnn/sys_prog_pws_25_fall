#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define GUARD 0xDEADBEEF

void *my_malloc(size_t size) {
    size_t total = size + 2 * sizeof(uint32_t);
    uint32_t *p = malloc(total);
    if (!p) return NULL;

    p[0] = GUARD;
    p[(total / 4) - 1] = GUARD;

    return (void *)(p + 1);
}

void my_free(void *ptr, size_t size) {
    uint32_t *p = (uint32_t *)ptr - 1;
    uint32_t *end = (uint32_t *)((char *)ptr + size);

    if (p[0] != GUARD || *end != GUARD) {
        fprintf(stderr, "Memory corruption detected!\n");
    } else {
        printf("Memory OK\n");
    }

    free(p);
}

int main(void) {
    int *a = my_malloc(sizeof(int) * 5);

    for (int i = 0; i < 5; i++)
        a[i] = i;

    // uncomment this to test corruption
    // a[5] = 99;

    my_free(a, sizeof(int) * 5);
    return 0;
}
