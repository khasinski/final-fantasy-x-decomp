/* tu_369 0x2f8000-0x2fac84: low; libkernl/tty (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w11.h"
#define func_002F98E8 func_002F98E8_orig
#define func_002F9C00 func_002F9C00_orig
#include "ffx/v7.h"
#undef func_002F98E8
#undef func_002F9C00
int func_002F98E8(const char *src, int len);
void func_002F9C00(int c);
#include "ffx/r7.h"
#include "ffx/g4.h"

/* Legacy syscall wrappers defined in tty.c. */
void func_002F8320(void);
void func_002F8360(void);

int func_002F9318(int c)
{
    register int r __asm__("$2");
    int i, t;

    EE_LI_V1(-0x2F);
    EE_SYSCALL(r, c);
    t = r;
    if (t != c) {
        return ((int (*)(int))func_002F8320)(c);
    }
    if ((u32)t >= 0x100 || D_00568DE0 == 0) {
        return -1;
    }
    i = D_00791A38.count & 0x1FF;
    D_00791A38.count = i + 1;
    D_00791A38.ent[i].flag = 0;
    D_00791A38.ent[i].c = t;
    func_002F8410(D_00791A30);
    return t;
}

int func_002F93B0(u32 c)
{
    int i;

    if (c >= 0x80 || D_00568DE0 == 0) {
        return -1;
    }
    i = D_00791A38.count & 0x1FF;
    D_00791A38.count = i + 1;
    D_00791A38.ent[i].flag = 1;
    D_00791A38.ent[i].c = c;
    func_002F8410(D_00791A30);
    return c;
}

int func_002F9430(int c)
{
    register int r __asm__("$2");
    int i, t;

    EE_LI_V1(-0x2F);
    EE_SYSCALL(r, c);
    t = r;
    if (t != c) {
        return ((int (*)(int))func_002F8360)(c);
    }
    if ((u32)t >= 0x100 || D_00568DE0 == 0) {
        return -1;
    }
    i = D_00791A38.count & 0x1FF;
    D_00791A38.count = i + 1;
    D_00791A38.ent[i].flag = 2;
    D_00791A38.ent[i].c = t;
    func_002F8410(D_00791A30);
    return t;
}

int func_002F94C8(u16 a, int b, int c)
{
    G4SifReq req;

    req.w0 = a;
    req.w4 = b;
    req.w8 = c;
    req.wC = (int)D_00791E40 | 0x20000000;
    return func_002F8810(1, &req);
}

int func_002F9510(int a)
{
    return func_002F8810(2, &a);
}

int func_002F9538(int a, s8 b)
{
    W11Args2 args;

    args.a = a;
    args.b = b;
    return func_002F8810(3, &args);
}

int func_002F9568(int a)
{
    return func_002F8810(4, &a);
}

int func_002F9590(int a, int b, u16 c)
{
    W11Args3 args;

    args.a = a;
    args.b = b;
    args.c = c;
    return func_002F8810(-5, &args);
}

int func_002F95C8(int a, int b, u16 c)
{
    W11Args3 args;

    args.a = a;
    args.b = b;
    args.c = c;
    return func_002F8810(-6, &args);
}

int func_002F9600(int a, s8 b)
{
    W11Args2 args;

    args.a = a;
    args.b = b;
    return func_002F8810(-7, &args);
}

int func_002F9630(int a)
{
    return func_002F8810(-8, &a);
}

int func_002F9658(int a)
{
    return func_002F8810(-9, &a);
}

int func_002F9680(int a)
{
    return func_002F8810(0x10, &a);
}

W11Ring *func_002F96A8(int size)
{
    W11Ring *q = &D_00791E80;

    q->size = size;
    q->count = 0;
    q->wr = q->data;
    q->rd = q->data;
    return q;
}

void func_002F96D0(W11Ring *q)
{
    q->count++;
    q->wr++;
    if (q->wr == q->data + q->size) {
        q->wr = q->data;
    }
}

void func_002F9710(W11Ring *q)
{
    q->count--;
    q->rd++;
    if (q->rd == q->data + q->size) {
        q->rd = q->data;
    }
}

