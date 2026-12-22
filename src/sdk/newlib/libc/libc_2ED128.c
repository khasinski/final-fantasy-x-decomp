/* tu_362 0x2ed128-0x2eeda8: low; ~set (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

int func_002ED128(W11File *fp)
{
    int r;

    if (fp == 0) {
        return 0;
    }
    V7_CHECK_INIT(fp);
    if (fp->_flags == 0) {
        return 0;
    }
    r = fp->_flags & 8 ? fflush(fp) : 0;
    if (fp->_close != 0 && fp->_close(fp->_cookie) < 0) {
        r = -1;
    }
    if (fp->_flags & 0x80) {
        _free_r(fp->_data, fp->_bf_base);
    }
    if (fp->_ub_base != 0) {
        if (fp->_ub_base != fp->_ubuf) {
            _free_r(fp->_data, fp->_ub_base);
        }
        fp->_ub_base = 0;
    }
    if (fp->_lb_base != 0) {
        _free_r(fp->_data, fp->_lb_base);
        fp->_lb_base = 0;
    }
    fp->_flags = 0;
    return r;
}

int fflush(W11File *fp)
{
    u8 *p;
    int n, t;

    if (fp == 0) {
        return _fwalk(g_LibcImpurePtr, fflush);
    }
    V7_CHECK_INIT(fp);
    t = fp->_flags;
    if ((t & 8) == 0 || (p = fp->_bf_base) == 0) {
        return 0;
    }
    n = fp->_p - p;
    fp->_p = p;
    fp->_w = t & (1 | 2) ? 0 : fp->_bf_size;
    while (n > 0) {
        t = fp->_write(fp->_cookie, (char *)p, n);
        if (t <= 0) {
            fp->_flags |= 0x40;
            return -1;
        }
        p += t;
        n -= t;
    }
    return 0;
}

void func_002ED338(W11File *ptr, int flags, int file, W11Reent *data)
{
    ptr->_p = 0;
    ptr->_r = 0;
    ptr->_w = 0;
    ptr->_flags = flags;
    ptr->_file = file;
    ptr->_bf_base = 0;
    ptr->_lbfsize = 0;
    ptr->_cookie = ptr;
    ptr->_read = func_002F0108;
    ptr->_write = func_002F0170;
    ptr->_seek = func_002F01F0;
    ptr->_close = func_002F0258;
    ptr->_data = data;
}

struct W11Glue *func_002ED390(W11Reent *d, int n)
{
    struct W11Glue *g;
    W11File *p;

    g = _malloc_r(d, sizeof(*g) + n * sizeof(W11File));
    if (g == 0) {
        return 0;
    }
    p = (W11File *)(g + 1);
    g->_next = 0;
    g->_niobs = n;
    g->_iobs = p;
    func_002EF0D0(p, 0, n * sizeof(W11File));
    return g;
}

W11File *func_002ED400(W11Reent *d)
{
    W11File *fp;
    int n;
    struct W11Glue *g;

    if (!d->__sdidinit) {
        func_002ED500(d);
    }
    for (g = &d->__sglue;; g = g->_next) {
        for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++) {
            if (fp->_flags == 0) {
                goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        if (g->_next == 0 && (g->_next = func_002ED390(d, 4)) == 0) {
            break;
        }
    }
    d->_errno = 12;
    return 0;
found:
    fp->_flags = 1;
    fp->_p = 0;
    fp->_w = 0;
    fp->_r = 0;
    fp->_bf_base = 0;
    fp->_bf_size = 0;
    fp->_lbfsize = 0;
    fp->_file = -1;
    fp->_ub_base = 0;
    fp->_ub_size = 0;
    fp->_lb_base = 0;
    fp->_lb_size = 0;
    fp->_data = d;
    return fp;
}

void _cleanup_r(W11Reent *r)
{
    _fwalk(r, fflush);
}

void func_002ED4F0(void)
{
    _cleanup_r(g_LibcImpurePtr);
}

void func_002ED500(W11Reent *s)
{
    s->__cleanup = _cleanup_r;
    s->__sdidinit = 1;
    func_002ED338(s->__sf + 0, 4, 0, s);
    func_002ED338(s->__sf + 1, 9, 1, s);
    func_002ED338(s->__sf + 2, 10, 2, s);
    s->__sglue._next = 0;
    s->__sglue._niobs = 3;
    s->__sglue._iobs = &s->__sf[0];
}

W11File *_fopen_r(W11Reent *ptr, const char *file, const char *mode)
{
    W11File *fp;
    int f;
    int flags, oflags;

    if ((flags = func_002F5CC8(ptr, (char *)mode, &oflags)) == 0) {
        return 0;
    }
    if ((fp = func_002ED400(ptr)) == 0) {
        return 0;
    }
    if ((f = _open_r(fp->_data, file, oflags, 0666)) < 0) {
        fp->_flags = 0;
        return 0;
    }
    fp->_file = f;
    fp->_flags = flags;
    fp->_cookie = fp;
    fp->_read = func_002F0108;
    fp->_write = func_002F0170;
    fp->_seek = func_002F01F0;
    fp->_close = func_002F0258;
    if (fp->_flags & 0x100) {
        fseek(fp, 0, 2);
    }
    return fp;
}

W11File *func_002ED670(const char *file, const char *mode)
{
    return _fopen_r(g_LibcImpurePtr, file, mode);
}

int func_002ED6A0(W11File *fp, const char *fmt, ...)
{
    va_list ap;

    R7_VA_START(ap, fmt, 6);
    return func_002F2250(fp, fmt, ap);
}

/* _free_r (dlmalloc fREe) */
void _free_r(W11Reent *ptr, void *mem)
{
    V7MChunk *p;
    u32 hd;
    u32 sz;
    int idx;
    V7MChunk *next;
    u32 nextsz;
    u32 prevsz;
    V7MChunk *bck;
    V7MChunk *fwd;
    int islr;

    if (mem == 0) {
        return;
    }
    func_002EF190(ptr);
    p = (V7MChunk *)((char *)mem - 2 * sizeof(u32));
    hd = p->size;
    sz = hd & ~1;
    next = (V7MChunk *)((char *)p + sz);
    nextsz = next->size & ~3;
    if (next == V7_TOP) {
        sz += nextsz;
        if (!(hd & 1)) {
            prevsz = p->prev_size;
            p = (V7MChunk *)((char *)p - prevsz);
            sz += prevsz;
            V7_UNLINK(p, bck, fwd);
        }
        p->size = sz | 1;
        V7_TOP = p;
        if ((unsigned long)sz >= (unsigned long)g_MallocTrimThreshold) {
            _malloc_trim_r(ptr, g_MallocTopPad);
        }
        func_002EF198(ptr);
        return;
    }
    next->size = nextsz;
    islr = 0;
    if (!(hd & 1)) {
        prevsz = p->prev_size;
        p = (V7MChunk *)((char *)p - prevsz);
        sz += prevsz;
        if (p->fd == V7_LAST_REMAINDER) {
            islr = 1;
        } else {
            V7_UNLINK(p, bck, fwd);
        }
    }
    if (!(((V7MChunk *)((char *)next + nextsz))->size & 1)) {
        sz += nextsz;
        if (!islr && next->fd == V7_LAST_REMAINDER) {
            islr = 1;
            V7_LAST_REMAINDER->fd = V7_LAST_REMAINDER->bk = p;
            p->fd = p->bk = V7_LAST_REMAINDER;
        } else {
            V7_UNLINK(next, bck, fwd);
        }
    }
    p->size = sz | 1;
    ((V7MChunk *)((char *)p + sz))->prev_size = sz;
    if (!islr) {
        if (sz < 512) {
            idx = (unsigned long)sz >> 3;
            V7_MARK_BINBLOCK(idx);
            bck = V7_BIN_AT(idx);
            fwd = bck->fd;
            p->bk = bck;
            p->fd = fwd;
            fwd->bk = bck->fd = p;
        } else {
            idx = ((((unsigned long)sz) >> 9) == 0) ? (((unsigned long)sz) >> 3)
                : ((((unsigned long)sz) >> 9) <= 4) ? 56 + (((unsigned long)sz) >> 6)
                : ((((unsigned long)sz) >> 9) <= 20) ? 91 + (((unsigned long)sz) >> 9)
                : ((((unsigned long)sz) >> 9) <= 84) ? 110 + (((unsigned long)sz) >> 12)
                : ((((unsigned long)sz) >> 9) <= 340) ? 119 + (((unsigned long)sz) >> 15)
                : ((((unsigned long)sz) >> 9) <= 1364) ? 124 + (((unsigned long)sz) >> 18)
                : 126;
            bck = V7_BIN_AT(idx);
            fwd = bck->fd;
            if (fwd == bck) {
                V7_MARK_BINBLOCK(idx);
            } else {
                while (fwd != bck && sz < (fwd->size & ~3)) {
                    fwd = fwd->fd;
                }
                bck = fwd->bk;
            }
            p->bk = bck;
            p->fd = fwd;
            fwd->bk = bck->fd = p;
        }
    }
    func_002EF198(ptr);
}

