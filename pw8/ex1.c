// ex1_time_ls.c
// Usage: ./ex1_time_ls <directory>
// 1) print current time (seconds + microseconds) using gettimeofday
// 2) run: ls -l <directory> using exec (in a child)
// 3) after ls finishes: print time again and the elapsed wall time

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>

static void print_time(const char *label, const struct timeval *tv) {
    printf("%s: %ld.%06ld\n", label, (long)tv->tv_sec, (long)tv->tv_usec);
}

static long long diff_us(const struct timeval *a, const struct timeval *b) {
    // returns (b - a) in microseconds
    long long sec  = (long long)b->tv_sec  - (long long)a->tv_sec;
    long long usec = (long long)b->tv_usec - (long long)a->tv_usec;
    return sec * 1000000LL + usec;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    struct timeval t1, t2;
    if (gettimeofday(&t1, NULL) < 0) {
        perror("gettimeofday");
        return 1;
    }
    print_time("START", &t1);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // child: replace process with ls -l <dir>
        execlp("ls", "ls", "-l", argv[1], (char*)NULL);
        perror("execlp(ls)"); // only if exec failed
        _exit(127);
    }

    // parent: wait for ls
    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return 1;
    }

    if (gettimeofday(&t2, NULL) < 0) {
        perror("gettimeofday");
        return 1;
    }
    print_time("END", &t2);

    long long elapsed = diff_us(&t1, &t2);
    printf("Elapsed time (wall): %lld us = %.6f s\n", elapsed, elapsed / 1e6);

    if (WIFEXITED(status)) {
        // optional: show ls return code
        printf("ls exit code: %d\n", WEXITSTATUS(status));
    }

    return 0;
}