typedef struct TtyState {
    volatile int sid;
    volatile int tx_rem;
    volatile int rx_pos;
    volatile int busy;
    u8 *tx_ptr;
    u8 *rx_buf;
    W11Ring *ring;
} TtyState;

extern char D_00578B20[];
extern char D_00578B48[];
extern char D_00578B60[];
extern char D_00578B78[];

int func_002FA4A8(const char *fmt, ...);

void func_002F9750(int type, int len, TtyState *st)
{
    int r;

    switch (type) {
    case 1:
    case 2:
        if (len != 0) {
            if ((u32)(st->rx_pos + len) > 0x140) {
                func_002FA4A8(D_00578B20);
            }
            len = func_002F9590(st->sid, (int)(st->rx_buf + st->rx_pos), (u16)len);
            if (len < 0) {
                func_002FA4A8(D_00578B48);
            }
            st->rx_pos += len;
        } else {
            u8 *buf = st->rx_buf;
            for (len = 12; len < *(u16 *)buf; len++) {
                *st->ring->wr = st->rx_buf[len];
                func_002F96D0(st->ring);
            }
            st->rx_pos = 0;
        }
        break;
    case 3:
        r = func_002F95C8(st->sid, (int)st->tx_ptr, (u16)st->tx_rem);
        if (r < 0) {
            func_002FA4A8(D_00578B60, r);
            st->busy = 0;
        } else {
            st->tx_ptr += r;
            st->tx_rem -= r;
        }
        break;
    case 4:
        if (st->tx_rem != 0) {
            func_002FA4A8(D_00578B78, st->tx_rem);
        }
        st->busy = 0;
        break;
    }
}

extern TtyState D_00791F90;
extern u8 D_00791FC0[];
extern u8 D_00792100[];

int func_002F98E8(const char *src, int len)
{
    TtyState *st = &D_00791F90;
    int out = 0;
    int sent = 0;
    u8 *pkt;
    u8 *dst;

    if (st->busy != 0) {
        return -1;
    }
    func_00300280();
    pkt = (u8 *)((u32)D_00791FC0 | 0x20000000);
    st->busy = 1;
    st->tx_ptr = pkt;
    dst = pkt + 0xC;
    while (len-- != 0) {
        if (*src == '\n') {
            *dst++ = '\r';
            out++;
            if (out >= 0x100) {
                break;
            }
        }
        *dst++ = *src++;
        out++;
        sent++;
        if (out >= 0x100) {
            break;
        }
    }
    D_00791F90.tx_rem = out + 0xC;
    *(u16 *)pkt = D_00791F90.tx_rem;
    if (func_002F9538(D_00791F90.sid, (s8)pkt[7]) < 0) {
        *(int *)&D_00791F90.busy = 0;
        func_003002C8();
        return -1;
    }
    while (D_00791F90.busy != 0) {
        ((void (*)(int))func_002F9568)(D_00791F90.sid);
    }
    func_003002C8();
    return sent;
}

