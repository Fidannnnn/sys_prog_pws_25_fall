// ex2_times_lsR.c
// Usage: ./ex2_times_lsR <directory>
// 1) run: ls -R <directory>
// 2) redirect stdout to /dev/null
// 3) display (user+system) CPU time used by ls, in seconds, using times()

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/times.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    long ticks_per_sec = sysconf(_SC_CLK_TCK);
    if (ticks_per_sec <= 0) {
        fprintf(stderr, "sysconf(_SC_CLK_TCK) failed\n");
        return 1;
    }

    struct tms t_before, t_after;
    clock_t c_before = times(&t_before);
    if (c_before == (clock_t)-1) {
        perror("times(before)");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // child: redirect stdout to /dev/null
        int devnull = open("/dev/null", O_WRONLY);
        if (devnull < 0) {
            perror("open(/dev/null)");
            _exit(127);
        }
        if (dup2(devnull, STDOUT_FILENO) < 0) {
            perror("dup2");
            _exit(127);
        }
        close(devnull);

        // run ls -R <dir>
        execlp("ls", "ls", "-R", argv[1], (char*)NULL);
        perror("execlp(ls)");
        _exit(127);
    }

    // parent waits
    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return 1;
    }

    clock_t c_after = times(&t_after);
    if (c_after == (clock_t)-1) {
        perror("times(after)");
        return 1;
    }

    // times() accumulates terminated children in tms_cutime / tms_cstime
    clock_t child_user_ticks = t_after.tms_cutime - t_before.tms_cutime;
    clock_t child_sys_ticks  = t_after.tms_cstime - t_before.tms_cstime;
    double total_child_cpu_s = (double)(child_user_ticks + child_sys_ticks) / (double)ticks_per_sec;

    printf("ls CPU time: user=%.6f s, sys=%.6f s, total=%.6f s\n",
           (double)child_user_ticks / ticks_per_sec,
           (double)child_sys_ticks  / ticks_per_sec,
           total_child_cpu_s);

    if (WIFEXITED(status)) {
        printf("ls exit code: %d\n", WEXITSTATUS(status));
    }

    return 0;
}
