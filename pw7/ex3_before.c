// ex3_before.c
// Usage: ./ex3_before filename
// Open file read-only, fork, then BOTH processes read 1 byte at a time and write to stdout.
// Because open() happens BEFORE fork(), parent+child share the same open file description
// -> they SHARE the same file offset. Total bytes read by both together should equal file size.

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

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open failed");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        close(fd);
        return 1;
    }

    char c;
    ssize_t r;
    long count = 0;

    // Read one byte at a time.
    // Use write() (not printf) to avoid buffering issues mixing output from both processes.
    while ((r = read(fd, &c, 1)) > 0) {
        write(STDOUT_FILENO, &c, 1);
        count++;
        // Optional: slow down to "see" interleaving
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