int func_002F9A38(void *buf, int n)
{
    char *dst = buf;
    int i;

    for (i = 0; i < n; i++) {
        while (1) {
            int cnt = *(volatile int *)&D_00791F90.ring->count;
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            if (cnt != 0) {
                break;
            }
        }
        dst[i] = *D_00791F90.ring->rd;
        func_002F9710(D_00791F90.ring);
        if (dst[i] == '\n' || dst[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}

extern int D_00568DE4;
extern char D_00792240[];

extern u8 D_00791FC0[];
extern u8 D_00792100[];

int func_002F9B08(void)
{
    u8 *pkt;

    func_002F8660(0);
    D_00791F90.sid = func_002F94C8(0x210, (int)&D_00791F90, (int)func_002F9750);
    if (D_00791F90.sid < 0) {
        return 0;
    }
    D_00791F90.busy = 0;
    D_00791F90.tx_rem = 0;
    D_00791F90.rx_pos = 0;
    D_00791F90.rx_buf = (u8 *)((u32)D_00792100 | 0x20000000);
    pkt = (u8 *)((u32)D_00791FC0 | 0x20000000);
    D_00791F90.tx_ptr = pkt;
    *(u16 *)(pkt + 4) = 0x210;
    pkt[6] = 'E';
    pkt[7] = 'H';
    *(u16 *)(pkt + 2) = 0;
    *(u32 *)(pkt + 8) = 0;
    D_00791F90.ring = (W11Ring *)func_002F96A8(0x100);
    return 1;
}

int func_002F9BC8(int c)
{
    register u32 p __asm__("$3");
    register int ret __asm__("$2");
    while (*(volatile u32 *)0x1000F130 & 0x8000) {
    }
    p = 0x10000000;
    ret = c;
    __asm__ volatile("" : "+r"(p), "+r"(ret));
    *(u8 *)(p | 0xF180) = c;
    return ret;
}

void func_002F9C00(int c)
{
    if (D_00568DE4 >= 0x7E) {
        D_00568DE4 = 0;
        D_00792240[0x7F] = 0;
        func_002F9680((int)D_00792240);
    }
    if (c == '\n') {
        int i = D_00568DE4;
        D_00568DE4 = 0;
        D_00792240[i] = c;
        D_00792240[i + 1] = 0;
        func_002F9680((int)D_00792240);
    } else {
        D_00792240[D_00568DE4++] = c;
    }
}

void func_002F9CB0(int c)
{
    if (c == '\n') {
        func_002F9BC8('\r');
        func_002F9BC8('\n');
    } else {
        func_002F9BC8(c);
    }
}

/* double to int for the printf code: 2-bit rounding of the shifted mantissa, 9999 when too large */
int func_002F9CE8(unsigned long x)
{
    long e;

    e = (x << 1) >> 53;
    e -= 0x433;
    if (e < -53) {
        return 0;
    }
    if (e >= 13) {
        return 9999;
    }
    x = (x << 12) >> 12;
    x |= 1UL << 52;
    if (e < 0) {
        e = -e;
        x >>= e - 2;
        if ((x & 3) == 3) {
            x = (x >> 2) + 1;
        } else {
            x >>= 2;
        }
    } else {
        x <<= e;
    }
    return x;
}

extern char D_00578B90[];
extern char D_00578B98[];
extern char D_00578BA0[];
unsigned long func_003003B0(double);

void func_002F9D78(double x)
{
    int exp = 0;
    int d;

    if (x < 0.0) {
        x = 0.0 - x;
        ((void (*)(int))D_00568DE8)('-');
    }
    if (x < 0.1) {
        while (x < 0.1) {
            x *= 10.0;
            exp--;
        }
    } else if (x >= 1.0) {
        while (x >= 1.0) {
            x /= 10.0;
            exp++;
        }
    }
    d = func_002F9CE8(func_003003B0(x * 1000000.0));
    func_002FA4A8(D_00578B90, d);
    if (exp >= 0) {
        func_002FA4A8(D_00578B98, exp);
    } else {
        func_002FA4A8(D_00578BA0, exp);
    }
}
long func_002E9C38(long, long);
long func_002EA5C8(long, long);
unsigned long func_002EAC90(unsigned long, unsigned long);
unsigned long func_002EB260(unsigned long, unsigned long);

int func_002F9EE0(const char *fmt, void *ap_arg)
{
    char *ap = (char *)ap_arg;
    char buf[32];
    char *pad;
    char *p;
    int mod;
    int n;
    long v;
    unsigned long uv;

    while (*fmt != '\0') {
        pad = 0;
        mod = 0;
        if (*fmt == '%') {
        again:
            switch (*++fmt) {
            case '0': {
                int c2;
                n = fmt[1] - '0';
                c2 = fmt[2];
                if ((u8)n < 10) {
                    if ((u32)(c2 - '0') < 10) {
                        n = n * 10 + (c2 - '0');
                        if (n > 31) {
                            n = 31;
                        }
                        fmt += 2;
                    } else {
                        fmt += 1;
                    }
                    {
                        char *end = &buf[31];
                        pad = end - n;
                    }
                    while (n > 0) {
                        buf[31 - n] = '0';
                        n--;
                    }
                }
                goto again;
            }
            case 'l':
                mod = 'l';
                goto again;
            case 'h':
                mod = 'h';
                goto again;
            case 'o':
                if (mod == 'l') {
                    ap += 8;
                    uv = *(unsigned long *)(ap - 8);
                } else if (mod == 'h') {
                    ap += 8;
                    uv = *(unsigned short *)(ap - 8);
                } else {
                    ap += 8;
                    uv = *(unsigned int *)(ap - 8);
                }
                p = &buf[31];
                *p = '\0';
                if (uv == 0) {
                    *--p = '0';
                } else {
                    while (uv != 0) {
                        *--p = (uv & 7) + '0';
                        uv >>= 3;
                    }
                }
                if (pad != 0 && pad < p) {
                    p = pad;
                }
                while (*p != '\0') {
                    ((void (*)(int))D_00568DE8)(*p++);
                }
                break;
            case 'x':
                if (mod == 'l') {
                    ap += 8;
                    uv = *(unsigned long *)(ap - 8);
                } else if (mod == 'h') {
                    ap += 8;
                    uv = *(unsigned short *)(ap - 8);
                } else {
                    ap += 8;
                    uv = *(unsigned int *)(ap - 8);
                }
                p = &buf[31];
                *p = '\0';
                if (uv == 0) {
                    *--p = '0';
                } else {
                    while (uv != 0) {
                        unsigned long d = uv & 0xF;
                        if (d < 10) {
                            *--p = d + '0';
                        } else {
                            *--p = d + 0x57;
                        }
                        uv >>= 4;
                    }
                }
                if (pad != 0 && pad < p) {
                    p = pad;
                }
                while (*p != '\0') {
                    ((void (*)(int))D_00568DE8)(*p++);
                }
                break;
            case 'd':
                if (mod == 'l') {
                    ap += 8;
                    v = *(long *)(ap - 8);
                } else if (mod == 'h') {
                    ap += 8;
                    v = *(short *)(ap - 8);
                } else {
                    ap += 8;
                    v = *(int *)(ap - 8);
                }
                p = &buf[31];
                *p = '\0';
                if (v == 0) {
                    *--p = '0';
                } else {
                    if (v < 0) {
                        v = -v;
                        ((void (*)(int))D_00568DE8)('-');
                    }
                    while (v != 0) {
                        *--p = func_002EA5C8(v, 10) + '0';
                        v = func_002E9C38(v, 10);
                    }
                }
                if (pad != 0 && pad < p) {
                    p = pad;
                }
                while (*p != '\0') {
                    ((void (*)(int))D_00568DE8)(*p++);
                }
                break;
            case 'u':
                if (mod == 'l') {
                    ap += 8;
                    uv = *(unsigned long *)(ap - 8);
                } else if (mod == 'h') {
                    ap += 8;
                    uv = *(unsigned short *)(ap - 8);
                } else {
                    ap += 8;
                    uv = *(unsigned int *)(ap - 8);
                }
                p = &buf[31];
                *p = '\0';
                if (uv == 0) {
                    *--p = '0';
                } else {
                    while (uv != 0) {
                        *--p = func_002EB260(uv, 10) + '0';
                        uv = func_002EAC90(uv, 10);
                    }
                }
                if (pad != 0 && pad < p) {
                    p = pad;
                }
                while (*p != '\0') {
                    ((void (*)(int))D_00568DE8)(*p++);
                }
                break;
            case 'e':
            case 'f': {
                float fv;
                ap += 8;
                fv = *(float *)(ap - 8);
                if (fv == 0.0f) {
                    ((void (*)(int))D_00568DE8)('0');
                } else {
                    func_002F9D78((double)fv);
                }
                break;
            }
            case 's': {
                char *sp;
                ap += 8;
                sp = *(char **)(ap - 8);
                if (*sp == '\0') {
                    ((void (*)(int))D_00568DE8)('(');
                    ((void (*)(int))D_00568DE8)('n');
                    ((void (*)(int))D_00568DE8)('u');
                    ((void (*)(int))D_00568DE8)('l');
                    ((void (*)(int))D_00568DE8)('l');
                    ((void (*)(int))D_00568DE8)(')');
                } else {
                    p = sp;
                    do {
                        ((void (*)(int))D_00568DE8)(*p++);
                    } while (*p != '\0');
                }
                break;
            }
            case 'c':
                ap += 8;
                v = *(signed char *)(ap - 8);
                ((void (*)(int))D_00568DE8)((int)v);
                break;
            default:
                break;
            }
        } else {
            ((void (*)(int))D_00568DE8)(*fmt);
        }
        fmt++;
    }
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

int func_002FA4A8(const char *fmt, ...)
{
    void *ap;

    R7_VA_START(ap, fmt, 7);
    return func_002F9EE0(fmt, ap);
}

int func_002FA4E0(const char *fmt, ...)
{
    void *ap;
    void *old;
    int ret;

    R7_VA_START(ap, fmt, 7);
    old = D_00568DE8;
    D_00568DE8 = func_002F9C00;
    ret = func_002F9EE0(fmt, ap);
    D_00568DE8 = old;
    return ret;
}

void func_002FA540(W11SlotSrc *a, W11SlotDst *b)
{
    b->tbl[a->idx] = a->val;
}

void func_002FA560(W11SlotSrc *a, W11SlotDst *b)
{
    b->out = a->idx;
}

int func_002FA570(int i)
{
    return D_007924C0[i];
}

int func_002FA588(int i, int v)
{
    return D_007924C0[i] = v;
}

u32 *func_002FA5A8(void)
{
    return D_00792398;
}

/*
 * Adapted from the ICO decompilation (third-party code).
 *
 * func_002FA5B8 (sceSifInitCmd) and the two view types declared with it are
 * adapted from the ICO decompilation's sce/libkernl/sifcmd.c: renamed to this
 * project's names, using this unit's data declarations, and with the two
 * system handlers registered in this game's order.
 *
 * Source: https://github.com/nathanialf/ico.git, commit 5ebb9a4bd285ff63dac17ad5689a41c1a8663442,
 * LICENSE sha256 5863dd400e983ed3da8f00cca4ed44da13df942968a806a6d7834d2f7ca3547a (MIT License,
 * Copyright (c) 2026 the ico decompilation contributors).
 *
 * The licence notice is retained verbatim further down in this file, at
 * func_002FA8F8, which is adapted from the same source. That notice applies to
 * these parts as well; it does not relicense the rest of this file or the
 * repository.
 */
/* DEBT(TYPE): unit-local views of the SIF command state. q7.h declares the state D_00792398 as u32[]; the handler
 * table, the two buffers and the init packet have no declarations yet. The field types follow the SDK layout and
 * decide the order of the stores: with the table pointers and the handler typed as pointers, their stores do not
 * alias the int stores. */
typedef struct SifCmdSlot {
    void (*fn)();
    void *data;
} SifCmdSlot;

typedef struct SifCmdState {
    int sendbuf;
    int ackbuf;
    int iopbuf;
    SifCmdSlot *systbl;
    int nsys;
    SifCmdSlot *usrtbl;
    int nusr;
    int *sreg;
} SifCmdState;

extern int D_007922C0[];        /* send buffer */
extern int D_00792340[];        /* acknowledge buffer */
extern int D_00792380[];        /* init packet */
extern SifCmdSlot D_007923C0[]; /* system handler table */
void func_002F87C0(void);
int func_002F80F0(int ch, void *handler, int next);
int func_002F8F40(int ch);
/* DEBT(TYPE): declared here with the SDK routine's return value; other units declare it void. The return value is
 * not used, but the declaration matters: a call that returns a value sets $v0, and the compiler then keeps the next
 * temporary out of $v0. Declared void, $v0 and $v1 come out exchanged after the second call. */
int func_002F87E0(u32 reg, u32 val);
int func_002FAAB0(void);
int func_002FAA30(int a, int b, int c, int d, int e, int f);

/* DEBT(TYPE): r7.h declares func_002F87F0 with int; the SDK routine takes and returns unsigned, and the code after
 * the first call depends on that. */
#define CALL_func_002F87F0_U32 ((u32 (*)(u32))func_002F87F0)

void func_002FA5B8(void)
{
    SifCmdSlot *h;
    int i;

    func_00300280();
    if (D_00568DEC != 0) {
        func_003002C8();
        return;
    }
    D_00568DEC = 1;
    ((SifCmdState *)D_00792398)->sendbuf = (int)D_007922C0 | 0x20000000;
    ((SifCmdState *)D_00792398)->ackbuf = (int)D_00792340 | 0x20000000;
    ((SifCmdState *)D_00792398)->iopbuf = 0;
    ((SifCmdState *)D_00792398)->systbl = D_007923C0;
    ((SifCmdState *)D_00792398)->nsys = 0x20;
    ((SifCmdState *)D_00792398)->usrtbl = 0;
    ((SifCmdState *)D_00792398)->nusr = 0;
    ((SifCmdState *)D_00792398)->sreg = D_007924C0;
    /* Both loops count with the one i, which ends at 32. */
    h = D_007923C0;
    for (i = 0; i < 32; i++) {
        h->fn = 0;
        h->data = 0;
        h++;
    }
    for (i = 0; i < 32; i++) {
        D_007924C0[i] = 0;
    }
    D_007923C0[0].fn = func_002FA560;
    D_007923C0[0].data = D_00792398;
    D_007923C0[1].fn = func_002FA540;
    D_007923C0[1].data = D_00792398;
    func_003002C8();
    func_002F8660(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if ((*(volatile u32 *)0x1000C000 & 0x100) == 0) {
        func_002F87C0();
    }
    D_00792394 = func_002F80F0(5, func_002FAAB0, 0);
    func_002F8F40(5);
    ((SifCmdState *)D_00792398)->iopbuf = CALL_func_002F87F0_U32(0x80000000);
    if (((SifCmdState *)D_00792398)->iopbuf != 0) {
        D_00792380[4] = (int)D_007922C0;
        func_002FAA30(0x80000000, (int)D_00792380, 0x14, 0, 0, 0);
        return;
    }
    while ((CALL_func_002F87F0_U32(4) & 0x20000) == 0) {
    }
    ((SifCmdState *)D_00792398)->iopbuf = CALL_func_002F87F0_U32(2);
    func_002F87E0(0x80000000, ((SifCmdState *)D_00792398)->iopbuf);
    func_002F87E0(0x80000001, (u32)D_00792398);
    D_00792380[4] = (int)D_007922C0;
    D_00792380[3] = 0;
    func_002FAA30(0x80000002, (int)D_00792380, 0x14, 0, 0, 0);
}

void func_002FA838(void)
{
    func_002F8ED8(5);
    func_002F8110(5, D_00792394);
    D_00568DEC = 0;
}

u32 func_002FA870(u32 a, u32 b)
{
    u32 old = D_00792398[5];

    D_00792398[5] = a;
    D_00792398[6] = b;
    return old;
}

u32 func_002FA888(u32 a, u32 b)
{
    u32 old = D_00792398[3];

    D_00792398[3] = a;
    D_00792398[4] = b;
    return old;
}

void func_002FA8A0(u32 id, void *handler, void *data)
{
    u32 offset = (u32)id * 8;
    R7Pair *entry;
    /* DEBT(CAST): command selectors and table addresses use the same 32-bit word view. */
    if ((s32)id < 0) id = (u32)D_007923A4;
    else id = (u32)D_007923AC;
    offset += id;
    entry = (R7Pair *)offset;
    entry->w0 = (int)handler;
    entry->w4 = (int)data;
}

void func_002FA8D0(u32 id)
{
    u32 offset = (u32)id * 8;
    R7Pair *entry;
    /* DEBT(CAST): command selectors and table addresses use the same 32-bit word view. */
    if ((s32)id < 0) id = (u32)D_007923A4;
    else id = (u32)D_007923AC;
    offset += id;
    entry = (R7Pair *)offset;
    entry->w0 = 0;
}

/*
 * Adapted from the ICO decompilation (third-party code; notice below).
 *
 * func_002FA8F8 (_sceSifSendCmd) and the three view types declared with it
 * are adapted from the ICO decompilation's sce/libkernl/sifcmd.c, sifcmd.h
 * and sifrpc.h: renamed to this project's names, keeping this unit's all-int
 * prototype.
 * The notice applies to these parts and to func_002FA5B8 (sceSifInitCmd) and
 * its two view types above, which are adapted from the same source; it does
 * not relicense the rest of this file or the repository.
 *
 * Source: https://github.com/nathanialf/ico.git, commit 5ebb9a4bd285ff63dac17ad5689a41c1a8663442,
 * LICENSE sha256 5863dd400e983ed3da8f00cca4ed44da13df942968a806a6d7834d2f7ca3547a
 *
 * MIT License
 *
 * Copyright (c) 2026 the ico decompilation contributors
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
/* DEBT(TYPE): unit-local views of the SIF command header and DMA record. The field types follow the SDK layout: the
 * command id is an enumerated type and the destination a pointer. With int fields these stores alias the DMA record's
 * int stores and the compiler schedules them in a different order. */
typedef enum { SIF_CMD_ID_0 = 0 } SifCmdIdView;

typedef struct SifCmdHdrView {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void *dest;
    SifCmdIdView cid;
    unsigned int opt;
} SifCmdHdrView;

typedef struct SifDmaView {
    unsigned int src;
    unsigned int dest;
    int size;
    union {
        int attr;
    } u;
} SifDmaView;

int func_002F87A0(void *dma, int n);
int func_002F87B0(void *dma, int n);

int func_002FA8F8(int a, int b, int c, int d, int e, int f, int g)
{
    SifDmaView dmat[2];
    SifCmdHdrView *header;
    int count;

    if (d < 16 || d > 112) {
        return 0;
    }
    header = (SifCmdHdrView *)c;
    count = 0;
    if (g > 0) {
        header->dsize = g;
        dmat[0].src = (unsigned int)e;
        dmat[0].dest = (unsigned int)f;
        dmat[0].size = g;
        header->dest = (void *)f;
        dmat[0].u.attr = 0;
        count = 1;
        if (b & 4) {
            func_002FABD8((void *)e, g);
        }
    } else {
        header->dsize = 0;
        header->dest = 0;
    }
    dmat[count].src = (unsigned int)c;
    dmat[count].dest = D_00792398[2];
    dmat[count].size = d;
    header->cid = a;
    header->psize = d;
    dmat[count].u.attr = 0x44;
    count++;
    func_002FABD8((void *)c, d);
    if (b & 1) {
        return func_002F87B0(dmat, count);
    }
    return func_002F87A0(dmat, count);
}

int func_002FAA30(int a, int b, int c, int d, int e, int f)
{
    return func_002FA8F8(a, 0, b, c, d, e, f);
}

int func_002FAA70(int a, int b, int c, int d, int e, int f)
{
    return func_002FA8F8(a, 1, b, c, d, e, f);
}

/* SIF command interrupt handler: copies the received packet out of the receive buffer and dispatches it. */
int func_002FAAB0(void)
{
    u_long128 packet[7];
    SifCmdState *st;
    volatile SifCmdHdrView *header;
    u_long128 *p; /* DEBT(FAKE): one pointer variable is both the packet cursor and the handler address ($a2 in both uses) */
    int n; /* packet size, quad count, then the command id */
    int i;

    func_003002C8();
    st = (SifCmdState *)D_00792398;
    header = (volatile SifCmdHdrView *)st->sendbuf;
    n = header->psize;
    if (n == 0) {
        return 0;
    }
    n = (n + 15) / 16;
    header->psize = 0;
    p = (u_long128 *)header;
    for (i = 0; i < n; i++) {
        packet[i] = *p++;
    }
    func_002F87D0();
    header = (volatile SifCmdHdrView *)packet;
    if ((int)header->cid < 0) {
        n = header->cid & 0x7FFFFFFF;
        if (n < st->nsys) {
            p = (u_long128 *)st->systbl[n].fn;
            if (p != 0) {
                ((void (*)())p)(packet, st->systbl[n].data);
            }
        }
    } else {
        n = header->cid;
        if (n < st->nusr) {
            p = (u_long128 *)st->usrtbl[n].fn;
            if (p != 0) {
                ((void (*)())p)(packet, st->usrtbl[n].data);
            }
        }
    }
    SYNC();
    EI();
    return 0;
}

INCLUDE_HASM("sdk/libkernl/tty_2F9318", func_002FABD8);