extern char *g_MallocSbrkBase; /* sbrk_base */
extern struct { int arena; } g_MallocCurrentMallinfo; /* current_mallinfo */
struct W11Reent;
u32 _sbrk_r(struct W11Reent *ptr, int a); /* _sbrk_r */
unsigned long func_002EAC90(unsigned long a, unsigned long b); /* __udivdi3 */
void malloc_extend_top(W11Reent *ptr, u32 nb); /* malloc_extend_top */

int _malloc_trim_r(W11Reent *ptr, u32 pad)
{
    long top_size;
    long extra;
    char *current_brk;
    char *new_brk;
    unsigned long pagesz = 4096;

    func_002EF190(ptr);
    top_size = V7_TOP->size & ~3;
    extra = func_002EAC30(func_002EAC90((unsigned long)(top_size - pad + pagesz - 1 - 16), pagesz) - 1, pagesz);
    if (extra < (long)pagesz) {
        func_002EF198(ptr);
        return 0;
    }
    current_brk = (void *)_sbrk_r(ptr, 0);
    if (current_brk != (char *)V7_TOP + top_size) {
        func_002EF198(ptr);
        return 0;
    }
    new_brk = (void *)_sbrk_r(ptr, -extra);
    if (new_brk == (char *)(-1)) {
        current_brk = (void *)_sbrk_r(ptr, 0);
        top_size = current_brk - (char *)V7_TOP;
        if (top_size >= 16) {
            g_MallocCurrentMallinfo.arena = current_brk - g_MallocSbrkBase;
            V7_TOP->size = top_size | 1;
        }
        func_002EF198(ptr);
        return 0;
    } else {
        V7_TOP->size = (top_size - extra) | 1;
        g_MallocCurrentMallinfo.arena -= extra;
        func_002EF198(ptr);
        return 1;
    }
}

