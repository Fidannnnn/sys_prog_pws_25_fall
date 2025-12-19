#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

void copy(int fdsrc, int fddst) {
    char buf[4096];
    ssize_t n;
    while ((n = read(fdsrc, buf, sizeof(buf))) > 0) {
        write(fddst, buf, n);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s n\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n < 2) {
        fprintf(stderr, "n must be >= 2\n");
        return 1;
    }

    int pipes[n-1][2];
    for (int i = 0; i < n-1; i++)
        pipe(pipes[i]);

    for (int i = 0; i < n-1; i++) {
        if (fork() == 0) {
            if (i == 0)
                dup2(STDIN_FILENO, STDIN_FILENO);
            else
                dup2(pipes[i-1][0], STDIN_FILENO);

            dup2(pipes[i][1], STDOUT_FILENO);

            for (int j = 0; j < n-1; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            copy(STDIN_FILENO, STDOUT_FILENO);
            exit(0);
        }
    }

    // parent reads from last pipe
    dup2(pipes[n-2][0], STDIN_FILENO);
    for (int i = 0; i < n-1; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }

    copy(STDIN_FILENO, STDOUT_FILENO);
    while (wait(NULL) > 0);
    return 0;
}
