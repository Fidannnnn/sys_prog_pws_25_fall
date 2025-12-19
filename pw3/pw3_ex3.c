#include <unistd.h>
#include <stdio.h>

#define BUF_SIZE 4096

int my_getchar_buf(void) {
    static unsigned char buf[BUF_SIZE]; // shared buffer
    static ssize_t len = 0;             // how many bytes currently in buffer
    static ssize_t pos = 0;             // current position in buffer

    // if buffer is empty or fully consumed, refill it
    if (pos >= len) {
        len = read(0, buf, BUF_SIZE);   // read from stdin
        if (len <= 0) {
            // len == 0: EOF, len < 0: error
            return -1;                  // EOF
        }
        pos = 0;
    }

    // return next character from buffer
    return (int)buf[pos++];
}

int my_getchar_buf(void);

int main(void) {
    int c;
    while ((c = my_getchar_buf()) != -1) {
        putchar(c);
    }
    return 0;
}
