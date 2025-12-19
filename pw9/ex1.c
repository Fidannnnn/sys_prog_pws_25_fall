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

int main(void) {
    int p[2];
    if (pipe(p) < 0) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // CHILD: read from pipe, write to stdout
        close(p[1]);                  // close write end
        copy(p[0], STDOUT_FILENO);
        close(p[0]);
        exit(0);
    }

    // PARENT: read stdin, write to pipe
    close(p[0]);                      // close read end
    copy(STDIN_FILENO, p[1]);
    close(p[1]);

    wait(NULL);
    return 0;
}
