#include <stdio.h>
#include "io.h"

int main(void) {
    MYFILE *f;
    MYFILE out;
    int c, i;

    // test 1: write something into a file using my_putc

    printf("writing into test_io.txt...\n");

    f = my_open("test_io.txt", "w");
    if (f == NULL) {
        printf("couldn't open test_io.txt (write)\n");
        return 1;
    }

    const char *msg = 
        "ok this is a test file\n"
        "second line just to make sure it works\n";

    for (i = 0; msg[i] != '\0'; i++) {
        if (my_putc(msg[i], f) == EOF) {
            printf("error while writing\n");
            my_close(f);
            return 1;
        }
    }

    my_close(f);


    // test 2: read back the file using my_getc 

    printf("reading back test_io.txt...\n");
    printf("----- start -----\n");

    f = my_open("test_io.txt", "r");
    if (f == NULL) {
        printf("couldn't open test_io.txt (read)\n");
        return 1;
    }

    while ((c = my_getc(f)) != EOF) {
        putchar(c);  // showing what we read 
    }

    my_close(f);

    printf("----- end -----\n\n");


    // test 3: write something directly to stdout (using my_putc)

    printf("testing write to stdout:\n");

    // making a MYFILE that represents stdout
    out.fd = 1;
    out.mode = MY_WRITE;
    out.pos = 0;
    out.len = 0;
    out.eof = 0;
    out.error = 0;

    const char *msg2 = "[myio] if you see this, stdout works :)\n";

    for (i = 0; msg2[i] != '\0'; i++) {
        my_putc(msg2[i], &out);
    }

    my_fflush(&out);

    printf("tests done.\n");

    return 0;
}
