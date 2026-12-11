#include "sysclib.h"

static void sprintf_putchar(char **p, int c)
{
    if (c < 0x100)
        *(*p)++ = c;
    else
        **p = 0;
}

int sprintf(char *str, const char *format, ...)
{
    va_list ap;
    char *p = str;

    va_start(ap, format);
    return prnt((print_callback_t)sprintf_putchar, &p, format, ap);
}

int vsprintf(char *str, const char *format, va_list ap)
{
    char *p = str;

    return prnt((print_callback_t)sprintf_putchar, &p, format, ap);
}
