#include <stdio.h>
#include <stddef.h>

struct s {
    char c;
    char *pc;
    int i;
};

#define RELATIVE_ADDRESS_OF(type, field) \
    ((size_t)&(((type *)0)->field))

int main(void) {
    printf("offset of c  = %zu\n", RELATIVE_ADDRESS_OF(struct s, c));
    printf("offset of pc = %zu\n", RELATIVE_ADDRESS_OF(struct s, pc));
    printf("offset of i  = %zu\n", RELATIVE_ADDRESS_OF(struct s, i));
    return 0;
}
