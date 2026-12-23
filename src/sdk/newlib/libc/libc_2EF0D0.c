/* tu_364 0x2ef0d0-0x2f032c: high; ~dbg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

/* Module: newlib libc (reent, stdio, strtod/strtol, rand) */

void func_002EF190(W11Reent *ptr) {
}

void func_002EF198(W11Reent *ptr) {
}

int _open_r(W11Reent *ptr, const char *path, int flags, int mode)
{
    int r;

    g_LibcErrno = 0;
    r = func_002F89F8(path, flags, mode);
    if (r == -1) {
        if (g_LibcErrno != 0) {
            ptr->_errno = g_LibcErrno;
        }
    }
    return r;
}

int _printf_r(W11Reent *ptr, const char *fmt, ...)
{
    va_list ap;

    R7_VA_START(ap, fmt, 6);
    return _vfprintf_r(ptr, ptr->_stdout, fmt, ap);
}

int func_002EF240(const char *fmt, ...)
{
    int ret;
    va_list ap;

    R7_VA_START(ap, fmt, 7);
    g_LibcImpurePtr->_stdout->_data = g_LibcImpurePtr;
    ret = func_002F2250(g_LibcImpurePtr->_stdout, fmt, ap);
    return ret;
}

int _puts_r(W11Reent *ptr, const char *s)
{
    int c = func_002F0840(s);
    V7Uio uio;
    V7Iov iov[2];

    iov[0].iov_base = s;
    iov[0].iov_len = c;
    iov[1].iov_base = g_LibcPutsNewlineStr;
    iov[1].iov_len = 1;
    uio.uio_resid = c + 1;
    uio.uio_iov = &iov[0];
    uio.uio_iovcnt = 2;
    return func_002F5E90(ptr->_stdout, &uio) ? -1 : '\n';
}

int func_002EF318(const char *s)
{
    return _puts_r(g_LibcImpurePtr, s);
}

#define QSORT_MIN(a, b) ((a) < (b) ? (a) : (b))
#define swapcode(TYPE, parmi, parmj, n) { \
    long i = (n) / sizeof(TYPE); \
    TYPE *pi = (TYPE *)(parmi); \
    TYPE *pj = (TYPE *)(parmj); \
    do { \
        TYPE t = *pi; \
        *pi++ = *pj; \
        *pj++ = t; \
    } while (--i > 0); \
}
#define SWAPINIT(a, es) swaptype = ((char *)a - (char *)0) % sizeof(long) || \
    es % sizeof(long) ? 2 : es == sizeof(long) ? 0 : 1;

static inline void swapfunc(char *a, char *b, int n, int swaptype)
{
    if (swaptype <= 1) {
        swapcode(long, a, b, n)
    } else {
        swapcode(char, a, b, n)
    }
}

#define swap(a, b) \
    if (swaptype == 0) { \
        long t = *(long *)(a); \
        *(long *)(a) = *(long *)(b); \
        *(long *)(b) = t; \
    } else { \
        swapfunc(a, b, es, swaptype); \
    }

#define vecswap(a, b, n) if ((n) > 0) swapfunc(a, b, n, swaptype)

static inline char *med3(char *a, char *b, char *c, int (*cmp)(const void *, const void *))
{
    return cmp(a, b) < 0 ? (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a))
                         : (cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c));
}

void func_002EF340(void *a, u32 n, u32 es, int (*cmp)(const void *, const void *))
{
    char *pa, *pb, *pc, *pd, *pl, *pm, *pn;
    int d, r, swaptype, swap_cnt;

loop:
    SWAPINIT(a, es);
    swap_cnt = 0;
    if (n < 7) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es) {
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es) {
                swap(pl, pl - es);
            }
        }
        return;
    }
    pm = (char *)a + (n / 2) * es;
    if (n > 7) {
        pl = a;
        pn = (char *)a + (n - 1) * es;
        if (n > 40) {
            d = (n / 8) * es;
            pl = med3(pl, pl + d, pl + 2 * d, cmp);
            pm = med3(pm - d, pm, pm + d, cmp);
            pn = med3(pn - 2 * d, pn - d, pn, cmp);
        }
        pm = med3(pl, pm, pn, cmp);
    }
    swap(a, pm);
    pa = pb = (char *)a + es;
    pc = pd = (char *)a + (n - 1) * es;
    for (;;) {
        while (pb <= pc && (r = cmp(pb, a)) <= 0) {
            if (r == 0) {
                swap_cnt = 1;
                swap(pa, pb);
                pa += es;
            }
            pb += es;
        }
        while (pb <= pc && (r = cmp(pc, a)) >= 0) {
            if (r == 0) {
                swap_cnt = 1;
                swap(pc, pd);
                pd -= es;
            }
            pc -= es;
        }
        if (pb > pc) {
            break;
        }
        swap(pb, pc);
        swap_cnt = 1;
        pb += es;
        pc -= es;
    }
    if (swap_cnt == 0) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es) {
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es) {
                swap(pl, pl - es);
            }
        }
        return;
    }
    pn = (char *)a + n * es;
    r = QSORT_MIN(pa - (char *)a, pb - pa);
    vecswap(a, pb - r, r);
    r = QSORT_MIN(pd - pc, pn - pd - es);
    vecswap(pb, pn - r, r);
    if ((r = pb - pa) > es) {
        func_002EF340(a, r / es, es, cmp);
    }
    if ((r = pd - pc) > es) {
        a = pn - r;
        n = r / es;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
}
#undef QSORT_MIN
#undef swapcode
#undef SWAPINIT
#undef swap
#undef vecswap

