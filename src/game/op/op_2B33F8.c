/* tu_328 0x2b33f8-0x2b4630: low; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: EE kernel thread/semaphore wrappers (SDK) (see w10.h). */
#define func_002B3EA8 _hdr_func_002B3EA8
#define func_002B3888 _hdr_func_002B3888
#define func_002B3938 _hdr_func_002B3938
#define func_002B39C0 _hdr_func_002B39C0
#define func_002B3A48 _hdr_func_002B3A48
#define func_002B3C88 _hdr_func_002B3C88
#define func_002B40E8 _hdr_func_002B40E8
#include "common.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/g4.h"
#include "ffx/r7.h"
#undef func_002B3888
#undef func_002B3938
#undef func_002B39C0
#undef func_002B3A48
#undef func_002B3C88
#undef func_002B40E8
#undef func_002B3EA8

extern u32 D_00551BD0;
extern double D_00575B48;
extern void *D_003F395C;
double func_002EBC70(double, double);
void op_spline_xyz(float *out, void *spl, int a, int n, float t);

typedef union SplQuad {
    u_long128 q;
    s32 w[4];
} SplQuad; /* DEBT(NAME) */

typedef struct SplVtx {
    s32 rgba[4];
    SplQuad a;
    SplQuad b;
} SplVtx; /* DEBT(NAME) */

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
void op_spline_draw_path3(u8 *spl, int a, int n, void *mtx, u8 *pkt)
{
    float v[4];
    u8 *head = pkt;
    SplVtx *p;
    float ph;
    int c;
    int i;
    register float *pv __asm__("$19"); /* DEBT(REG) */

    *(u64 *)(pkt + 0x10) = (u64)((n + 0x32) | 0x8000) | 0x3003400000000000ULL;
    *(u64 *)(pkt + 0x18) = 0x441;
    p = (SplVtx *)(pkt + 0x20);
    ph = (float)(D_00551BD0 & 0xF);
    ph = ph * 0.0625f / 50.0f;
    c = D_00551BD0 & 0x1F;
    pv = v;
    if (c >= 0x10) {
        c = (0x1F - c) << 3;
    } else {
        c <<= 3;
    }
    for (i = 0;;) {
        {
            double d;
            double e;
            double k;
            float tt;
            d = func_002ED038((float)i++);
            /* DEBT(FAKE): the original loads the literal 0.02 from its constant pool through $at (compare
             * func_002B6768 in op_2B4FF8.c); one instruction per statement */
            __asm__ volatile(".set noat\n\tlui $1, %%hi(D_00575B48)\n\t.set at" : : : "$1");
            __asm__ volatile(".set noat\n\tld %0, %%lo(D_00575B48)($1)\n\t.set at" : "=r"(k));
            e = func_002EBC70(d, k);
            tt = func_002EC440(func_002EBBB0(e, func_002ED038(ph)));
            {
                /* DEBT(REG)/DEBT(ORDER): integer argument registers loaded before the float one */
                int r6 = a;
                register float *r4 __asm__("$4") = pv;
                u8 *r5 = spl;
                int r7 = n;
                op_spline_xyz(r4, r5, r6, r7, tt);
            }
        }
        {
            /* DEBT(REG): constants reloaded on every pass (the original loop is too large for invariant motion) */
            float one = 1.0f;
            pv[3] = one;
        }
        func_002DD900(&p->a, mtx, pv, 0);
        {
            register u_long128 qt __asm__("$2") = p->a.q;
            p->b.q = qt;
        }
        {
            /* DEBT(REG)/DEBT(ORDER): scratch registers and statement order of the original pinned */
            int more;
            s32 c80;
            s32 cc;
            s32 x0;
            s32 y0;
            s32 x1;
            s32 y1;
            __asm__ volatile("" : : : "memory");
            x0 = p->a.w[0];
            c80 = 0x80;
            __asm__ volatile("" : "+r"(x0), "+r"(c80));
            y0 = p->a.w[1];
            cc = c80 - c;
            __asm__ volatile("" : "+r"(y0), "+r"(cc));
            x1 = p->b.w[0];
            x0 -= 8;
            __asm__ volatile("" : "+r"(x1), "+r"(x0));
            y1 = p->b.w[1];
            y0 -= 8;
            __asm__ volatile("" : "+r"(y1), "+r"(y0));
            x1 += 8;
            __asm__ volatile("" : "+r"(x1));
            p->a.w[0] = x0;
            y1 += 8;
            __asm__ volatile("" : "+r"(y1) : : "memory");
            p->b.w[0] = x1;
            p->a.w[1] = y0;
            __asm__ volatile("" : : : "memory");
            p->b.w[1] = y1;
            more = i < 0x32;
            p->rgba[2] = cc;
            __asm__ volatile("" : : : "memory");
            p->rgba[3] = c80;
            p->rgba[0] = cc;
            __asm__ volatile("" : : : "memory");
            p->rgba[1] = cc;
            p++;
            if (!more) {
                break;
            }
        }
    }
    c = D_00551BD0 & 0x1F;
    pv = (float *)spl;
    if (c >= 0x10) {
        c = (0x1F - c) << 3;
    } else {
        c <<= 3;
    }
    if (n > 0) {
        int c80 = 0x80;
        int cc = c80 - c;
        i = n;
        do {
            pv[3] = 1.0f;
            {
                void *r4 = &p->a;
                void *r5 = mtx;
                void *r6 = pv;
                func_002DD900(r4, r5, r6, 0);
            }
            {
                register u_long128 qt __asm__("$2") = p->a.q;
                p->b.q = qt;
            }
            {
                s32 x0;
                s32 y0;
                s32 x1;
                s32 y1;
                __asm__ volatile("" : : : "memory");
                x0 = p->a.w[0];
                pv += 4;
                __asm__ volatile("" : "+r"(x0), "+r"(pv));
                y0 = p->a.w[1];
                i--;
                __asm__ volatile("" : "+r"(y0), "+r"(i));
                x1 = p->b.w[0];
                x0 -= 0x30;
                __asm__ volatile("" : "+r"(x1), "+r"(x0));
                y1 = p->b.w[1];
                y0 -= 0x18;
                __asm__ volatile("" : "+r"(y1), "+r"(y0));
                x1 += 0x30;
                __asm__ volatile("" : "+r"(x1));
                p->a.w[0] = x0;
                y1 += 0x18;
                __asm__ volatile("" : "+r"(y1) : : "memory");
                p->a.w[1] = y0;
                p->b.w[0] = x1;
                p->b.w[1] = y1;
            }
            p->rgba[0] = cc;
            p->rgba[1] = cc;
            p->rgba[2] = cc;
            p->rgba[3] = c80;
            p++;
        } while (i != 0);
    }
    i = (u8 *)p - pkt;
    {
        register int q __asm__("$3") = i / 16;
        i = q - 1;
    }
    MMI_SQ_ZERO(0x0, head);
    *(u32 *)pkt = i + 0x70000000;
    func_002F8660(0);
    ((void (*)(int, int))func_002DA610)(0, 0);
    func_002DBA28(D_003F395C, pkt);
    ((void (*)(int, int))func_002DA610)(0, 0);
}


