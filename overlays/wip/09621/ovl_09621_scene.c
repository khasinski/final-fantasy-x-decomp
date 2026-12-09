#include "common.h"
#include "vu0.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct {
    u8 pad[0x20];
    u32 state;
    u8 rest[0xcc];
} Child;
typedef struct {
    Vec matrix[4], start, target;
    u32 stage;
    int delay;
    float position, fade, speed, fadeSpeed, baseA, baseB, accel, fadeAccel;
    void *resource;
    u8 beforePosition[0x4f0 - 0x8c];
    Vec positionNow;
    u8 beforeChildren[0xd90 - 0x500];
    Child children[20];
} Scene;
typedef struct {
    void *task;
    Scene *work;
} Task;
typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs;
typedef union {
    PulseArgs pulse;
    void *p[12];
    float f[12];
    int i[12];
    u16 h[24];
    u8 b[48];
    Vec v[3];
} Args;
extern u8 D_01B00BB0[], D_01B00970[], D_01B00910[], D_01B00940[], D_01B00BF0[], D_01B17E88[], D_01B007C8[],
    D_01B00CE0;
extern void *D_01B17EB4, *D_01B0070C;
extern int D_01B007C0;
extern Vec D_01B00900, D_01B00CF0;
extern void func_002DCE08(void *, void *, void *), func_002DD038(void *, void *, void *),
    func_002DD020(void *, void *, void *);
extern void func_002DD068(void *, void *, float), func_002DD0B0(void *, void *),
    func_002DD0C0(void *, void *), func_002DCF48(void *, void *);
extern void *func_00107378(void *, int);
extern void func_00103208(void *), func_001B72F0(int, void *),
    func_01B07730(void *, void *, int, void *, void *);
extern int func_001CE920(int);
extern void func_01B0B260(void *);
extern void func_01B0B3A8(void *);
extern void func_01B0B3B0(void *);
extern void func_01B0B6F0(void *);
extern void func_01B0B758(void *);
extern void func_01B0D840(void *);
extern void func_01B0DE58(void *);
extern void func_01B0DF60(void *);
extern void func_01B10B58(void *);
extern void func_01B11028(void *);
extern void func_01B11078(void *);
extern void func_01B11120(void *);
extern void func_01B116C0(void *);
extern void func_01B12B10(void *);
extern void func_01B12B60(void *);
extern void func_01B12C08(void *);
extern void func_01B15240(void *);
extern void func_01B15278(void *);
extern void func_01B15A78(void *);
extern void func_01B15AE8(void *);
extern void func_01B15B38(void *);
extern void func_01B15C40(void *);
extern void func_01B16B40(void *);
#define P(off) ((u8 *)w + (off))
#define W(off) (*(int *)P(off))
#define F(off) (*(float *)P(off))
#define INIT(off, fn)                                                                                        \
    do {                                                                                                     \
        a.p[0] = P(off);                                                                                     \
        a.p[1] = D_01B00BB0;                                                                                 \
        fn(&a);                                                                                              \
    } while (0)
#define OBJECT(off, b, c, d, e)                                                                              \
    do {                                                                                                     \
        a.p[0] = P(off);                                                                                     \
        a.p[1] = D_01B00BB0;                                                                                 \
        a.p[2] = b;                                                                                          \
        a.p[3] = c;                                                                                          \
        a.p[4] = d;                                                                                          \
        a.p[5] = e;                                                                                          \
        func_01B12B10(&a);                                                                                   \
    } while (0)
#define EFFECT(off, obj, id)                                                                                 \
    do {                                                                                                     \
        a.p[0] = P(off);                                                                                     \
        a.p[1] = D_01B00BF0;                                                                                 \
        a.p[2] = P(obj);                                                                                     \
        a.p[3] = D_01B17EB4;                                                                                 \
        a.p[4] = D_01B17E88;                                                                                 \
        a.i[5] = id;                                                                                         \
        func_01B15AE8(&a);                                                                                   \
    } while (0)