void func_002EFD68(u32 seed)
{
    g_LibcImpurePtr->_rand_next = seed;
}

int func_002EFD78(void)
{
    W11Reent *r = g_LibcImpurePtr;

    r->_rand_next = r->_rand_next * 1103515245 + 12345;
    return r->_rand_next & 0x7fffffff;
}

int lflush(W11File *fp)
{
    return fflush(fp);
}

int func_002EFDC8(W11File *fp)
{
    V7_CHECK_INIT(fp);
    fp->_r = 0;
    if (fp->_flags & 0x20) {
        return -1;
    }
    if ((fp->_flags & 4) == 0) {
        if ((fp->_flags & 0x10) == 0) {
            return -1;
        }
        if (fp->_flags & 8) {
            if (fflush(fp)) {
                return -1;
            }
            fp->_flags &= ~8;
            fp->_w = 0;
            fp->_lbfsize = 0;
        }
        fp->_flags |= 4;
    } else {
        if (fp->_ub_base != 0) {
            if (fp->_ub_base != fp->_ubuf) {
                _free_r(fp->_data, fp->_ub_base);
            }
            fp->_ub_base = 0;
            if ((fp->_r = fp->_ur) != 0) {
                fp->_p = fp->_up;
                return 0;
            }
        }
    }
    if (fp->_bf_base == 0) {
        func_002EE288(fp);
    }
    if (fp->_flags & (1 | 2)) {
        _fwalk(fp->_data, lflush);
    }
    fp->_p = fp->_bf_base;
    fp->_r = fp->_read(fp->_cookie, (char *)fp->_p, fp->_bf_size);
    fp->_flags &= ~0x2000;
    if (fp->_r <= 0) {
        if (fp->_r == 0) {
            fp->_flags |= 0x20;
        } else {
            fp->_r = 0;
            fp->_flags |= 0x40;
        }
        return -1;
    }
    return 0;
}

u32 _sbrk_r(W11Reent *ptr, int a)
{
    u32 r;

    g_LibcErrno = 0;
    r = func_002F8A38(a);
    if (r == 0xFFFFFFFF) {
        if (g_LibcErrno != 0) {
            ptr->_errno = g_LibcErrno;
        }
    }
    return r;
}

int _sprintf_r(W11Reent *ptr, char *buf, const char *fmt, ...)
{
    W11File f;
    va_list ap;
    int ret;

    R7_VA_START(ap, fmt, 5);
    f._flags = 0x208;
    f._bf_base = f._p = (u8 *)buf;
    f._bf_size = f._w = 0x7FFFFFFF;
    f._data = ptr;
    ret = func_002F2250(&f, fmt, ap);
    *f._p = 0;
    return ret;
}

int func_002F0008(char *buf, const char *fmt, ...)
{
    W11File f;
    va_list ap;
    int ret;

    R7_VA_START(ap, fmt, 6);
    f._flags = 0x208;
    f._bf_base = f._p = (u8 *)buf;
    f._bf_size = f._w = 0x7FFFFFFF;
    f._data = g_LibcImpurePtr;
    ret = func_002F2250(&f, fmt, ap);
    *f._p = 0;
    return ret;
}

int func_002F0078(void *cookie, char *buf, int n)
{
    return 0;
}

int func_002F0080(const char *str, const char *fmt, ...)
{
    int ret;
    va_list ap;
    W11File f;

    f._flags = 4;
    f._bf_base = f._p = (u8 *)str;
    f._bf_size = f._r = func_002F0840(str);
    f._read = func_002F0078;
    f._ub_base = 0;
    f._lb_base = 0;
    f._data = g_LibcImpurePtr;
    R7_VA_START(ap, fmt, 6);
    ret = func_002F3A70(&f, fmt, ap);
    return ret;
}

/* Module: newlib libc (reent, stdio, strtod/strtol, rand) */

int func_002F0108(void *cookie, char *buf, int n)
{
    W11File *fp = cookie;
    int ret = _read_r(fp->_data, fp->_file, buf, n);

    if (ret >= 0) {
        fp->_offset += ret;
    } else {
        fp->_flags &= ~0x1000;
    }
    return ret;
}

int func_002F0170(void *cookie, const char *buf, int n)
{
    W11File *fp = cookie;
    int w;
    if (fp->_flags & 0x100) {
        _lseek_r(fp->_data, fp->_file, 0, 2);
    }
    fp->_flags &= ~0x1000;
    w = _write_r(fp->_data, fp->_file, buf, n);
    return w;
}

long func_002F01F0(void *cookie, long off, int whence)
{
    W11File *fp = cookie;
    long ret = _lseek_r(fp->_data, fp->_file, off, whence);

    if (ret == -1) {
        fp->_flags &= ~0x1000;
    } else {
        fp->_offset = ret;
        fp->_flags |= 0x1000;
    }
    return ret;
}

int func_002F0258(void *cookie)
{
    W11File *fp = cookie;
    return _close_r(fp->_data, fp->_file);
}

int strcasecmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && v7_tolower(*s1) == v7_tolower(*s2)) {
        s1++;
        s2++;
    }
    return v7_tolower(*(u8 *)s1) - v7_tolower(*(u8 *)s2);
}
