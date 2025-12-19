#include <stdio.h>

int main(void) {
    FILE *src, *dest;  // file pointers for source and destination
    int ch;             // variable to store each character

    // open the file "foo" for reading
    src = fopen("foo", "r");
    if (src == NULL) {
        perror("error opening source file"); // if it doesn’t open, show an error
        return 1;
    }

    // open (or create) the file "bar" for writing
    dest = fopen("bar", "w");
    if (dest == NULL) {
        perror("error creating destination file"); // show error if it fails
        fclose(src); // close the source since it was already opened
        return 1;
    }

    // copy characters one by one until the end of file
    while ((ch = getc(src)) != EOF) {
        putc(ch, dest);
    }

    // close both files after we’re done
    fclose(src);
    fclose(dest);

    printf("file copied successfully\n"); // confirmation message
    return 0;
}
