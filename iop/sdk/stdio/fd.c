/* STDIO: character and line I/O on file descriptors */
#include "stdio.h"

int column;

int fdputc(int c, int fd)
{
    char ch = c;

    switch ((char)c) {
    case '\n':
        write(fd, "\r\n", 2);
        column = 0;
        break;
    case '\t':
        write(fd, "        ", 8 - (column & 7));
        column = (column & ~7) + 8;
        break;
    default:
        if (look_ctype_table(c) & 0x97)
            column++;
        write(fd, &ch, 1);
        break;
    }
    return c;
}

int putchar(int c)
{
    return fdputc(c, 1);
}

int fdputs(const char *s, int fd)
{
    char c;

    if (s == 0)
        s = "<NULL>";
    while ((c = *s++) != 0)
        fdputc(c, fd);
    return 0;
}

int puts(const char *s)
{
    return fdputs(s, 1);
}

int fdgetc(int fd)
{
    unsigned char c;

    if (read(fd, &c, 1) == 1)
        return c;
    return -1;
}

int getchar(void)
{
    return fdgetc(0);
}

char *fdgets(char *buf, int fd)
{
    char *p = buf;
    char *end = p + 125;
    char c;

    for (;;) {
        switch ((char)(c = fdgetc(fd))) {
        case 0x16:
            c = fdgetc(fd);
            if (p < end) {
                *p++ = c;
                if (ioman_22(fd) & 1)
                    fdputc(c, fd ? fd : 1);
            } else {
                if (ioman_22(fd) & 1)
                    fdputc(7, fd ? fd : 1);
            }
            break;
        case '\n':
        case '\r':
        case -1:
            if (ioman_22(fd) & 1)
                fdputc('\n', fd ? fd : 1);
            *p = 0;
            return buf;
        case 8:
        case 0x7f:
            if (buf < p) {
                p--;
                if (ioman_22(fd) & 1) {
                    fdputc(8, fd ? fd : 1);
                    fdputc(' ', fd ? fd : 1);
                    fdputc(8, fd ? fd : 1);
                }
            }
            break;
        case '\t':
            c = ' ';
        default:
            if ((look_ctype_table(c) & 0x97) && p < end) {
                *p++ = c;
                if (ioman_22(fd) & 1)
                    fdputc(c, fd ? fd : 1);
            } else {
                if (ioman_22(fd) & 1)
                    fdputc(7, fd ? fd : 1);
            }
            break;
        }
    }
}

char *gets(char *buf)
{
    return fdgets(buf, 0);
}
