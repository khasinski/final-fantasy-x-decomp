/* tu_369 0x2f8000-0x2fac84: low; libkernl/tty (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#define sceTtyWrite sceTtyWrite_orig
#define func_002F9C00 func_002F9C00_orig
#include "ffx/platform_libc_ext.h"
#undef sceTtyWrite
#undef func_002F9C00
int sceTtyWrite(const char *src, int len);
void func_002F9C00(int c);
#include "ffx/platform_cd.h"
#include "ffx/op_sif_ext.h"

/* Legacy syscall wrappers defined in tty.c. */
void _iWakeupThread(void);
void _iSuspendThread(void);

int func_002F9318(int c)
{
    register int r __asm__("$2"); /* ABI(syscall): EE kernel returns result in $v0 */
    int i, t;

    __asm__ volatile("addiu $3, $0, -0x2F" : :  : "$3");
    __asm__ volatile("syscall 0" : "=r"(r) : "r"(c) : "$3", "memory");
    t = r;
    if (t != c) {
        return ((int (*)(int))_iWakeupThread)(c);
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
    register int r __asm__("$2"); /* ABI(syscall): EE kernel returns result in $v0 */
    int i, t;

    __asm__ volatile("addiu $3, $0, -0x2F" : :  : "$3");
    __asm__ volatile("syscall 0" : "=r"(r) : "r"(c) : "$3", "memory");
    t = r;
    if (t != c) {
        return ((int (*)(int))_iSuspendThread)(c);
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
    return Deci2Call(1, &req);
}

int func_002F9510(int a)
{
    return Deci2Call(2, &a);
}

int func_002F9538(int a, s8 b)
{
    W11Args2 args;

    args.a = a;
    args.b = b;
    return Deci2Call(3, &args);
}

int func_002F9568(int a)
{
    return Deci2Call(4, &a);
}

int func_002F9590(int a, int b, u16 c)
{
    W11Args3 args;

    args.a = a;
    args.b = b;
    args.c = c;
    return Deci2Call(-5, &args);
}

int func_002F95C8(int a, int b, u16 c)
{
    W11Args3 args;

    args.a = a;
    args.b = b;
    args.c = c;
    return Deci2Call(-6, &args);
}

int func_002F9600(int a, s8 b)
{
    W11Args2 args;

    args.a = a;
    args.b = b;
    return Deci2Call(-7, &args);
}

int func_002F9630(int a)
{
    return Deci2Call(-8, &a);
}

int func_002F9658(int a)
{
    return Deci2Call(-9, &a);
}

int func_002F9680(int a)
{
    return Deci2Call(0x10, &a);
}

W11Ring *QueueInit(int size)
{
    W11Ring *q = &D_00791E80;

    q->size = size;
    q->count = 0;
    q->wr = q->data;
    q->rd = q->data;
    return q;
}

void QueuePeekWriteDone(W11Ring *q)
{
    q->count++;
    q->wr++;
    if (q->wr == q->data + q->size) {
        q->wr = q->data;
    }
}

void QueuePeekReadDone(W11Ring *q)
{
    q->count--;
    q->rd++;
    if (q->rd == q->data + q->size) {
        q->rd = q->data;
    }
}

typedef struct TtyState {
    volatile int sid; /* volatile: shared with SIF/TTY IRQ callback sceTtyHandler */
    volatile int tx_rem; /* volatile: updated by SIF/TTY IRQ callback sceTtyHandler */
    volatile int rx_pos; /* volatile: updated by SIF/TTY IRQ callback sceTtyHandler */
    volatile int busy; /* volatile: cleared by SIF/TTY IRQ callback sceTtyHandler */
    u8 *tx_ptr;
    u8 *rx_buf;
    W11Ring *ring;
} TtyState;

extern char D_00578B20[];
extern char D_00578B48[];
extern char D_00578B60[];
extern char D_00578B78[];

int func_002FA4A8(const char *fmt, ...);

void sceTtyHandler(int type, int len, TtyState *st)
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
                QueuePeekWriteDone(st->ring);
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

int sceTtyWrite(const char *src, int len)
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

int sceTtyRead(void *buf, int n)
{
    char *dst = buf;
    int i;

    for (i = 0; i < n; i++) {
        while (1) {
            int cnt = *(volatile int *)&D_00791F90.ring->count; /* volatile: ring count updated by SIF/TTY IRQ callback */
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            if (cnt != 0) {
                break;
            }
        }
        dst[i] = *D_00791F90.ring->rd;
        QueuePeekReadDone(D_00791F90.ring);
        if (dst[i] == '\n' || dst[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}

extern int D_00568DE4;
extern char D_00792240[];


int sceTtyInit(void)
{
    u8 *pkt;

    FlushCache(0);
    D_00791F90.sid = func_002F94C8(0x210, (int)&D_00791F90, (int)sceTtyHandler);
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
    D_00791F90.ring = (W11Ring *)QueueInit(0x100);
    return 1;
}

int func_002F9BC8(int c)
{
    while (*(volatile u32 *)0x1000F130 & 0x8000) { /* volatile: EE SIO_ISR (HW MMIO) */
    }
    *(volatile u8 *)0x1000F180 = c; /* volatile: EE SIO_TXFIFO (HW MMIO) */
    return c;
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
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            case 'l':
                mod = 'l';
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 'h':
                mod = 'h';
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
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

void func_002FA540(void *packet, void *context)
{
    SifCmdSetReg *cmd = packet;
    SifCmdState *state = context;
    state->sreg[cmd->index] = cmd->value;
}

void func_002FA560(void *packet, void *context)
{
    SifCmdAddress *cmd = packet;
    SifCmdState *state = context;
    state->iopbuf = cmd->address;
}

int func_002FA570(int i)
{
    return D_007924C0[i];
}

int func_002FA588(int i, int v)
{
    return D_007924C0[i] = v;
}

SifCmdState *func_002FA5A8(void)
{
    return &D_00792398;
}

/*
 * Adapted from the ICO decompilation (third-party code).
 *
 * func_002FA5B8 (sceSifInitCmd) and the shared command types are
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
extern int D_007922C0[];        /* send buffer */
extern int D_00792340[];        /* acknowledge buffer */
extern SifCmdAddress D_00792380;        /* init packet */
extern SifCmdSlot D_007923C0[]; /* system handler table */
void sceSifSetDChain(void);
int AddDmacHandler(int ch, void *handler, int next);
int func_002F8F40(int ch);
/* DEBT(TYPE): declared here with the SDK routine's return value; other units declare it void. The return value is
 * not used, but the declaration matters: a call that returns a value sets $v0, and the compiler then keeps the next
 * temporary out of $v0. Declared void, $v0 and $v1 come out exchanged after the second call. */
int sceSifSetReg(u32 reg, u32 val);
int func_002FAAB0(void);
int func_002FAA30(u32 command, void *packet, int packetSize, void *source, u32 iopAddress, int dataSize);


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
    D_00792398.sendbuf = (int)D_007922C0 | 0x20000000;
    D_00792398.ackbuf = (int)D_00792340 | 0x20000000;
    D_00792398.iopbuf = 0;
    D_00792398.systbl = D_007923C0;
    D_00792398.nsys = 0x20;
    D_00792398.usrtbl = 0;
    D_00792398.nusr = 0;
    D_00792398.sreg = D_007924C0;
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
    D_007923C0[0].data = &D_00792398;
    D_007923C0[1].fn = func_002FA540;
    D_007923C0[1].data = &D_00792398;
    func_003002C8();
    FlushCache(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) { /* volatile: DMA D_STAT (HW MMIO) */
        *(volatile u32 *)0x1000E010 = 0x20; /* volatile: DMA D_STAT (HW MMIO) */
    }
    if ((*(volatile u32 *)0x1000C000 & 0x100) == 0) { /* volatile: DMA D5_CHCR (SIF0) (HW MMIO) */
        sceSifSetDChain();
    }
    D_00792394 = AddDmacHandler(5, func_002FAAB0, 0);
    func_002F8F40(5);
    D_00792398.iopbuf = sceSifGetReg(0x80000000);
    if (D_00792398.iopbuf != 0) {
        D_00792380.address = (int)D_007922C0;
        func_002FAA30(SIF_CMD_CHANGE_ADDR, &D_00792380, sizeof(D_00792380), 0, 0, 0);
        return;
    }
    while ((sceSifGetReg(4) & 0x20000) == 0) {
    }
    D_00792398.iopbuf = sceSifGetReg(2);
    sceSifSetReg(0x80000000, D_00792398.iopbuf);
    sceSifSetReg(0x80000001, (u32)&D_00792398);
    D_00792380.address = (int)D_007922C0;
    D_00792380.header.opt = 0;
    func_002FAA30(SIF_CMD_INIT, &D_00792380, sizeof(D_00792380), 0, 0, 0);
}

void func_002FA838(void)
{
    func_002F8ED8(5);
    RemoveDmacHandler(5, D_00792394);
    D_00568DEC = 0;
}

SifCmdSlot *func_002FA870(SifCmdSlot *a, int b)
{
    SifCmdSlot *old = D_00792398.usrtbl;

    D_00792398.usrtbl = a;
    D_00792398.nusr = b;
    return old;
}

SifCmdSlot *func_002FA888(SifCmdSlot *a, int b)
{
    SifCmdSlot *old = D_00792398.systbl;

    D_00792398.systbl = a;
    D_00792398.nsys = b;
    return old;
}

void func_002FA8A0(u32 id, SifCmdHandler handler, void *data)
{
    u32 offset = (id & 0x7fffffff) * sizeof(SifCmdSlot);
    SifCmdSlot *entry;

    /* DEBT(CAST): reuse the selector register for the selected table address. */
    if ((s32)id < 0) id = (u32)D_007923A4;
    else id = (u32)D_007923AC;
    offset += id;
    entry = (SifCmdSlot *)offset;
    entry->fn = handler;
    entry->data = data;
}

void func_002FA8D0(u32 id)
{
    u32 offset = (id & 0x7fffffff) * sizeof(SifCmdSlot);
    SifCmdSlot *entry;

    /* DEBT(CAST): reuse the selector register for the selected table address. */
    if ((s32)id < 0) id = (u32)D_007923A4;
    else id = (u32)D_007923AC;
    offset += id;
    entry = (SifCmdSlot *)offset;
    entry->fn = 0;
}

/*
 * Adapted from the ICO decompilation (third-party code; notice below).
 *
 * func_002FA8F8 (_sceSifSendCmd) and the shared command and DMA types
 * are adapted from the ICO decompilation's sce/libkernl/sifcmd.c, sifcmd.h
 * and sifrpc.h, using this project's names and shared types.
 * The notice applies to these parts and to func_002FA5B8 (sceSifInitCmd) and
 * the corresponding types in ffx/sif_command.h, which are adapted from the same source; it does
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
int func_002FA8F8(u32 command, int flags, void *packet, int packetSize, void *source, u32 iopAddress, int dataSize)
{
    SifDmaTransfer dmat[2];
    SifCmdHeader *header;
    int count;

    if (packetSize < 16 || packetSize > 112) {
        return 0;
    }
    header = packet;
    count = 0;
    if (dataSize > 0) {
        header->dsize = dataSize;
        dmat[0].eeAddress = (unsigned int)source;
        dmat[0].iopAddress = (unsigned int)iopAddress;
        dmat[0].size = dataSize;
        header->dest = (void *)iopAddress;
        dmat[0].attributes.mode = SIF_DMA_NORMAL;
        count = 1;
        if (flags & 4) {
            func_002FABD8(source, dataSize);
        }
    } else {
        header->dsize = 0;
        header->dest = 0;
    }
    dmat[count].eeAddress = (unsigned int)packet;
    dmat[count].iopAddress = D_00792398.iopbuf;
    dmat[count].size = packetSize;
    header->cid = command;
    header->psize = packetSize;
    dmat[count].attributes.mode = SIF_DMA_COMMAND;
    count++;
    func_002FABD8(packet, packetSize);
    if (flags & 1) {
        return isceSifSetDma(dmat, count);
    }
    return sceSifSetDma(dmat, count);
}

int func_002FAA30(u32 command, void *packet, int packetSize, void *source, u32 iopAddress, int dataSize)
{
    return func_002FA8F8(command, 0, packet, packetSize, source, iopAddress, dataSize);
}

int func_002FAA70(u32 command, void *packet, int packetSize, void *source, u32 iopAddress, int dataSize)
{
    return func_002FA8F8(command, 1, packet, packetSize, source, iopAddress, dataSize);
}

/* SIF command interrupt handler: copies the received packet out of the receive buffer and dispatches it. */
int func_002FAAB0(void)
{
    u_long128 packet[7];
    SifCmdState *st;
    volatile SifCmdHeader *header; /* volatile: uncached SIF DMA command buffer */
    u_long128 *p;
    SifCmdHandler handler;
    int n; /* packet size, quad count, then the command id */
    int i;

    func_003002C8();
    st = &D_00792398;
    header = (volatile SifCmdHeader *)st->sendbuf; /* volatile: uncached SIF DMA command buffer */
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
    isceSifSetDChain();
    header = (volatile SifCmdHeader *)packet; /* volatile: SIF DMA command packet */
    if ((int)header->cid < 0) {
        n = header->cid & 0x7FFFFFFF;
        if (n < st->nsys) {
            handler = st->systbl[n].fn;
            if (handler != 0) {
                handler(packet, st->systbl[n].data);
            }
        }
    } else {
        n = header->cid;
        if (n < st->nusr) {
            handler = st->usrtbl[n].fn;
            if (handler != 0) {
                handler(packet, st->usrtbl[n].data);
            }
        }
    }
    SYNC();
    EI();
    return 0;
}

INCLUDE_HASM("sdk/libkernl/tty_2F9318", func_002FABD8);
