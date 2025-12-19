#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char **argv) {
    char *name;
    if (argc == 2)
        name = argv[1];
    else
        name = getenv("USER");

    if (!name) {
        fprintf(stderr, "No username available\n");
        return 1;
    }

    char pattern[256];
    snprintf(pattern, sizeof(pattern), "^%s", name);

    int p1[2], p2[2];
    pipe(p1);
    pipe(p2);

    // child 1: ps eaux
    if (fork() == 0) {
        dup2(p1[1], STDOUT_FILENO);
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        execlp("ps", "ps", "eaux", NULL);
        perror("ps");
        exit(1);
    }

    // child 2: grep
    if (fork() == 0) {
        dup2(p1[0], STDIN_FILENO);
        dup2(p2[1], STDOUT_FILENO);
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        execlp("grep", "grep", pattern, NULL);
        perror("grep");
        exit(1);
    }

    // parent: wc -l
    dup2(p2[0], STDIN_FILENO);
    close(p1[0]); close(p1[1]);
    close(p2[0]); close(p2[1]);

    execlp("wc", "wc", "-l", NULL);
    perror("wc");
    return 1;
}
