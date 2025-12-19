// ex3_after.c
// Usage: ./ex3_after filename
// Fork FIRST, then each process opens the file independently.
// Result: each process has its OWN file offset -> BOTH read the entire file.
// So you will likely see duplicated output (file printed twice, interleaved).

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open failed");
        return 1;
    }

    char c;
    ssize_t r;
    long count = 0;

    while ((r = read(fd, &c, 1)) > 0) {
        write(STDOUT_FILENO, &c, 1);
        count++;
        // usleep(1000);
    }

    if (r < 0) perror("read failed");

    dprintf(STDERR_FILENO, "\n[%s pid=%ld] read_count=%ld\n",
            (pid == 0 ? "child" : "parent"), (long)getpid(), count);

    close(fd);

    if (pid > 0) {
        int status = 0;
        wait(&status);
    }
    return 0;
}
