#include "bouncer.h"

#include <errno.h>
#include <X11/Xlib.h>
#include <X11/extensions/Xrandr.h>
#include <cairo-ft.h>
#include <cairo-xlib.h>

int bouncer_draw_open_x(const char *font, const char *brand_font) {
    (void)font;
    (void)brand_font;
    return -ENOSYS;
}

int bouncer_draw_open_close_button(void) {
    return -ENOSYS;
}

int bouncer_draw_ping(void) {
    return -ENOSYS;
}

int bouncer_draw_open_image(int w, int h, const char *font, const char *brand_font) {
    (void)w;
    (void)h;
    (void)font;
    (void)brand_font;
    return -ENOSYS;
}

void bouncer_draw_size(int *x, int *y, int *w, int *h) {
    (void)x;
    (void)y;
    (void)w;
    (void)h;
}

void bouncer_draw_rect(double x, double y, double w, double h, double radius, uint32_t rgb, double stroke) {
    (void)x;
    (void)y;
    (void)w;
    (void)h;
    (void)radius;
    (void)rgb;
    (void)stroke;
}

void bouncer_draw_circle(double cx, double cy, double r, uint32_t rgb, double stroke) {
    (void)cx;
    (void)cy;
    (void)r;
    (void)rgb;
    (void)stroke;
}

void bouncer_draw_icon(int icon, double x, double y, double size, uint32_t rgb) {
    (void)icon;
    (void)x;
    (void)y;
    (void)size;
    (void)rgb;
}

double bouncer_draw_text(int face, double x, double y, double size, uint32_t rgb, const char *utf8) {
    (void)face;
    (void)x;
    (void)y;
    (void)size;
    (void)rgb;
    (void)utf8;
    return -ENOSYS;
}

double bouncer_draw_measure(int face, double size, const char *utf8) {
    (void)face;
    (void)size;
    (void)utf8;
    return -ENOSYS;
}

int bouncer_draw_present(void) {
    return -ENOSYS;
}

int bouncer_draw_save_png(const char *path) {
    (void)path;
    return -ENOSYS;
}

int bouncer_draw_event(int timeout_ms, int socket_fd, struct bouncer_event *out) {
    (void)timeout_ms;
    (void)socket_fd;
    (void)out;
    return -ENOSYS;
}
