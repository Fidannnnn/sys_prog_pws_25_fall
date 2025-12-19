#include <unistd.h>   // read, write, close
#include <fcntl.h>    // open, O_*
#include <sys/stat.h> // mode constants
#include <sys/types.h>

#define BUF_SIZE 4096

int main(void) {
    int src, dest;
    char buf[BUF_SIZE];
    ssize_t r;

    // open "foo" for reading
    src = open("foo", O_RDONLY);
    if (src < 0) {
        write(2, "error opening foo\n", 18);
        return 1;
    }

    // open/create "bar" for writing (rw-r--r--)
    dest = open("bar", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest < 0) {
        write(2, "error opening/creating bar\n", 27);
        close(src);
        return 1;
    }

    // read/write loop
    while ((r = read(src, buf, BUF_SIZE)) > 0) {
        ssize_t written = 0;
        while (written < r) {
            ssize_t w = write(dest, buf + written, r - written);
            if (w < 0) {
                write(2, "error writing to bar\n", 21);
                close(src);
                close(dest);
                return 1;
            }
            written += w;
        }
    }

    if (r < 0) {
        write(2, "error reading from foo\n", 23);
        close(src);
        close(dest);
        return 1;
    }

    close(src);
    close(dest);
    return 0;
}
