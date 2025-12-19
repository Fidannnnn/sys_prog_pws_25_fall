// pw11_ex2.c
// Ex2: "good practice" signals: handlers only store data + set flags.
// Main loop performs open/write/close.

#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <time.h>

static volatile sig_atomic_t counter = 0;

#define QSIZE 64
static volatile sig_atomic_t q_head = 0, q_tail = 0;
static volatile sig_atomic_t term_requested = 0;

// store snapshots (simple parallel arrays)
static volatile sig_atomic_t q_count[QSIZE];
static volatile sig_atomic_t q_sec[QSIZE];
static volatile sig_atomic_t q_nsec[QSIZE];

static const char *LOGFILE = "pw11.log";

static int u64_to_str(unsigned long long x, char *out) {
    char tmp[32];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    else { while (x > 0) { tmp[n++] = (char)('0' + (x % 10)); x /= 10; } }
    for (int i = 0; i < n; i++) out[i] = tmp[n - 1 - i];
    return n;
}

static void on_sigint(int sig) {
    (void)sig;
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);

    sig_atomic_t h = q_head;
    sig_atomic_t next = (h + 1) % QSIZE;
    if (next == q_tail) {
        // queue full => drop (rare in practice)
        return;
    }
    q_count[h] = counter;
    q_sec[h]   = (sig_atomic_t)ts.tv_sec;
    q_nsec[h]  = (sig_atomic_t)ts.tv_nsec;
    q_head = next;
}

static void on_sigterm(int sig) {
    (void)sig;
    term_requested = 1;
}

static void append_sigint_line(int fd, sig_atomic_t c, sig_atomic_t sec, sig_atomic_t nsec) {
    char buf[256];
    int pos = 0;

    const char *p = "SIGINT time=";
    for (int i = 0; p[i]; i++) buf[pos++] = p[i];

    pos += u64_to_str((unsigned long long)sec, buf + pos);
    buf[pos++] = '.';

    unsigned long long ns = (unsigned long long)(unsigned int)nsec;
    char nsbuf[16];
    int nslen = u64_to_str(ns, nsbuf);
    for (int i = 0; i < 9 - nslen; i++) buf[pos++] = '0';
    for (int i = 0; i < nslen; i++) buf[pos++] = nsbuf[i];

    const char *p2 = " counter=";
    for (int i = 0; p2[i]; i++) buf[pos++] = p2[i];

    pos += u64_to_str((unsigned long long)c, buf + pos);
    buf[pos++] = '\n';

    (void)write(fd, buf, (size_t)pos);
}

int main(void) {
    struct sigaction sa_int = {0}, sa_term = {0};
    sa_int.sa_handler = on_sigint;
    sa_term.sa_handler = on_sigterm;

    sigemptyset(&sa_int.sa_mask);
    sigaddset(&sa_int.sa_mask, SIGINT);
    sigaddset(&sa_int.sa_mask, SIGTERM);

    sigemptyset(&sa_term.sa_mask);
    sigaddset(&sa_term.sa_mask, SIGINT);
    sigaddset(&sa_term.sa_mask, SIGTERM);

    sigaction(SIGINT, &sa_int, NULL);
    sigaction(SIGTERM, &sa_term, NULL);

    int fd = open(LOGFILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) return 1;

    for (;;) {
        counter++;

        // drain queue safely by briefly blocking SIGINT while reading indices
        sigset_t set, old;
        sigemptyset(&set);
        sigaddset(&set, SIGINT);
        sigprocmask(SIG_BLOCK, &set, &old);

        while (q_tail != q_head) {
            sig_atomic_t t = q_tail;
            sig_atomic_t c = q_count[t];
            sig_atomic_t s = q_sec[t];
            sig_atomic_t ns = q_nsec[t];
            q_tail = (t + 1) % QSIZE;

            sigprocmask(SIG_SETMASK, &old, NULL);
            append_sigint_line(fd, c, s, ns);
            sigprocmask(SIG_BLOCK, &set, &old);
        }

        int term = term_requested;
        sigprocmask(SIG_SETMASK, &old, NULL);

        if (term) {
            (void)write(fd, "end\n", 4);
            close(fd);
            return 0;
        }
    }
}
