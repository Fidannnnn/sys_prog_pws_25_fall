#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void copy(int fdsrc, int fddst) {
    char buf[4096];
    ssize_t n;

    while ((n = read(fdsrc, buf, sizeof(buf))) > 0) {
        if (write(fddst, buf, n) != n) {
            perror("write");
            exit(1);
        }
    }

    if (n < 0) {
        perror("read");
        exit(1);
    }
}

int main(void) {
    // copy stdin to stdout
    copy(STDIN_FILENO, STDOUT_FILENO);
    return 0;
}