void func_002B3708(void)
{
    func_002DD610(D_004F4050, 512.0f, 0.8f, 0.87285f, 2048.0f, 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
}

void func_002B3778(void)
{
    if (GIF_CHCR & 0x100) {
        func_002B3778();
    }
}

void func_002B37A0(void) {
}

void func_002B37A8(void) {
}

void func_002B37B0(void) {
}

void func_002B37B8(void) {
}

void func_002B37C0(void)
{
    D_00703F20 = 0x70000000;
    D_00764130 = 0x70004000;
    D_004F3F80 = 0;
    D_004F4110 = 0;
}

void func_002B37F0(void) {
}

typedef struct OpPadState {
    int now;
    int last;
    int pressed;
    int repeat;
    int timer;
} OpPadState;

typedef struct OpHwRegs {
    u8 pad0[8];
    s8 b8;
} OpHwRegs;

extern s8 D_007649A0;
extern OpPadState D_00551CA8[];

void op_pad_set(int pad, int unused_arg, u16 in)
{
    u8 unused_stack[0x20];
    OpHwRegs *hw = (OpHwRegs *)&D_2008250;
    OpPadState *p;

    if (D_007649A0 != 0) {
        p = &D_00551CA8[pad];
        if (hw->b8 == 0) {
            in = 0;
        }
        p->last = p->now;
        if (in != p->now) {
            p->repeat = in;
            p->timer = 12;
        } else if (--p->timer != 0) {
            p->repeat = 0;
        } else {
            p->repeat = in;
            p->timer = 1;
        }
        p->now = in;
        p->pressed = (in ^ p->last) & in;
    }
}

extern s8 _m2c_func_002B3888_D_004F3F80 __asm__("D_004F3F80");
extern s8 _m2c_func_002B3888_D_004F4110 __asm__("D_004F4110");
extern s8 _m2c_func_002B3888_D_00575B50[] __asm__("D_00575B50");
void _m2c_func_002B3888_func_00120108(void *) __asm__("func_00120108");
/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-managed return address. */
s32 func_002B3888(s32 a) {
    register s32 ra __asm__("$31");
    s32 idx = _m2c_func_002B3888_D_004F3F80;
    s32 v6;
    s32 v7;
    if (idx < 0x1F) {
        v6 = (&D_00703F20)[idx];
        v7 = v6 + a;
        if (v7 <= (s32)(&D_00764130)[_m2c_func_002B3888_D_004F4110]) {
            idx++;
            _m2c_func_002B3888_D_004F3F80 = idx;
            (&D_00703F20)[idx] = v7;
            return v6;
        }
    }
    *(s32 *)0x70003FE0 = a;
    __asm__ volatile("");
    *(volatile s32 *)0x70003FF0 = ra;
    __asm__ volatile("");
    _m2c_func_002B3888_func_00120108(_m2c_func_002B3888_D_00575B50);
    func_002EA328(1);
}

extern s8 _m2c_func_002B3938_D_004F4110 __asm__("D_004F4110");
extern s8 _m2c_func_002B3938_D_00575B68[] __asm__("D_00575B68");
void _m2c_func_002B3938_func_00120108(void *) __asm__("func_00120108");
s32 func_002B3938(s32 arg0) {
    s32 idx = _m2c_func_002B3938_D_004F4110;
    s32 v6;
    s32 v4;
    if (idx < 0x1F) {
        v6 = (&D_00764130)[idx];
        v4 = v6 - arg0;
        if (v4 >= (s32)(&D_00703F20)[idx]) {
            idx++;
            _m2c_func_002B3938_D_004F4110 = idx;
            (&D_00764130)[idx] = v6;
            return v4;
        }
    }
    _m2c_func_002B3938_func_00120108(_m2c_func_002B3938_D_00575B68);
    *(s32 *)0 = 0;
}

extern s8 _m2c_func_002B39C0_D_004F3F80 __asm__("D_004F3F80");
extern s8 _m2c_func_002B39C0_D_00575B88[] __asm__("D_00575B88");
void _m2c_func_002B39C0_func_00120108(void *) __asm__("func_00120108");
void func_002EA328(int) __attribute__((noreturn));
/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-managed return address. */
void func_002B39C0(s32 n) {
    register s32 ra __asm__("$31");
    s32 idx = _m2c_func_002B39C0_D_004F3F80;
    s32 prev;
    if (idx > 0) {
        prev = idx - 1;
        if ((s32)((&D_00703F20)[idx] - (&D_00703F20)[prev]) == n) {
            _m2c_func_002B39C0_D_004F3F80 = prev;
            return;
        }
    }
    *(s32 *)0x70003FE0 = n;
    __asm__ volatile("" : "=r"(ra));
    *(volatile s32 *)0x70003FF0 = ra;
    __asm__ volatile("");
    _m2c_func_002B39C0_func_00120108(_m2c_func_002B39C0_D_00575B88);
    func_002EA328(1);
}

extern s8 _m2c_func_002B3A48_D_004F4110 __asm__("D_004F4110");
extern s8 _m2c_func_002B3A48_D_00575BA0[] __asm__("D_00575BA0");
void _m2c_func_002B3A48_func_00120108(void *) __asm__("func_00120108");
/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-managed return address. */
void func_002B3A48(s32 n) {
    s32 idx = _m2c_func_002B3A48_D_004F4110;
    s32 prev;
    if (idx > 0) {
        prev = idx - 1;
        if ((s32)((&D_00764130)[prev] - (&D_00764130)[idx]) == n) {
            _m2c_func_002B3A48_D_004F4110 = prev;
            return;
        }
    }
    __asm__ volatile("sw $31, 0x0(%0)\n\tnop" : : "r"(0x70003F00));
    _m2c_func_002B3A48_func_00120108(_m2c_func_002B3A48_D_00575BA0);
    *(s32 *)0 = 0;
}

extern s8 _m2c_func_002B3AC8_D_004F4110 __asm__("D_004F4110");
s32 func_002B3AC8(s32 arg0) {
    if (arg0 + (s32)&D_00703F20 > *(s32 *)((s32)&D_00764130 + ((_m2c_func_002B3AC8_D_004F4110 + 1) << 2))) {
        return -1;
    }
    return 0;
}

extern s8 _m2c_func_002B3B08_D_004F3F80 __asm__("D_004F3F80");
s32 func_002B3B08(s32 arg0) {
    if ((s32)&D_00764130 - arg0 < *(s32 *)((s32)&D_00703F20 + ((_m2c_func_002B3B08_D_004F3F80 + 1) << 2))) {
        return -1;
    }
    return 0;
}

void func_002B3B48(const char *path, void *buffer)
{
    s8 saved;
    saved = D_00764990.mode15;
    D_00764990.mode15 = 1;
    op_file_read(path, buffer);
    D_00764990.mode15 = saved;
}

extern char D_00575BC0[];
extern char D_00575BD8[];

int op_file_read(const char *path, void *buffer)
{
    char msg[0x400];
    int fd;
    int size;

    if (D_00764990.mirror == 0 || D_00764990.mode15 == 0) {
        return 0;
    }
    fd = func_002FC4E0((int)path, 1);
    if (fd < 0) {
        func_00120108(D_00575BC0, path);
        func_002EA328(1);
    }
    size = func_002FC8E8(fd, 0, 2);
    func_002FC8E8(fd, 0, 0);
    func_002F0008(msg, D_00575BD8, path, buffer, size);
    func_00120108(msg);
    if (size != func_002FCB20(fd, buffer, size)) {
        size = 0;
    }
    func_002FC768(fd);
    func_002F8660(0);
    return size;
}
int func_002B3C88(int a)
{
    u8 unused[0x400];
    int fd;
    int size;

    if (D_007649A0 == 0) {
        return 0;
    }
    fd = func_002FC4E0(a, 1);
    if (fd < 0) {
        func_00120108(D_00575BC0, a);
        return 0;
    }
    size = func_002FC8E8(fd, 0, 2);
    func_002FC768(fd);
    return size;
}

enum OpRandomScale { OP_RANDOM_UNIT, OP_RANDOM_FLOAT, OP_RANDOM_INT };

static inline void advanceOpRandom(int signedRange, enum OpRandomScale scale, u32 scaleBits)
{
    register u32 unit __asm__("$3") = signedRange ? 0x40000000 : 0x3f800000; /* DEBT(REG): unit in $3 holds the float bit pattern fed to the VU random-number conversion. */
    register u32 bias __asm__("$4"); /* DEBT(REG): bias in $4 holds the float bit pattern fed to the VU random-number conversion. */
    register u32 step __asm__("$5"); /* DEBT(REG): step in $5 holds the float bit pattern fed to the VU random-number conversion. */
    __asm__ volatile("" : "+r"(unit)); /* DEBT(ORDER): Keep unit live here before the signedRange test. */
    if (signedRange) {
        bias = 0x40400000;
        __asm__ volatile("" : "+r"(bias)); /* DEBT(ORDER): Keep bias live here before the update of step. */
    }
    step = 0x3ff19120;
    __asm__ volatile("" : "+r"(step)); /* DEBT(ORDER): Keep step live here before VU0_OP. */
    VU0_OP("vrnext.xyzw $vf31, R");
    if (scale == OP_RANDOM_INT) {
        if (signedRange) {
            VU0_OP("vitof0.xyzw $vf30, $vf30");
        } else {
            VU0_OP("vitof0.x $vf30, $vf30");
        }
    } else if (scale == OP_RANDOM_FLOAT) {
        VU0_QMTC2_NI(30, scaleBits);
    }
    VU0_QMTC2_NI(29, unit);
    if (signedRange) {
        VU0_QMTC2_NI(28, bias);
    }
    VU0_QMTC2_NI(27, step);
    if (signedRange) {
        VU0_OP("vmul.x $vf31, $vf31, $vf29");
        VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
        VU0_OP("vsub.x $vf31, $vf31, $vf28");
    } else {
        VU0_OP("vsub.x $vf31, $vf31, $vf29");
        VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    }
}

static inline int opRandomInteger(int range, int signedRange)
{
    register s32 input __asm__("$6") = range; /* DEBT(REG): input in $6 holds the integer range transferred to the VU before scaling. */
    register s64 result __asm__("$7"); /* DEBT(REG): result in $7 holds the vector-unit result before narrowing it to a scalar integer. */
    register s32 integer __asm__("$7"); /* DEBT(REG): integer in $7 holds the low word of the random result returned to the caller. */
    __asm__ volatile("" : "+r"(input)); /* DEBT(ORDER): Keep input live here before VU0_QMTC2_NI. */
    VU0_QMTC2_NI(30, input);
    advanceOpRandom(signedRange, OP_RANDOM_INT, 0);
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(result, 30);
    VU0_OP("vrinit R, $vf25w");
    if (signedRange) {
        result = (s32)result;
        __asm__ volatile("" : "+r"(result)); /* DEBT(ORDER): Keep result live here before the return of integer. */
    }
    __asm__ volatile("" : "=r"(integer) : "r"(result)); /* DEBT(FAKE): Expose integer from result without emitting a move. */
    return integer;
}

int func_002B3D10(int range)
{
    return opRandomInteger(range, 1);
}

int func_002B3D68(int range)
{
    return opRandomInteger(range, 0);
}

static inline float scaledOpRandom(float range, int signedRange)
{
    register u32 bits __asm__("$2"); /* DEBT(REG): bits in $2 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    float result;
    MIPS_MFC1(bits, range);
    advanceOpRandom(signedRange, OP_RANDOM_FLOAT, bits);
    VU0_OP("vmul.x $vf31, $vf31, $vf30");
    VU0_QMFC2_NI(bits, 31);
    MIPS_MTC1(result, bits);
    VU0_OP("vrinit R, $vf25w");
    return result;
}

float func_002B3DB0(float range)
{
    return scaledOpRandom(range, 1);
}

float func_002B3DF8(float range)
{
    return scaledOpRandom(range, 0);
}

float func_002B3E38(float range, float minimum);
INCLUDE_ASM("build/ee_asm/game/op/op_2B33F8", func_002B3E38);



/* DEBT(CAST) */
void func_002B3EA8(void *arg0, u16 arg1, u16 arg2, s32 arg3) {
    s32 ffff;
    MMI_SQ_ZERO(0, arg0);
    __asm__("ori %0, $0, 0xffff" : "=r"(ffff));
    (*(s16 *)((u8 *)(arg0) + (0))) = arg1;
    (*(s16 *)((u8 *)(arg0) + (2))) = arg2;
    (*(s16 *)((u8 *)(arg0) + (4))) = arg3;
    (*(s16 *)((u8 *)(arg0) + (6))) = ffff;
}

void func_002B3ED0(ObjH4 *o, int q, u16 r)
{
    int i;

    for (i = 0; i < o->n; i++) {
        op_mfifo_set(o, (const u_long128 *)q, 0, r);
    }
}

typedef struct {
    u16 type, flags, capacity, head, count, parameter;
    u32 reserved;
    u_long128 points[0];
} OpPointFifo;

typedef struct {
    float xyz[3];
    u32 distance;
} OpFifoPoint;

void op_mfifo_set(void *storage, const u_long128 *point, int prepend, u16 parameter)
{
    OpPointFifo *fifo = storage;

    u16 offset;
    register u8 *points __asm__("$10") = (u8 *)fifo->points; /* DEBT(REG): points in $10 holds the base of the point ring. */

    if (!prepend) {
        register unsigned cap __asm__("$3") = ((volatile OpPointFifo *)fifo)->capacity; /* DEBT(REG): cap in $3 holds the ring capacity used to wrap the slot index. */
        register unsigned head __asm__("$4") = ++fifo->head; /* DEBT(REG): head in $4 holds the slot index selecting a point in the circular buffer. */
        u_long128 data;
        u_long128 *output;
        register unsigned newCount __asm__("$4"); /* DEBT(REG): newCount in $4 holds the count updated as a point enters the ring. */
        register unsigned slot __asm__("$4"); /* DEBT(REG): slot in $4 holds the slot index selecting a point in the circular buffer. */
        slot = head % cap;
        data = *point;
        slot *= 16;
        offset = slot;
        output = (u_long128 *)(points + offset);
        newCount = (u16)(fifo->count + 1);
        *output = data;
        if (newCount <= cap)
            fifo->count = newCount;
        if (parameter)
            fifo->parameter = parameter;
    } else {
        unsigned used = fifo->count;
        register unsigned capLimit __asm__("$2") = fifo->capacity; /* DEBT(REG): capLimit in $2 holds the ring capacity used to wrap the slot index. */
        unsigned shortUsed;
        register unsigned head __asm__("$2"); /* DEBT(REG): head in $2 holds the slot index selecting a point in the circular buffer. */
        register unsigned off __asm__("$4"); /* DEBT(REG): off in $4 holds the byte displacement of a point in the ring. */
        u_long128 *output;
        __asm__("" : "+r"(used)); /* DEBT(ORDER): Keep used live here before the update of shortUsed. */
        shortUsed = (u16)used;
        if (shortUsed < capLimit) {
            head = fifo->head;
            if (!shortUsed) { /* Read the architectural zero used for the first prepend. */
                register u32 zero __asm__("$0"); /* DEBT(REG): Read architectural zero when resetting the point offset at the ring head. */
                __asm__("" : "=r"(zero)); /* DEBT(FAKE): Model the implicit value of zero without emitting a definition. */
                off = zero;
                __asm__("" : "+r"(head), "+r"(off)); /* DEBT(ORDER): Keep head, off live here before the store to fifo->head. */
                fifo->head = head + 1;
            } else {
                unsigned cap = ((volatile OpPointFifo *)fifo)->capacity;
                register unsigned slot __asm__("$2"); /* DEBT(REG): slot in $2 holds the slot index selecting a point in the circular buffer. */
                __asm__ volatile("" : "+r"(cap)); /* DEBT(ORDER): Keep cap live here before the update of off. */
                off = (u16)(head - used);
                __asm__("" : "+r"(cap) : "r"(off)); /* DEBT(ORDER): Keep cap, off live here before the update of slot. */
                __asm__("" : "+r"(off)); /* DEBT(ORDER): Keep off live here before the update of slot. */
                slot = off % cap;
                slot *= 16;
                __asm__("" : "+r"(slot)); /* DEBT(ORDER): Keep slot live here before the update of off. */
                off = (u16)slot;
            }
            output = (u_long128 *)(points + off);
            *output = *point;
            {
                register unsigned total __asm__("$4") = used + 1; /* DEBT(REG): total in $4 holds the count updated as a point enters the ring. */
                fifo->count = total;
            }
        }
    }
    if (fifo->flags & 0x8000) {
        u32 index;
        u32 capacity;
        int remaining;
        VU0_OP("vmove.xyzw $vf28, $vf0");
        capacity = fifo->capacity;
        index = fifo->head;
        {
            register unsigned slot __asm__("$3") = index % capacity; /* DEBT(REG): slot in $3 holds the slot index selecting a point in the circular buffer. */
            register unsigned offset __asm__("$9"); /* DEBT(REG): offset in $9 holds the byte displacement of a point in the ring. */
            register OpFifoPoint *latest __asm__("$2"); /* DEBT(REG): latest in $2 holds the point address used to advance or compare adjacent ring entries. */
            int length = fifo->count;
            int more;
            remaining = 1;
            more = remaining < length;
            __asm__("" : "+r"(slot)); /* DEBT(ORDER): Keep slot live here before the update of offset. */
            offset = slot * 16;
            latest = (OpFifoPoint *)(points + offset);
            __asm__("" : "+r"(latest)); /* DEBT(ORDER): Keep latest live here before the store to latest->distance. */
            latest->distance = 0;
            if (more) {
                remaining = length - 1;
                do {
                    register u32 currentSlot __asm__("$2") = index % capacity; /* DEBT(REG): currentSlot in $2 holds the slot index selecting a point in the circular buffer. */
                    register u32 currentOffset __asm__("$9"); /* DEBT(REG): currentOffset in $9 holds the byte displacement of a point in the ring. */
                    u32 previousIndex = (u16)(index - 1);
                    register u32 previousSlot __asm__("$5") = previousIndex % capacity; /* DEBT(REG): previousSlot in $5 holds the slot index selecting a point in the circular buffer. */
                    register u32 previousOffset __asm__("$11"); /* DEBT(REG): previousOffset in $11 holds the byte displacement of a point in the ring. */
                    register OpFifoPoint *current __asm__("$2"); /* DEBT(REG): current in $2 holds the point address used to advance or compare adjacent ring entries. */
                    register OpFifoPoint *previous __asm__("$3"); /* DEBT(REG): previous in $3 holds the point address used to advance or compare adjacent ring entries. */
                    u32 distance;
                    __asm__("" : "+r"(currentSlot)); /* DEBT(ORDER): Keep currentSlot live here before the update of currentOffset. */
                    currentOffset = currentSlot * 16;
                    __asm__("" : "+r"(previousSlot)); /* DEBT(ORDER): Keep previousSlot live here before the update of previousOffset. */
                    previousOffset = previousSlot * 16;
                    MIPS_ADD(current, points, currentOffset);
                    MIPS_ADD(previous, points, previousOffset);
                    VU0_LQC2(31, 0, current);
                    VU0_LQC2(30, 0, previous);
                    VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
                    VU0_OP("vmul.xyz $vf31, $vf31, $vf31");
                    VU0_OP("vaddy.x $vf31, $vf31, $vf31y");
                    VU0_OP("vaddz.x $vf31, $vf31, $vf31z");
                    VU0_OP("vsqrt Q, $vf31x");
                    VU0_OP("vwaitq");
                    VU0_OP("vaddq.x $vf28, $vf28, Q");
                    VU0_QMFC2_NI(distance, 28);
                    previous->distance = distance;
                    index = previousIndex;
                } while (--remaining);
            }
        }
    }
}

extern char D_00575C00[];
extern char D_00575C28[];
void func_002B40E8(int *p, int b, int size)
{
    int n = size / 32;

    func_00120108(D_00575C00, size, b, p);
    for (; n > 0; n--, p += 8) {
        func_00120108(D_00575C28, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]);
    }
}

void func_002B4190(s32 a, s32 b) {
    func_002B40E8(a, b, 0x100);
}

void func_002B4198(s32 a, s32 b) {
    func_002B40E8(a, b, 0x80);
}

void func_002B41A0(s32 a, s32 b) {
    func_002B40E8(a, b, 0x40);
}

void func_002B41A8(s32 a, s32 b) {
    func_002B40E8(a, b, 0x20);
}

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, hand-managed return address, hand-managed stack pointer. */
void func_002B41B0(const char *fmt, ...)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lb $2, 0x14(%0)\n\t"
        "bne $0, $2, 1f\n\t"
        " nop\n\t"
        "nop\n\t"
        "lb $2, 0x10(%0)\n\t"
        "beq $0, $2, 2f\n\t"
        " nop\n\t"
        "nop\n"
        "1:\n\t"
        "addiu $29, $29, -0x10\n\t"
        "sd $31, 0x0($29)\n\t"
        "jal func_20673A0\n\t"
        " nop\n\t"
        "nop\n\t"
        "ld $31, 0x0($29)\n\t"
        "addiu $29, $29, 0x10\n"
        "2:\n\t"
        ".set reorder"
        : : "r"(&D_00764990) : "$2", "memory");
}

