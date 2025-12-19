// ex1.c
// Goal:
// - fork a child
// - child prints its PID + PPID, then exit(last digit of PID)
// - parent prints child's PID, waits, then prints return code

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child
        pid_t mypid  = getpid();
        pid_t myppid = getppid();

        printf("[child]  pid=%ld  ppid=%ld\n", (long)mypid, (long)myppid);

        int code = (int)(mypid % 10);      // last digit
        // IMPORTANT: exit status is only 0..255 (8 bits)
        exit(code);
    } else {
        // Parent
        printf("[parent] created child pid=%ld\n", (long)pid);

        int status = 0;
        pid_t w = wait(&status);
        if (w < 0) {
            perror("wait failed");
            return 1;
        }

        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);
            printf("[parent] child pid=%ld exited with code=%d\n", (long)w, code);
        } else {
            printf("[parent] child pid=%ld terminated abnormally\n", (long)w);
        }
    }

    return 0;
}
