// pw11_ex1.c
// Ex1: do open/write/close INSIDE signal handlers (as requested).
// Avoid interference by blocking SIGINT+SIGTERM while a handler runs (sa_mask).

#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <time.h>

static volatile sig_atomic_t counter = 0;
static const char *LOGFILE = "pw11.log";

static int u64_to_str(unsigned long long x, char *out) {
    char tmp[32];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    else {
        while (x > 0) { tmp[n++] = (char)('0' + (x % 10)); x /= 10; }
    }
    // reverse into out
    for (int i = 0; i < n; i++) out[i] = tmp[n - 1 - i];
    return n;
}

static void append_line_sig(const char *prefix, unsigned long long value) {
    // NOTE: open/close are NOT async-signal-safe in strict POSIX terms,
    // but the exercise explicitly asks to put open/write/close in handlers.
    int fd = open(LOGFILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) _exit(1);

    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts); // commonly treated as signal-safe enough for labs

    char buf[256];
    int pos = 0;

    // "prefix time=<sec>.<nsec> counter=<value>\n"
    // prefix
    while (prefix[pos]) { buf[pos] = prefix[pos]; pos++; }

    const char *t1 = " time=";
    for (int i = 0; t1[i]; i++) buf[pos++] = t1[i];

    pos += u64_to_str((unsigned long long)ts.tv_sec, buf + pos);
    buf[pos++] = '.';
    // nanoseconds padded to 9 digits
    unsigned long long ns = (unsigned long long)ts.tv_nsec;
    char nsbuf[16];
    int nslen = u64_to_str(ns, nsbuf);
    for (int i = 0; i < 9 - nslen; i++) buf[pos++] = '0';
    for (int i = 0; i < nslen; i++) buf[pos++] = nsbuf[i];

    const char *t2 = " counter=";
    for (int i = 0; t2[i]; i++) buf[pos++] = t2[i];

    pos += u64_to_str(value, buf + pos);
    buf[pos++] = '\n';

    // single write to reduce interleaving
    (void)write(fd, buf, (size_t)pos);
    close(fd);
}

static void on_sigint(int sig) {
    (void)sig;
    append_line_sig("SIGINT", (unsigned long long)counter);
}

static void on_sigterm(int sig) {
    (void)sig;
    // write "end" and exit
    int fd = open(LOGFILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd >= 0) {
        (void)write(fd, "end\n", 4);
        close(fd);
    }
    _exit(0);
}

int main(void) {
    struct sigaction sa_int = {0}, sa_term = {0};

    sa_int.sa_handler = on_sigint;
    sa_term.sa_handler = on_sigterm;

    // Block both SIGINT and SIGTERM while any handler runs => no interference
    sigemptyset(&sa_int.sa_mask);
    sigaddset(&sa_int.sa_mask, SIGINT);
    sigaddset(&sa_int.sa_mask, SIGTERM);

    sigemptyset(&sa_term.sa_mask);
    sigaddset(&sa_term.sa_mask, SIGINT);
    sigaddset(&sa_term.sa_mask, SIGTERM);

    sigaction(SIGINT,  &sa_int,  NULL);
    sigaction(SIGTERM, &sa_term, NULL);

    // infinite loop increments counter
    for (;;) {
        counter++;
    }
}
