#include "bouncer.h"

#include <errno.h>
#include <security/pam_appl.h>

int bouncer_pam_auth(int fd, const char *service, const char *user, const char *tty, void **handle) {
    (void)fd;
    (void)service;
    (void)user;
    (void)tty;
    (void)handle;
    return -ENOSYS;
}

int bouncer_pam_putenv(void *handle, const char *assignment) {
    (void)handle;
    (void)assignment;
    return -ENOSYS;
}

int bouncer_pam_open(void *handle) {
    (void)handle;
    return -ENOSYS;
}

int bouncer_pam_run(void *handle, const char *user, const char *path, const char *arg) {
    (void)handle;
    (void)user;
    (void)path;
    (void)arg;
    return -ENOSYS;
}

void bouncer_pam_close(void *handle) {
    (void)handle;
}