/* fseek; the gotos are those of the BSD source */
int fseek(W11File *fp, long offset, int whence)
{
    W11Reent *data;
    W11SeekFn seekfn;
    long target, curoff;
    u32 n;
    V7Stat st;
    int havepos;

    V7_CHECK_INIT(fp);
    data = fp->_data;
    if (fp->_flags & 0x100 && fp->_flags & 8) {
        fflush(fp);
    }
    if ((seekfn = fp->_seek) == 0) {
        data->_errno = 29;
        return -1;
    }
    switch (whence) {
    case 1:
        fflush(fp);
        if (fp->_flags & 0x1000) {
            curoff = fp->_offset;
        } else {
            curoff = seekfn(fp->_cookie, 0, 1);
            if (curoff == -1L) {
                return -1;
            }
        }
        if (fp->_flags & 4) {
            curoff -= fp->_r;
            if (fp->_ub_base != 0) {
                curoff -= fp->_ur;
            }
        } else if (fp->_flags & 8 && fp->_p != 0) {
            curoff += fp->_p - fp->_bf_base;
        }
        offset += curoff;
        whence = 0;
        havepos = 1;
        break;
    case 0:
    case 2:
        havepos = 0;
        break;
    default:
        data->_errno = 22;
        return -1;
    }
    if (fp->_bf_base == 0) {
        func_002EE288(fp);
    }
    if (fp->_flags & (8 | 0x10 | 2 | 0x800)) {
        goto dumb; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if ((fp->_flags & 0x400) == 0) {
        if (seekfn != func_002F01F0 || fp->_file < 0 || _fstat_r(data, fp->_file, &st) || (st.st_mode & 0xF000) != 0x8000) {
            fp->_flags |= 0x800;
            goto dumb; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        fp->_blksize = 1024;
        fp->_flags |= 0x400;
    }
    if (whence == 0) {
        target = offset;
    } else {
        if (_fstat_r(data, fp->_file, &st)) {
            goto dumb; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        target = st.st_size + offset;
    }
    if (!havepos) {
        if (fp->_flags & 0x1000) {
            curoff = fp->_offset;
        } else {
            curoff = seekfn(fp->_cookie, 0L, 1);
            if (curoff == -1) {
                goto dumb; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        curoff -= fp->_r;
        if (fp->_ub_base != 0) {
            curoff -= fp->_ur;
        }
    }
    if (fp->_ub_base != 0) {
        curoff += fp->_r;
        n = fp->_up - fp->_bf_base;
        curoff -= n;
        n += fp->_ur;
    } else {
        n = fp->_p - fp->_bf_base;
        curoff -= n;
        n += fp->_r;
    }
    if ((fp->_flags & 0x2000) == 0 && target >= curoff && target < curoff + n) {
        int o = target - curoff;

        fp->_p = fp->_bf_base + o;
        fp->_r = n - o;
        if (fp->_ub_base != 0) {
            if (fp->_ub_base != fp->_ubuf) {
                _free_r(fp->_data, fp->_ub_base);
            }
            fp->_ub_base = 0;
        }
        fp->_flags &= ~0x20;
        return 0;
    }
    curoff = target & ~(fp->_blksize - 1);
    if (seekfn(fp->_cookie, curoff, 0) == -1) {
        goto dumb; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    fp->_r = 0;
    if (fp->_ub_base != 0) {
        if (fp->_ub_base != fp->_ubuf) {
            _free_r(fp->_data, fp->_ub_base);
        }
        fp->_ub_base = 0;
    }
    fp->_flags &= ~0x20;
    n = target - curoff;
    if (n) {
        if (func_002EFDC8(fp) || fp->_r < n) {
            goto dumb; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        fp->_p += n;
        fp->_r -= n;
    }
    return 0;

dumb:
    if (fflush(fp) || seekfn(fp->_cookie, offset, whence) == -1) {
        return -1;
    }
    if (fp->_ub_base != 0) {
        if (fp->_ub_base != fp->_ubuf) {
            _free_r(fp->_data, fp->_ub_base);
        }
        fp->_ub_base = 0;
    }
    fp->_p = fp->_bf_base;
    fp->_r = 0;
    fp->_flags &= ~0x20;
    return 0;
}

/* Module: newlib libc (reent, stdio, strtod/strtol, rand) */

int _fstat_r(W11Reent *ptr, int fd, V7Stat *st)
{
    int r;

    g_LibcErrno = 0;
    r = fstat(fd, st);
    if (r == -1) {
        if (g_LibcErrno != 0) {
            ptr->_errno = g_LibcErrno;
        }
    }
    return r;
}

int _fwalk(W11Reent *ptr, int (*function)(W11File *))
{
    W11File *fp;
    int n;
    int ret = 0;
    struct W11Glue *g;

    for (g = &ptr->__sglue; g != 0; g = g->_next) {
        for (fp = g->_iobs, n = g->_niobs; --n >= 0; fp++) {
            if (fp->_flags != 0) {
                ret |= (*function)(fp);
            }
        }
    }
    return ret;
}

char *_findenv(const char *name, int *offset)
{
    return _findenv_r(g_LibcImpurePtr, name, offset);
}

char *getenv(const char *name)
{
    int offset;

    return _findenv_r(g_LibcImpurePtr, name, &offset);
}

char *_findenv_r(W11Reent *reent_ptr, const char *name, int *offset)
{
    int len;
    char **p;
    const char *c;

    func_002F5CB8(reent_ptr);
    if (!g_LibcEnviron) {
        return 0;
    }
    c = name;
    len = 0;
    while (*c && *c != '=') {
        c++;
        len++;
    }
    for (p = g_LibcEnviron; *p; ++p) {
        if (!func_002F0A58(*p, name, len)) {
            if (*(c = *p + len) == '=') {
                *offset = p - g_LibcEnviron;
                func_002F5CC0(reent_ptr);
                return (char *)(++c);
            }
        }
    }
    func_002F5CC0(reent_ptr);
    return 0;
}

char *_getenv_r(W11Reent *r, const char *name)
{
    int offset;

    return _findenv_r(r, name, &offset);
}

void func_002EE288(W11File *fp)
{
    u32 size, couldbetty;
    void *p;
    V7Stat st;

    if (fp->_flags & 2) {
        fp->_bf_base = fp->_p = fp->_nbuf;
        fp->_bf_size = 1;
        return;
    }
    if (fp->_file < 0 || _fstat_r(fp->_data, fp->_file, &st) < 0) {
        couldbetty = 0;
        size = 0x400;
        fp->_flags |= 0x800;
    } else {
        couldbetty = (st.st_mode & 0xF000) == 0x2000;
        size = 0x400;
        if ((st.st_mode & 0xF000) == 0x8000 && fp->_seek == func_002F01F0) {
            fp->_flags |= 0x400;
            fp->_blksize = 1024;
        } else {
            fp->_flags |= 0x800;
        }
    }
    if ((p = _malloc_r(fp->_data, size)) == 0) {
        fp->_flags |= 2;
        fp->_bf_base = fp->_p = fp->_nbuf;
        fp->_bf_size = 1;
    } else {
        fp->_data->__cleanup = _cleanup_r;
        fp->_flags |= 0x80;
        fp->_bf_base = fp->_p = p;
        fp->_bf_size = size;
        if (couldbetty && isatty(fp->_file)) {
            fp->_flags |= 1;
        }
    }
}

extern unsigned long g_MallocMaxSbrkedMem;
extern unsigned long g_MallocMaxTotalMem;

void malloc_extend_top(W11Reent *ptr, u32 nb)
{
    char *brk;
    u32 front_misalign;
    u32 correction;
    char *new_brk;
    u32 top_size;
    V7MChunk *old_top = V7_TOP;
    u32 old_top_size = old_top->size & ~3;
    char *old_end = (char *)old_top + old_top_size;
    unsigned long pagesz = 4096;
    int sbrk_size = (int)((unsigned long)nb + g_MallocTopPad + 16);

    if (g_MallocSbrkBase != (char *)-1) {
        sbrk_size = (int)(((unsigned long)(u32)sbrk_size + (pagesz - 1)) & ~(pagesz - 1));
    }

    brk = (void *)_sbrk_r(ptr, sbrk_size);
    if (brk == (char *)-1 || (brk < old_end && old_top != V7_BIN_AT(0))) {
        return;
    }

    g_MallocCurrentMallinfo.arena += sbrk_size;
    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        V7_TOP->size = top_size | 1;
    } else {
        if (g_MallocSbrkBase == (char *)-1) {
            g_MallocSbrkBase = brk;
        } else {
            g_MallocCurrentMallinfo.arena += brk - old_end;
        }
        front_misalign = ((u32)(brk + 8)) & 15;
        if (front_misalign > 0) {
            correction = 16 - front_misalign;
            brk += correction;
        } else {
            correction = 0;
        }
        correction += (u32)(pagesz - (((u32)(brk + sbrk_size)) & (pagesz - 1)));
        new_brk = (void *)_sbrk_r(ptr, correction);
        if (new_brk == (char *)-1) {
            return;
        }
        g_MallocCurrentMallinfo.arena += correction;
        V7_TOP = (V7MChunk *)brk;
        top_size = (new_brk - brk) + correction;
        V7_TOP->size = top_size | 1;
        if (old_top != V7_BIN_AT(0)) {
            if (old_top_size < 16) {
                V7_TOP->size = 1;
                return;
            }
            old_top_size = (old_top_size - 12) & ~15;
            old_top->size = (old_top->size & 1) | old_top_size;
            ((V7MChunk *)((char *)old_top + old_top_size))->size = 5;
            ((V7MChunk *)((char *)old_top + old_top_size))->fd = (V7MChunk *)5;
            if (old_top_size >= 16) {
                _free_r(ptr, (char *)old_top + 8);
            }
        }
    }
    if ((unsigned long)g_MallocCurrentMallinfo.arena > g_MallocMaxSbrkedMem) {
        g_MallocMaxSbrkedMem = g_MallocCurrentMallinfo.arena;
    }
    if ((unsigned long)g_MallocCurrentMallinfo.arena > g_MallocMaxTotalMem) {
        g_MallocMaxTotalMem = g_MallocCurrentMallinfo.arena;
    }
}

#define V7_LONG_SUB_SIZE_T(x, y) ((x) < (y) ? -(long)((y) - (x)) : (long)((x) - (y)))
#define V7_BIN_INDEX(sz) \
    (((((unsigned long)(sz)) >> 9) == 0) ? (((unsigned long)(sz)) >> 3) \
    : ((((unsigned long)(sz)) >> 9) <= 4) ? 56 + (((unsigned long)(sz)) >> 6) \
    : ((((unsigned long)(sz)) >> 9) <= 20) ? 91 + (((unsigned long)(sz)) >> 9) \
    : ((((unsigned long)(sz)) >> 9) <= 84) ? 110 + (((unsigned long)(sz)) >> 12) \
    : ((((unsigned long)(sz)) >> 9) <= 340) ? 119 + (((unsigned long)(sz)) >> 15) \
    : ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18) \
    : 126)

void *_malloc_r(W11Reent *ptr, int bytes)
{
    V7MChunk *victim;
    u32 victim_size;
    int idx;
    V7MChunk *bin;
    V7MChunk *remainder;
    long remainder_size;
    int remainder_index;
    unsigned long block;
    int startidx;
    V7MChunk *fwd;
    V7MChunk *bck;
    V7MChunk *q;
    u32 nb;

    nb = ((u32)bytes + 4 + 15) < (16 + 15) ? 16 : (((u32)bytes + 4 + 15) & ~15);
    func_002EF190(ptr);

    if (nb < 504) {
        idx = (unsigned long)nb >> 3;
        q = V7_BIN_AT(idx);
        victim = q->bk;
        if (victim != q) {
            victim_size = victim->size & ~3;
            V7_UNLINK(victim, bck, fwd);
            ((V7MChunk *)((char *)victim + victim_size))->size |= 1;
            func_002EF198(ptr);
            return (char *)victim + 8;
        }
        idx += 2;
    } else {
        idx = V7_BIN_INDEX(nb);
        bin = V7_BIN_AT(idx);
        for (victim = bin->bk; victim != bin; victim = victim->bk) {
            victim_size = victim->size & ~3;
            remainder_size = V7_LONG_SUB_SIZE_T(victim_size, nb);
            if (remainder_size >= 16) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                V7_UNLINK(victim, bck, fwd);
                ((V7MChunk *)((char *)victim + victim_size))->size |= 1;
                func_002EF198(ptr);
                return (char *)victim + 8;
            }
        }
        ++idx;
    }

    if ((victim = V7_LAST_REMAINDER->fd) != V7_LAST_REMAINDER) {
        victim_size = victim->size & ~3;
        remainder_size = V7_LONG_SUB_SIZE_T(victim_size, nb);
        if (remainder_size >= 16) {
            remainder = (V7MChunk *)((char *)victim + nb);
            victim->size = nb | 1;
            V7_LAST_REMAINDER->fd = V7_LAST_REMAINDER->bk = remainder;
            remainder->fd = remainder->bk = V7_LAST_REMAINDER;
            remainder->size = remainder_size | 1;
            ((V7MChunk *)((char *)remainder + remainder_size))->prev_size = remainder_size;
            func_002EF198(ptr);
            return (char *)victim + 8;
        }
        V7_LAST_REMAINDER->fd = V7_LAST_REMAINDER->bk = V7_LAST_REMAINDER;
        if (remainder_size >= 0) {
            ((V7MChunk *)((char *)victim + victim_size))->size |= 1;
            func_002EF198(ptr);
            return (char *)victim + 8;
        }
        if (victim_size < 512) {
            remainder_index = (unsigned long)victim_size >> 3;
            V7_MARK_BINBLOCK(remainder_index);
            bck = V7_BIN_AT(remainder_index);
            fwd = bck->fd;
            victim->bk = bck;
            victim->fd = fwd;
            fwd->bk = bck->fd = victim;
        } else {
            remainder_index = V7_BIN_INDEX(victim_size);
            bck = V7_BIN_AT(remainder_index);
            fwd = bck->fd;
            if (fwd == bck) {
                V7_MARK_BINBLOCK(remainder_index);
            } else {
                while (fwd != bck && victim_size < (fwd->size & ~3)) {
                    fwd = fwd->fd;
                }
                bck = fwd->bk;
            }
            victim->bk = bck;
            victim->fd = fwd;
            fwd->bk = bck->fd = victim;
        }
    }

    if ((block = ((unsigned long)1 << (idx / 4))) <= V7_BINBLOCKS) {
        if ((block & V7_BINBLOCKS) == 0) {
            idx = (idx & ~3) + 4;
            block <<= 1;
            while ((block & V7_BINBLOCKS) == 0) {
                idx += 4;
                block <<= 1;
            }
        }
        for (;;) {
            q = bin = V7_BIN_AT(idx);
            startidx = idx;
            do {
                for (victim = bin->bk; victim != bin; victim = victim->bk) {
                    victim_size = victim->size & ~3;
                    remainder_size = V7_LONG_SUB_SIZE_T(victim_size, nb);
                    if (remainder_size >= 16) {
                        V7_UNLINK(victim, bck, fwd);
                        remainder = (V7MChunk *)((char *)victim + nb);
                        victim->size = nb | 1;
                        V7_LAST_REMAINDER->fd = V7_LAST_REMAINDER->bk = remainder;
                        remainder->fd = remainder->bk = V7_LAST_REMAINDER;
                        remainder->size = remainder_size | 1;
                        ((V7MChunk *)((char *)remainder + remainder_size))->prev_size = remainder_size;
                        func_002EF198(ptr);
                        return (char *)victim + 8;
                    } else if (remainder_size >= 0) {
                        ((V7MChunk *)((char *)victim + victim_size))->size |= 1;
                        V7_UNLINK(victim, bck, fwd);
                        func_002EF198(ptr);
                        return (char *)victim + 8;
                    }
                }
                bin = (V7MChunk *)((char *)bin + 2 * sizeof(V7MChunk *));
                if (idx < 63) {
                    bin = (V7MChunk *)((char *)bin + 2 * sizeof(V7MChunk *));
                    ++idx;
                }
                ++idx;
            } while ((idx & 3) != 0);

            do {
                if ((startidx & 3) == 0) {
                    V7_BINBLOCKS &= ~block;
                    break;
                }
                --startidx;
                q = (V7MChunk *)((char *)q - 2 * sizeof(V7MChunk *));
            } while (q->fd == q);

            if ((block <<= 1) <= V7_BINBLOCKS && block != 0) {
                while ((block & V7_BINBLOCKS) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else {
                break;
            }
        }
    }

    remainder_size = V7_LONG_SUB_SIZE_T(V7_TOP->size & ~3, nb);
    if ((V7_TOP->size & ~3) < nb || remainder_size < 16) {
        malloc_extend_top(ptr, nb);
        remainder_size = V7_LONG_SUB_SIZE_T(V7_TOP->size & ~3, nb);
        if ((V7_TOP->size & ~3) < nb || remainder_size < 16) {
            func_002EF198(ptr);
            return 0;
        }
    }

    victim = V7_TOP;
    victim->size = nb | 1;
    V7_TOP = (V7MChunk *)((char *)victim + nb);
    V7_TOP->size = remainder_size | 1;
    func_002EF198(ptr);
    return (char *)victim + 8;
}
