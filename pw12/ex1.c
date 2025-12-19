#include <stdio.h>

struct s {
    char c;
    char *pc;
    int i;
};

int main(void) {
    printf("sizeof(int)        = %zu\n", sizeof(int));
    printf("sizeof(char)       = %zu\n", sizeof(char));
    printf("sizeof(char*)      = %zu\n", sizeof(char *));
    printf("sizeof(struct s)   = %zu\n", sizeof(struct s));
    printf("sizeof(struct s *) = %zu\n", sizeof(struct s *));
    return 0;
}