#define RELEASE(n, off, fn)                                                                                  \
    do {                                                                                                     \
        release[n] = P(off);                                                                                 \
        fn(&release[n]);                                                                                     \
    } while (0)
#define GAIN(off, val)                                                                                       \
    do {                                                                                                     \
        F(off) = 1;                                                                                          \
        F(off + 4) = 1;                                                                                      \
        F(off + 8) = 1;                                                                                      \
        F(off + 12) = val;                                                                                   \
    } while (0)
#define UNIT_EFFECT(off)                                                                                     \
    do {                                                                                                     \
        v[0] = v[1] = v[2] = 1;                                                                              \
        v[3] = 0;                                                                                            \
        a.p[0] = P(off);                                                                                     \
        a.p[1] = v;                                                                                          \
        a.h[4] = 10;                                                                                         \
        func_01B15A78(&a);                                                                                   \
    } while (0)
#define PULSE(x, y, z, t, u, last)                                                                           \
    do {                                                                                                     \
        a.pulse.target = *(void **)P(0xd88);                                                                 \
        a.pulse.initialX = x;                                                                                \
        a.pulse.finalX = y;                                                                                  \
        a.pulse.initialY = z;                                                                                \
        a.pulse.finalY = t;                                                                                  \
        a.pulse.initialGain = 1;                                                                             \
        a.pulse.finalGain = u;                                                                               \
        a.pulse.duration = last;                                                                             \
        a.pulse.flags = 0;                                                                                   \
        func_01B0B758(&a);                                                                                   \
    } while (0)
#define VOP(op, out, left, right)                                                                            \
    do {                                                                                                     \
        VU0_LQC2(1, 0, left);                                                                                \
        VU0_LQC2(2, 0, right);                                                                               \
        VU0_LQC2(3, 0, out);                                                                                 \
        VU0_OP(op ".xyz $vf3,$vf1,$vf2");                                                                    \
        VU0_SQC2(3, 0, out);                                                                                 \
    } while (0)
