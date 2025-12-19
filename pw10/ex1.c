// ex1_sigint_counter.c
// V7-style signals: signal() + handler
// Count SIGINT (Ctrl+C). Print and increment inside handler (NOT in main).
// After 5 SIGINT, exit.

#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static volatile sig_atomic_t counter = 0;

// small helper to print an integer using only write() (safe enough for this lab)
static void write_number(int n) {
    char buf[32];
    int i = 0;

    if (n == 0) {
        buf[i++] = '0';
    } else {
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

    if (counter >= 5) {
        write(STDOUT_FILENO, "Reached 5, stopping.\n", 21);
        _exit(0); // end immediately
    }
}

int main(void) {
    signal(SIGINT, on_sigint);

    // main does NOT increment/print. It just waits for signals.
    for (;;) pause();
}
