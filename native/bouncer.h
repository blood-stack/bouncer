#ifndef BOUNCER_H
#define BOUNCER_H

#include <stddef.h>
#include <stdint.h>

struct bouncer_event {
    int kind;            /* 0 timeout, 1 key, 2 click, 3 redraw, 4 socket readable, 5 display lost */
    int x;
    int y;
    uint32_t keysym;
    uint32_t modifiers;
    char text[32];
};

/* Every int function returns 0 or a non-negative value on success and -errno on failure. */
int  bouncer_pam_auth(int fd, const char *service, const char *user, const char *tty, void **handle);
int  bouncer_pam_putenv(void *handle, const char *assignment);
int  bouncer_pam_open(void *handle);
int  bouncer_pam_run(void *handle, const char *user, const char *path, const char *arg);
void bouncer_pam_close(void *handle);

int  bouncer_socketpair(int out[2]);
/* argv and envp are blocks of NUL-terminated strings back to back; the length counts every NUL. fd -1 = none. */
int  bouncer_spawn(const char *user, const char *argv, size_t argv_len, const char *envp, size_t envp_len,
                   int fd3, int fd4, const char *log_path);
int  bouncer_wait_any(int *status);          /* WNOHANG; 0 when no child has exited */
int  bouncer_kill(int pid, int signal);
int  bouncer_poll2(int a, int b, int timeout_ms); /* bit 0: a readable, bit 1: b readable */
int  bouncer_read(int fd, void *buf, size_t n);
int  bouncer_write_all(int fd, const void *buf, size_t n);
int  bouncer_term_requested(void);
int  bouncer_vt_activate(int vt);
int  bouncer_random(void *buf, size_t n);
int  bouncer_write_private(const char *path, const char *owner, const void *buf, size_t n); /* 0600, O_NOFOLLOW */
int  bouncer_in_group(const char *user, const char *group);
int  bouncer_harden(void);                   /* RLIMIT_CORE 0, PR_SET_DUMPABLE 0, mlockall */
void bouncer_wipe(void *buf, size_t n);
int  bouncer_run_stdin(const char *argv, size_t argv_len, const void *input, size_t n); /* waits, returns exit code */

int  bouncer_draw_open_x(const char *font, const char *brand_font);
int  bouncer_draw_open_close_button(void);     /* small raised window, top right of the primary monitor */
int  bouncer_draw_ping(void);                  /* XSync round trip */
int  bouncer_rescue_connect(void);             /* connects to /run/bouncer-rescue.sock */
int  bouncer_draw_open_image(int w, int h, const char *font, const char *brand_font);
void bouncer_draw_size(int *x, int *y, int *w, int *h);   /* primary monitor */
void bouncer_draw_rect(double x, double y, double w, double h, double radius, uint32_t rgb, double stroke);
void bouncer_draw_circle(double cx, double cy, double r, uint32_t rgb, double stroke);
void bouncer_draw_icon(int icon, double x, double y, double size, uint32_t rgb);
double bouncer_draw_text(int face, double x, double y, double size, uint32_t rgb, const char *utf8);
double bouncer_draw_measure(int face, double size, const char *utf8);
int  bouncer_draw_present(void);
int  bouncer_draw_save_png(const char *path);
int  bouncer_draw_event(int timeout_ms, int socket_fd, struct bouncer_event *out);

#endif
