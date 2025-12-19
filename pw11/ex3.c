// pw11_ex3_pipe_size.c
// Fill a pipe (reader exists but never reads). When write blocks, SIGALRM interrupts.
// The number of bytes successfully written is the pipe capacity.

#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <errno.h>

static volatile sig_atomic_t bytes_written = 0;

static int u64_to_str(unsigned long long x, char *out) {
    char tmp[32];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    else { while (x > 0) { tmp[n++] = (char)('0' + (x % 10)); x /= 10; } }
    for (int i = 0; i < n; i++) out[i] = tmp[n - 1 - i];
    return n;
}

static void on_alarm(int sig) {
    (void)sig;
    char buf[128];
    int pos = 0;
    const char *p = "Pipe size (bytes) ~= ";
    for (int i = 0; p[i]; i++) buf[pos++] = p[i];
    pos += u64_to_str((unsigned long long)bytes_written, buf + pos);
    buf[pos++] = '\n';
    write(STDOUT_FILENO, buf, (size_t)pos);
    _exit(0);
}

int main(void) {
    int p[2];
    if (pipe(p) < 0) return 1;

    pid_t child = fork();
    if (child < 0) return 1;

    if (child == 0) {
        // child keeps read end open but never reads
        close(p[1]);
        for (;;) pause();
    }

    // parent writes
    close(p[0]);

    struct sigaction sa = {0};
    sa.sa_handler = on_alarm;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;            // no SA_RESTART: want write() to be interruptible
    sigaction(SIGALRM, &sa, NULL);

    alarm(1); // likely will fire while we are blocked on a full pipe

    char buf[4096];
    for (int i = 0; i < (int)sizeof(buf); i++) buf[i] = 'A';

    for (;;) {
        ssize_t n = write(p[1], buf, sizeof(buf));
        if (n > 0) {
            bytes_written += (sig_atomic_t)n;
        } else if (n < 0 && errno == EINTR) {
            // alarm interrupted a blocked write; handler may already have printed
            // If we reach here, print and exit.
            on_alarm(SIGALRM);
        } else {
            // other error (should not happen)
            _exit(1);
        }
    }
}
