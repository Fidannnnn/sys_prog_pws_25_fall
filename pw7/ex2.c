// ex2.c
// Usage: ./ex2 n
// - launch n children
// - each child exits with (pid % 10) (or any code you want)
// - parent waits n times; each time a child ends, print its pid + exit code

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

static long parse_long(const char *s) {
    char *end = NULL;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno || end == s || *end != '\0') {
        fprintf(stderr, "Invalid integer: '%s'\n", s);
        exit(1);
    }
    return v;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s n\n", argv[0]);
        return 1;
    }

    long n = parse_long(argv[1]);
    if (n < 0) {
        fprintf(stderr, "n must be >= 0\n");
        return 1;
    }

    // Launch n children
    for (long i = 0; i < n; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            return 1;
        }
        if (pid == 0) {
            // Child
            pid_t me = getpid();
            int code = (int)(me % 10);
            // Optional: print something to see creation order
            // printf("[child] pid=%ld exiting %d\n", (long)me, code);
            exit(code);
        }
        // Parent continues loop to create next child
    }

    // Wait for all of them (order is NOT guaranteed!)
    for (long k = 0; k < n; k++) {
        int status = 0;
        pid_t ended = wait(&status);
        if (ended < 0) {
            perror("wait failed");
            return 1;
        }

        if (WIFEXITED(status)) {
            printf("[parent] child pid=%ld return code=%d\n",
                   (long)ended, WEXITSTATUS(status));
        } else {
            printf("[parent] child pid=%ld terminated abnormally\n", (long)ended);
        }
    }

    return 0;
}