void func_002B4220(s32 a) {
    if (D_00764990.primary) {
        func_20662E8(a);
    }
    if (D_00764990.mirror) {
        func_20662E8(a);
    }
}

void func_002B4280(s32 a) {
    if (D_00764990.primary) {
        func_20663D0(a);
    }
    if (D_00764990.mirror) {
        func_20663D0(a);
    }
}

void func_002B42E0(s32 a) {
    if (D_00764990.primary) {
        func_2066450(a);
    }
    if (D_00764990.mirror) {
        func_2066450(a);
    }
}

void func_002B4340(void) {
    if (D_00764990.primary) {
        func_2066460();
    }
    if (D_00764990.mirror) {
        func_2066460();
    }
}

void func_002B4390(s32 a, s32 b) {
    if (D_00764990.primary) {
        func_20675D8(a, b);
    }
    if (D_00764990.mirror) {
        func_20675D8(a, b);
    }
}

void func_002B4400(s32 a) {
    if (D_00764990.primary) {
        func_2067610(a);
    }
    if (D_00764990.mirror) {
        func_2067610(a);
    }
}

void func_002B4460(s32 a) {
    if (D_00764990.primary) {
        func_2067700(a);
    }
    if (D_00764990.mirror) {
        func_2067700(a);
    }
}

void func_002B44C0(s32 a) {
    if (D_00764990.primary) {
        func_2067808(a);
    }
    if (D_00764990.mirror) {
        func_2067808(a);
    }
}

void func_002B4520(s32 a) {
    if (D_00764990.primary) {
        func_20679D8(a);
    }
    if (D_00764990.mirror) {
        func_20679D8(a);
    }
}

void func_002B4580(s8 a) {
    if (D_00764990.primary) {
        func_20675F0(a);
    }
    if (D_00764990.mirror) {
        func_20675F0(a);
    }
}

void func_002B45E0(void)
{
    if (D_00764990.primary) {
        func_2067600();
    }
    if (D_00764990.mirror) {
        func_2067600();
    }
}
