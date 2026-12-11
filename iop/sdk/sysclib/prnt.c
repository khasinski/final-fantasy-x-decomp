#include "sysclib.h"

/* The 4.3BSD-Tahoe _doprnt() without floating point, writing through a callback. */

#define PUTC(ch) (*cb)(context, ch)
#define ARG() \
    _ulong = flags & LONGINT ? va_arg(ap, long) : flags & SHORTINT ? va_arg(ap, short) : va_arg(ap, int);

#define todigit(c) ((c) - '0')
#define tochar(n) ((n) + '0')

#define BUF 21

#define LONGINT 0x01   /* long integer */
#define LONGDBL 0x02   /* long double; unimplemented */
#define SHORTINT 0x04  /* short integer */
#define ALT 0x08       /* alternate form */
#define LADJUST 0x10   /* left adjustment */
#define ZEROPAD 0x20   /* zero (as opposed to blank) pad */
#define HEXPREFIX 0x40 /* add 0x or 0X prefix */

int prnt(print_callback_t cb, void *context, const char *format, va_list ap)
{
    const char *fmt;      /* format string */
    int ch;               /* character from fmt */
    int cnt;              /* return value accumulator */
    int n;                /* random handy integer */
    char *t;              /* buffer pointer */
    unsigned long _ulong; /* integer arguments %[diouxX] */
    int base;             /* base for [diouxX] conversion */
    int dprec;            /* decimal precision in [diouxX] */
    int fieldsz;          /* field size expanded by sign, etc */
    int flags;            /* flags as above */
    int fpprec;           /* `extra' floating precision in [eEfgG] */
    int prec;             /* precision from format (%.3d), or -1 */
    int realsz;           /* field size expanded by decimal precision */
    int size;             /* size of converted field or string */
    int width;            /* width from format (%8d), or 0 */
    char sign;            /* sign prefix (' ', '+', '-', or \0) */
    char *digs;           /* digits for [diouxX] conversion */
    char buf[BUF];        /* space for %c, %[diouxX] */

    if (format == NULL)
        return 0;
    fmt = format;
    digs = "0123456789abcdef";
    PUTC(0x200);
    cnt = 0;
    for (;;) {
        ch = *fmt;
        if (!ch)
            goto done;
        if (ch != '%') {
            PUTC(ch);
            ++fmt;
            ++cnt;
            continue;
        }

        flags = 0;
        dprec = 0;
        fpprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        switch (*++fmt) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto rflag;
        case '#':
            flags |= ALT;
            goto rflag;
        case '*':
            if ((width = va_arg(ap, int)) >= 0)
                goto rflag;
            width = -width;
            /* FALLTHROUGH */
        case '-':
            flags |= LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if (*++fmt == '*')
                n = va_arg(ap, int);
            else {
                n = 0;
                while (isascii(*fmt) && isdigit(*fmt))
                    n = 10 * n + todigit(*fmt++);
                --fmt;
            }
            prec = n < 0 ? -1 : n;
            goto rflag;
        case '0':
            flags |= ZEROPAD;
            goto rflag;
        case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + todigit(*fmt);
            } while (isascii(*++fmt) && isdigit(*fmt));
            width = n;
            --fmt;
            goto rflag;
        case 'L':
            flags |= LONGDBL;
            goto rflag;
        case 'h':
            flags |= SHORTINT;
            goto rflag;
        case 'l':
            flags |= LONGINT;
            goto rflag;
        case 'c':
            *(t = buf) = va_arg(ap, int);
            size = 1;
            sign = '\0';
            goto pforw;
        case 'D':
            flags |= LONGINT;
            /* FALLTHROUGH */
        case 'd':
        case 'i':
            ARG();
            if ((long)_ulong < 0) {
                _ulong = -_ulong;
                sign = '-';
            }
            base = 10;
            goto number;
        case 'n':
            if (flags & LONGINT)
                *va_arg(ap, long *) = cnt;
            else if (flags & SHORTINT)
                *va_arg(ap, short *) = cnt;
            else
                *va_arg(ap, int *) = cnt;
            break;
        case 'O':
            flags |= LONGINT;
            /* FALLTHROUGH */
        case 'o':
            ARG();
            base = 8;
            goto nosign;
        case 'p':
            _ulong = (unsigned long)va_arg(ap, void *);
            base = 16;
            goto nosign;
        case 's':
            if (!(t = va_arg(ap, char *)))
                t = "(null)";
            if (prec >= 0) {
                char *p;

                if ((p = memchr(t, 0, prec))) {
                    size = p - t;
                    if (size > prec)
                        size = prec;
                } else
                    size = prec;
            } else
                size = strlen(t);
            sign = '\0';
            goto pforw;
        case 'U':
            flags |= LONGINT;
            /* FALLTHROUGH */
        case 'u':
            ARG();
            base = 10;
            goto nosign;
        case 'X':
            digs = "0123456789ABCDEF";
            /* FALLTHROUGH */
        case 'x':
            ARG();
            base = 16;
            /* leading 0x/X only if non-zero */
            if (flags & ALT && _ulong != 0)
                flags |= HEXPREFIX;

            /* unsigned conversions */
        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0)
                flags &= ~ZEROPAD;

            t = buf + BUF;
            if (_ulong != 0 || prec != 0) {
                do {
                    *--t = digs[_ulong % base];
                    _ulong /= base;
                } while (_ulong);
                digs = "0123456789abcdef";
                if (flags & ALT && base == 8 && *t != '0')
                    *--t = '0'; /* octal leading 0 */
            }
            size = buf + BUF - t;

        pforw:
            fieldsz = size + fpprec;
            if (sign)
                fieldsz++;
            if (flags & HEXPREFIX)
                fieldsz += 2;
            realsz = dprec > fieldsz ? dprec : fieldsz;

            /* right-adjusting blank padding */
            if ((flags & (LADJUST | ZEROPAD)) == 0 && width)
                for (n = realsz; n < width; n++)
                    PUTC(' ');
            /* prefix */
            if (sign)
                PUTC(sign);
            if (flags & HEXPREFIX) {
                PUTC('0');
                PUTC((char)*fmt);
            }
            /* right-adjusting zero padding */
            if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD)
                for (n = realsz; n < width; n++)
                    PUTC('0');
            /* leading zeroes from decimal precision */
            for (n = fieldsz; n < dprec; n++)
                PUTC('0');

            /* the string or number proper */
            n = size;
            while (--n >= 0)
                PUTC(*t++);
            /* trailing f.p. zeroes */
            while (--fpprec >= 0)
                PUTC('0');
            /* left-adjusting padding (always blank) */
            if (flags & LADJUST)
                for (n = realsz; n < width; n++)
                    PUTC(' ');
            /* finally, adjust cnt */
            cnt += width > realsz ? width : realsz;
            break;
        case '\0': /* "%?" prints ?, unless ? is NULL */
        done:
            PUTC(0x201);
            return cnt;
        default:
            PUTC((char)*fmt);
            cnt++;
        }
        ++fmt;
    }
    /* NOTREACHED */
}