void func_01B07890(Task *task) {
    Vec v;
    Args a;
    void *release[23];
    Scene *w = task->work;
    int i, bits;
again:
    switch (w->stage) {
    case 0:
        w->delay = 67;
        w->stage++;
    case 1:
        if (w->delay > 0)
            break;
        a.p[2] = P(0x350);
        INIT(0x150, func_01B11028);
        W(0x180) = W(0x184) = W(0x188) = 0;
        INIT(0x2f0, func_01B116C0);
        W(0x310) = W(0x2e0);
        W(0x314) = (u32)W(0x2e4) + 0x4000;
        W(0x318) = W(0x2e8);
        a.p[4] = P(0x510);
        a.p[5] = D_01B00BB0;
        a.p[6] = D_01B00970;
        a.p[7] = P(0x150);
        a.p[8] = P(0x2f0);
        a.p[9] = D_01B00910;
        func_01B12B10(&a.p[4]);
        *P(0x65c) = *P(0x49c);
        INIT(0x290, func_01B10B58);
        GAIN(0x2b0, 0.1f);
        OBJECT(0x900, D_01B00970, P(0x150), D_01B00940, P(0x290));
        EFFECT(0xc50, 0x900, 2);
        a.p[0] = P(0xd50);
        a.p[1] = D_01B00BB0;
        a.p[2] = D_01B00970;
        a.p[3] = P(0x150);
        a.p[4] = D_01B0070C;
        a.i[5] = 1;
        func_01B15278(&a);
        a.p[0] = P(0xd50);
        a.p[1] = 0;
        func_01B15240(&a);
        w->delay = 30;
        w->stage++;
        break;
    case 2:
        if (w->delay <= 0) {
            w->stage = 20;
            goto again;
        }
        break;
    case 20:
        INIT(0x1d0, func_01B10B58);
        F(0x1f0) = F(0x1f4) = F(0x1f8) = 0;
        F(0x1fc) = 1;
        INIT(0x200, func_01B10B58);
        GAIN(0x220, 0.5f);
        OBJECT(0x660, P(0x510), P(0x1d0), D_01B00940, P(0x200));
        *P(0x7ac) = *P(0x65c);
        EFFECT(0xa50, 0x660, 1);
        a.p[0] = P(0xb0);
        a.f[1] = 1;
        a.i[2] = 10;
        func_01B0D840(&a);
        w->baseA = F(0x1cc);
        w->baseB = F(0x22c);
        F(0x1cc) = F(0x22c) = w->position = w->speed = w->accel = w->fade = w->fadeSpeed = w->fadeAccel = 0;
        w->stage++;
    case 21:
        w->accel += 0.00001f;
        w->speed += w->accel;
        w->position += w->speed;
        func_002DD038(v, w->target, w->start);
        func_002DD068(v, v, w->position);
        v[3] = 0;
        func_002DD020(w->positionNow, w->start, v);
        func_002DD0B0(D_01B00CF0, w->positionNow);
        w->fadeAccel += 0.00004f;
        w->fadeSpeed += w->fadeAccel;
        w->fade += w->fadeSpeed;
        if (w->fade >= 1) {
            w->fade = 1;
            w->stage++;
        }
        F(0x1cc) = w->baseA * w->fade;
        F(0x22c) = w->baseB * w->fade;
        break;
    case 22:
        w->position += w->speed;
        func_002DD038(v, w->target, w->start);
        func_002DD068(v, v, w->position);
        v[3] = 0;
        func_002DD020(w->positionNow, w->start, v);
        func_002DD0B0(D_01B00CF0, w->positionNow);
        if (w->position >= 1) {
            UNIT_EFFECT(0xa50);
            func_002DD0B0(w->positionNow, w->target);
            w->stage = 50;
            goto again;
        }
        break;
    case 50:
        a.p[0] = P(0x350);
        a.p[1] = w->resource;
        a.f[2] = 0.25f;
        func_01B0B260(&a);
        INIT(0x230, func_01B10B58);
        v[0] = v[1] = v[3] = 0;
        v[2] = -100;
        func_002DCE08(v, P(0x700), v);
        func_002DD020(P(0x250), P(0x170), v);
        INIT(0x260, func_01B10B58);
        GAIN(0x280, 0.1f);
        OBJECT(0x7b0, D_01B00970, P(0x230), P(0x2f0), P(0x260));
        EFFECT(0xb50, 0x7b0, 10);
        PULSE(3, 8, 3, 8, 1, 15);
        w->delay = 30;
        w->stage++;
    case 51:
        if (w->delay < 11) {
            RELEASE(0, 0xa50, func_01B15C40);
            RELEASE(1, 0xa50, func_01B15B38);
            GAIN(0x2b0, 0.1f);
            if (!(W(0xd38) & 4))
                RELEASE(2, 0xc50, func_01B15C40);
            RELEASE(3, 0xc50, func_01B15B38);
            EFFECT(0xc50, 0x900, 11);
            w->stage++;
        }
    case 52:
        W(0x348) = (int)((float)W(0x348) * 0.93f);
        if (W(0x348) >= -32) {
            W(0x348) = 0;
            w->stage++;
        }
        break;
    case 53:
        if (w->delay <= 0) {
            w->stage = 30;
            goto again;
        }
        break;
    case 30:
        w->stage = 31;
        w->delay = 31;
    case 31:
        if (w->delay < 11) {
            UNIT_EFFECT(0xc50);
            w->stage++;
        }
        break;
    case 32:
        if (w->delay <= 0) {
            RELEASE(4, 0xc50, func_01B15C40);
            RELEASE(5, 0xc50, func_01B15B38);
            w->stage = 10;
            goto again;
        }
        break;
    case 10: {
        int count = 0;
        a.p[0] = P(0x350);
        a.p[1] = D_01B00970;
        a.f[2] = 1;
        func_01B0B260(&a);
        a.p[0] = P(0x350);
        a.b[5] = D_01B00CE0;
        func_01B0B3B0(&a);
        func_002DD0B0(P(0x250), P(0x170));
        GAIN(0x280, 0.1f);
        W(0x310) = 0x3000;
        W(0x314) = 0x1000;
        W(0x318) = 0;
        *P(0x8fc) = 1;
        if (!(W(0xc38) & 4))
            RELEASE(6, 0xb50, func_01B15C40);
        RELEASE(7, 0xb50, func_01B15B38);
        EFFECT(0xb50, 0x7b0, 9);
        func_002DD0B0(w->start, w->positionNow);
        func_002DD0B0(a.v[2], D_01B00900);
        a.v[1][0] = a.v[1][1] = a.v[1][2] = 0;
        a.v[1][3] = 1;
        for (i = 0; i < D_01B007C0; i++)
            if (func_001CE920(D_01B007C8[i])) {
                func_001B72F0(D_01B007C8[i], a.v[0]);
                VOP("vsub", a.v[0], a.v[0], a.v[2]);
                VOP("vadd", a.v[1], a.v[1], a.v[0]);
                count++;
            }
        VU0_LQC2(31, 0, a.v[1]);
        VU0_LQC2(29, 0, a.v[0]);
        VU0_QMTC2(30, 1.0f / count);
        VU0_OP("vmulx.xyz $vf29,$vf31,$vf30x");
        VU0_SQC2(29, 0, a.v[0]);
        VOP("vadd", v, a.v[2], a.v[0]);
        v[3] = 1;
        func_002DD038(w->target, v, w->start);
        w->position = 0;
        w->stage++;
        break;
    }
    case 11:
        w->position += 0.1f;
        func_002DD068(v, w->target, w->position);
        func_002DD020(w->positionNow, w->start, v);
        w->positionNow[3] = 1;
        if (w->position >= 0.9f) {
            func_002DD020(w->positionNow, w->start, w->target);
            w->positionNow[3] = 1;
            w->stage = 60;
            goto again;
        }
        break;
    case 60:
        if (!(W(0xc38) & 4))
            RELEASE(8, 0xb50, func_01B15C40);
        RELEASE(9, 0xb50, func_01B15B38);
        func_002DD0C0(w->matrix, func_00107378(*(void **)P(0x108), 0));
        func_002DD068(w->matrix[0], w->matrix[0], 62500);
        func_002DD068(w->matrix[1], w->matrix[1], 62500);
        func_002DD068(w->matrix[2], w->matrix[2], 62500);
        func_002DCF48(w->matrix, w->matrix);
        for (i = 0; i < 20; i++)
            func_01B07730(&w->children[i], P(0xb0), i, w->positionNow, w->matrix);
        PULSE(2, 5, 6, 14, 0, 20);
        w->stage++;
    case 61:
        bits = 20000;
        for (i = 0; i < 20; i++)
            bits &= w->children[i].state;
        if (bits) {
            w->stage = 10000;
            goto again;
        }
        break;
    case 10000:
        RELEASE(10, 0x900, func_01B12C08);
        RELEASE(11, 0x900, func_01B12B60);
        RELEASE(12, 0x660, func_01B12C08);
        RELEASE(13, 0x660, func_01B12B60);
        RELEASE(14, 0x510, func_01B12C08);
        RELEASE(15, 0x510, func_01B12B60);
        RELEASE(16, 0x150, func_01B11120);
        RELEASE(17, 0x150, func_01B11078);
        RELEASE(18, 0x350, func_01B0B6F0);
        RELEASE(19, 0x350, func_01B0B3A8);
        RELEASE(20, 0xb0, func_01B0DF60);
        RELEASE(21, 0xb0, func_01B0DE58);
        func_00103208(*(void **)P(0x108));
        release[22] = task->task;
        func_01B16B40(&release[22]);
        w->stage = 20000;
        break;
    }
    w->delay = (int)((u32)w->delay - 1);
}
