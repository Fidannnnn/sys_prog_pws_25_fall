#include <unistd.h>
#include <stdio.h>

int my_getchar(void) {
    unsigned char c;
    ssize_t r = read(0, &c, 1); // read 1 byte from stdin (fd 0)
    if (r == 1) {
        return (int)c;          // promote to int
    }
    // r == 0 (EOF) or r < 0 (error) -> return EOF
    return -1;
}

int main(void) {
    int c;
    while ((c = my_getchar()) != -1) {
        putchar(c);
    }
    return 0;
}
