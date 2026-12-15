#include <signal.h>
#include <string.h>
#include "terminal.h"

static void handle_signal(int signum) {
    terminal_restore();
    signal(signum, SIG_DFL);
    raise(signum);
}

static void wake_up(int signum) {
    (void)signum;
}

static int catch_signal(int signum, const struct sigaction *action) {
    struct sigaction current;

    if (sigaction(signum, NULL, &current) == -1) {
        return 0;
    }
    return sigaction(signum, action, NULL);
}

int terminal_catch_signals(void) {
    const int signums[] = {SIGHUP, SIGINT, SIGQUIT, SIGTERM, SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGABRT};
    struct sigaction action;

    memset(&action, 0, sizeof(action));
    action.sa_handler = handle_signal;
    sigfillset(&action.sa_mask);
    for (size_t i = 0; i < sizeof(signums) / sizeof(signums[0]); i++) {
        if (catch_signal(signums[i], &action) == -1) {
            return -1;
        }
    }
    action.sa_handler = wake_up;
    return sigaction(SIGWINCH, &action, NULL);
}
