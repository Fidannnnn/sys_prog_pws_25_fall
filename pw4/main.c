/**
 * @file main.c
 * @brief Small test program for the custom MYFILE I/O functions.
 *
 * This program:
 *  - opens two files "foo1" and "foo2" in read mode
 *  - creates a MYFILE that wraps stdout
 *  - reads characters one by one from both files
 *  - prints them to stdout (buffered) until foo1 reaches EOF
 *
 * The goal is to exercise my_open, my_getc, my_putc, my_fflush, and my_close.
 */

#include <stdio.h>
#include "io.h"

/**
 * @brief Entry point for the test program.
 *
 * Opens "foo1" and "foo2" with my_open() and alternates characters
 * from both files to stdout via MYFILE and my_putc(). Stops when
 * "foo1" reaches EOF.
 *
 * @return int 0 on success, 1 if there was an error opening files.
 */
int main(void) {
    MYFILE *f1;
    MYFILE *f2;
    MYFILE out;
    int c1, c2;

    // open foo1 and foo2 in read mode
    f1 = my_open("foo1", "r");
    f2 = my_open("foo2", "r");

    if (f1 == NULL || f2 == NULL) {
        fprintf(stderr, "error opening foo1 or foo2\n");
        if (f1 != NULL) my_close(f1);
        if (f2 != NULL) my_close(f2);
        return 1;
    }

    // create a MYFILE for stdout (fd = 1)
    out.fd = 1;
    out.mode = MY_WRITE;
    out.pos = 0;
    out.len = 0;
    out.eof = 0;
    out.error = 0;

    // read chars from both files, stop when foo1 ends
    while ((c1 = my_getc(f1)) != EOF) {
        my_putc(c1, &out);

        c2 = my_getc(f2);
        if (c2 != EOF) {
            my_putc(c2, &out);
        }
    }

    // flush buffered output to stdout
    my_fflush(&out);

    my_close(f1);
    my_close(f2);

    return 0;
}
