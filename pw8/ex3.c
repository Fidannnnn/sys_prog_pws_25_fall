// ex3_connected.c
// Usage: ./ex3_connected <username>
//
// Do:
// 1) ps eaux > foo        (run ps with execlp + redirect stdout)
// 2) grep "^username " < foo > /dev/null   (run grep with execlp + redirections)
// 3) if grep exit code == 0, write "<username> is connected\n" using write()

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

static int run_ps_to_file(const char *filename) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return -1; }

    if (pid == 0) {
        int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) { perror("open(foo)"); _exit(127); }
        if (dup2(fd, STDOUT_FILENO) < 0) { perror("dup2"); _exit(127); }
        close(fd);

        execlp("ps", "ps", "eaux", (char*)NULL);
        perror("execlp(ps)");
        _exit(127);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) { perror("waitpid"); return -1; }
    return status;
}

static int run_grep_from_file_to_devnull(const char *pattern, const char *filename) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return -1; }

    if (pid == 0) {
        int in = open(filename, O_RDONLY);
        if (in < 0) { perror("open(foo)"); _exit(127); }
        if (dup2(in, STDIN_FILENO) < 0) { perror("dup2(in)"); _exit(127); }
        close(in);

        int devnull = open("/dev/null", O_WRONLY);
        if (devnull < 0) { perror("open(/dev/null)"); _exit(127); }
        if (dup2(devnull, STDOUT_FILENO) < 0) { perror("dup2(out)"); _exit(127); }
        close(devnull);

        execlp("grep", "grep", pattern, (char*)NULL);
        perror("execlp(grep)");
        _exit(127);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) { perror("waitpid"); return -1; }
    return status;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        const char *msg = "Usage: ./ex3_connected <username>\n";
        write(STDERR_FILENO, msg, strlen(msg));
        return 1;
    }

    const char *user = argv[1];
    const char *foo = "foo";

    // 1) ps eaux > foo
    int st_ps = run_ps_to_file(foo);
    if (st_ps < 0 || !WIFEXITED(st_ps) || WEXITSTATUS(st_ps) != 0) {
        const char *msg = "ps failed\n";
        write(STDERR_FILENO, msg, strlen(msg));
        return 1;
    }

    // Build grep regex: "^username "
    // (matches username at beginning of line followed by a space)
    char pattern[256];
    snprintf(pattern, sizeof(pattern), "^%s ", user);

    // 2) grep "^user " < foo > /dev/null
    int st_grep = run_grep_from_file_to_devnull(pattern, foo);
    if (st_grep < 0) return 1;

    // grep exit code: 0 found, 1 not found, 2 error
    if (WIFEXITED(st_grep) && WEXITSTATUS(st_grep) == 0) {
        char out[300];
        int n = snprintf(out, sizeof(out), "%s is connected\n", user);
        write(STDOUT_FILENO, out, (size_t)n);
        return 0;
    }

    // If not connected, print nothing (same behavior as script)
    return 0;
}
