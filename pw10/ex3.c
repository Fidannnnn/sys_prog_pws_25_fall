// ex3_psignal_any.c
// Install handlers for most signals using signal().
// On receiving any caught signal, display meaning via psignal(), then exit.

#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static void on_any(int sig) {
    psignal(sig, "Received signal");
    _exit(0);
}

int main(void) {
    // Install for a broad set of signals.
    // SIGKILL and SIGSTOP cannot be caught; skip them.
    for (int s = 1; s < NSIG; s++) {
        if (s == SIGKILL || s == SIGSTOP) continue;
        signal(s, on_any);
    }

    // Wait forever until a signal arrives
    for (;;) pause();
}
