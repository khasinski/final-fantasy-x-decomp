/* STDIO: printf family on top of sysclib prnt() */
#include "stdio.h"

typedef struct {
    short fd;
    short len;
    char buf[64];
} PrintBuf;

static void print_putc(PrintBuf *p, int c)
{
    short n;

    if (c == 0x200) {
        p->len = 0;
        return;
    }
    if (c == 0x201) {
        if (p->len > 0)
            write(p->fd, p->buf, p->len);
        return;
    }
    if (c == '\n')
        print_putc(p, '\r');
    n = ++p->len;
    p->buf[n - 1] = c;
    if (n == 64) {
        p->len = 0;
        write(p->fd, p->buf, 64);
    }
}

int fdprintf(int fd, const char *fmt, ...)
{
    PrintBuf pb;
    va_list ap;

    va_start(ap, fmt);
    pb.fd = fd;
    pb.len = 0;
    prnt((void (*)(void *, int))print_putc, &pb, fmt, ap);
}

int vfdprintf(int fd, const char *fmt, va_list ap)
{
    PrintBuf pb;

    pb.fd = fd;
    pb.len = 0;
    prnt((void (*)(void *, int))print_putc, &pb, fmt, ap);
}

int printf(const char *fmt, ...)
{
    PrintBuf pb;
    va_list ap;

    va_start(ap, fmt);
    pb.fd = 1;
    pb.len = 0;
    prnt((void (*)(void *, int))print_putc, &pb, fmt, ap);
}
