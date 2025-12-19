#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s file\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    struct stat st;
    fstat(fd, &st);
    size_t size = st.st_size;

    char *data = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);

    // first line
    size_t i = 0;
    while (i < size && data[i] != '\n') {
        write(1, &data[i], 1);
        i++;
    }
    write(1, "\n", 1);

    // last line
    i = size - 1;
    while (i > 0 && data[i] != '\n')
        i--;
    i++;

    while (i < size) {
        write(1, &data[i], 1);
        i++;
    }

    munmap(data, size);
    return 0;
}
