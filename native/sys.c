#include "bouncer.h"

#include <errno.h>

int bouncer_socketpair(int out[2]) {
    (void)out;
    return -ENOSYS;
}

int bouncer_spawn(const char *user, const char *argv, size_t argv_len, const char *envp, size_t envp_len, int fd3, int fd4, const char *log_path) {
    (void)user;
    (void)argv;
    (void)argv_len;
    (void)envp;
    (void)envp_len;
    (void)fd3;
    (void)fd4;
    (void)log_path;
    return -ENOSYS;
}

int bouncer_wait_any(int *status) {
    (void)status;
    return -ENOSYS;
}

int bouncer_kill(int pid, int signal) {
    (void)pid;
    (void)signal;
    return -ENOSYS;
}

int bouncer_poll2(int a, int b, int timeout_ms) {
    (void)a;
    (void)b;
    (void)timeout_ms;
    return -ENOSYS;
}

int bouncer_read(int fd, void *buf, size_t n) {
    (void)fd;
    (void)buf;
    (void)n;
    return -ENOSYS;
}

int bouncer_write_all(int fd, const void *buf, size_t n) {
    (void)fd;
    (void)buf;
    (void)n;
    return -ENOSYS;
}

int bouncer_term_requested(void) {
    return -ENOSYS;
}

int bouncer_vt_activate(int vt) {
    (void)vt;
    return -ENOSYS;
}

int bouncer_random(void *buf, size_t n) {
    (void)buf;
    (void)n;
    return -ENOSYS;
}

int bouncer_write_private(const char *path, const char *owner, const void *buf, size_t n) {
    (void)path;
    (void)owner;
    (void)buf;
    (void)n;
    return -ENOSYS;
}

int bouncer_in_group(const char *user, const char *group) {
    (void)user;
    (void)group;
    return -ENOSYS;
}

int bouncer_harden(void) {
    return -ENOSYS;
}

void bouncer_wipe(void *buf, size_t n) {
    (void)buf;
    (void)n;
}

int bouncer_run_stdin(const char *argv, size_t argv_len, const void *input, size_t n) {
    (void)argv;
    (void)argv_len;
    (void)input;
    (void)n;
    return -ENOSYS;
}

int bouncer_rescue_connect(void) {
    return -ENOSYS;
}
