// ex2_core_sigquit.c
// Same counter as Ex1 (SIGINT handler).
// Do NOT install a SIGQUIT handler so SIGQUIT keeps its default action (core dump).

#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static volatile sig_atomic_t counter = 0;

static void write_number(int n) {
    char buf[32];
    int i = 0;

    if (n == 0) buf[i++] = '0';
    else {
        char tmp[32];
        int j = 0;
        while (n > 0 && j < (int)sizeof(tmp)) {
            tmp[j++] = (char)('0' + (n % 10));
            n /= 10;
        }
        while (j > 0) buf[i++] = tmp[--j];
    }

    buf[i++] = '\n';
    write(STDOUT_FILENO, buf, i);
}

static void on_sigint(int sig) {
    (void)sig;
    counter++;
    write(STDOUT_FILENO, "SIGINT count = ", 15);
    write_number((int)counter);
}

int main(void) {
    signal(SIGINT, on_sigint);

    // IMPORTANT: do NOT set handler for SIGQUIT
    // so Ctrl+\ will generate a core file (if enabled).

    for (;;) pause();
}
