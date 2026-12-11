#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x2C];
    float f2C;
} ObjBA30Ref;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int timer;
    int f20;
    float f24;
    float f28;
    int f2C;
    int f30;
    u8 pad34[0xC];
    float f40[4];
    u8 f50[0x20];
    float f70[4];
    u8 f80[0x2C];
    float fAC;
    u8 padB0[0x20];
    float fD0[4];
    u8 fE0[0x24];
    float f104;
    u8 pad108[0x8];
    u8 f110[0x20];
    int f130;
    u8 pad134[0xC];
    u8 f140[0x20];
    int f160;
    int f164;
    u8 pad168[0x8];
    u8 f170[0xA0];
    float f210[4][4];
    u8 pad250[0x64];
    ObjBA30Ref *f2B4;
    u8 pad2B8[0x8];
    u8 f2C0[0x150];
    float f410;
    u8 pad414[0xC];
    u8 f420[0xE8];
    int f508;
    u8 pad50C[0x14];
    u8 f520[0x30];
    u8 f550[0x18];
    int f568;
} ObjBA30;

typedef struct {
    void *p00;
    ObjBA30 *obj;
} MsgBA30;

typedef struct {
    int src;
    float scale;
    float f08;
    float f0C;
    float f10;
    float f14;
    int f18;
} RingMsgBA30;

typedef struct {
    void *drawable;
    void *model;
    void *transform;
    void *anim;
    void *table;
    int count;
} ModelMsgBA30;



typedef union {
    void *p;
    float f;
    int i;
} SlotBA30;

extern float func_001ACED8(void);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCEC8(void *dst, void *src);
extern float func_002DCEA0(void *a, void *b);
extern void func_002DCFF8(void *dst, void *a, void *b, float t);
extern void func_002DD038(void *dst, void *a, void *b);
extern void func_002DD068(void *dst, void *src, float scale);

extern void func_01B1B880(void *trail, void *source);
extern void func_01B224C0(void *);
extern void func_01B20B60(void *);
extern void func_01B209E8(void *);
extern void func_01B26DB8(void *);
extern void func_01B26CC0(void *);
extern void func_01B27F20(void *);
extern void func_01B27E78(void *);
extern void func_01B2BC98(void *);
extern void func_01B1EC60(void *);
extern void func_01B28DB8(void *);
extern void func_01B28D10(void *);
extern void func_01B27968(void *);
extern void func_01B278C0(void *);
extern void func_01B26338(void *);
extern void func_01B26240(void *);
extern void func_01B20900(void *);
extern void func_01B20738(void *);
extern void func_01B2CCF0(void *);
extern void func_01B2CCC8(void *);

extern u8 D_01B00B28[];
extern void *D_01B2E0D4;
extern u8 D_01B2E0A8[];

static inline float vec_length(float *v)
{
    float len;

    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tvmul.xyz $vf31, $vf31, $vf31\n\tvaddy.x $vf31, $vf31, $vf31y\n\t"
                     "vaddz.x $vf31, $vf31, $vf31z\n\tvsqrt Q, $vf31x\n\tvwaitq\n\tvaddq.x $vf31, $vf0, Q\n\t"
                     "qmfc2 $2, $vf31\n\tmtc1 $2, %0"
                     : "=f"(len) : "r"(v) : "$2", "memory");
    return len;
}

static inline void ba30_01b20b60(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B20B60(m);
}

static inline void ba30_01b209e8(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B209E8(m);
}

static inline void ba30_01b26db8(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B26DB8(m);
}

static inline void ba30_01b26cc0(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B26CC0(m);
}

static inline void ba30_01b27f20(void *p)
{
    /* DEBT(ORDER): the slot store follows the barrier so the fD0 clears come first and
       the store lands in the jal delay slot. */
    void *slot;
    void **arg = &slot;

    __asm__ volatile("" : : : "memory");
    slot = p;
    func_01B27F20(arg);
}

static inline void ba30_01b27e78(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B27E78(m);
}

static inline void ba30_01b28db8(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B28DB8(m);
}

static inline void ba30_01b28d10(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B28D10(m);
}

static inline void ba30_01b27968(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B27968(m);
}

static inline void ba30_01b278c0(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B278C0(m);
}

static inline void ba30_01b26338(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B26338(m);
}

static inline void ba30_01b26240(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B26240(m);
}

static inline void ba30_01b20900(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B20900(m);
}

static inline void ba30_01b20738(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B20738(m);
}

static inline void ba30_01b2ccf0(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B2CCF0(m);
}

static inline void ba30_01b2ccc8(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B2CCC8(m);
}

static inline void ba30_follow(int target, float *pos)
{
    void *m[2];

    m[0] = (void *)target;
    m[1] = pos;
    func_01B224C0(m);
}

static inline void ba30_start_model(void *drawable_in, void *transform_in)
{
    ModelMsgBA30 m;
    /* DEBT(REG): every message operand is pinned to the register the original uses
       (link v0, drawable v1, model a1, table a2, transform a3, count t0, anim t1). */
    register void *drawable __asm__("$3") = drawable_in;
    register void *model __asm__("$5") = D_01B00B28;
    register void *anim __asm__("$9") = D_01B2E0D4;
    register ModelMsgBA30 *link __asm__("$2") = &m;
    register void *transform __asm__("$7") = transform_in;
    register void *table __asm__("$6") = D_01B2E0A8;
    register int count __asm__("$8") = 5;

    m.drawable = drawable;
    link->model = model;
    m.transform = transform;
    m.anim = anim;
    {
        /* The argument copy is taken before the last two stores, so move a0,v0 precedes them. */
        ModelMsgBA30 *arg = link;

        link->table = table;
        link->count = count;
        func_01B2BC98(arg);
    }
}

static inline void ba30_spawn_ring(int src, float scale)
{
    RingMsgBA30 m;
    RingMsgBA30 *link = &m;

    m.scale = scale;
    m.f08 = scale * 3.0f;
    m.f10 = scale * 7.0f;
    m.f0C = scale * 3.0f;
    m.src = src;
    link->f14 = 20.0f;
    m.f18 = 0;
    func_01B1EC60(link);
}

void func_01B1BA30(MsgBA30 *a0)
{
    ObjBA30 *s4 = a0->obj;
    float vec[4];
    float dir[4];
    float len;
    /* DEBT(ORDER): 0.99 is held in a variable set before the loop; it reproduces the
       original scheduling of the BC98 message setup. */
    float jitter_base;

    jitter_base = 0.99f;
    /* DEBT(FAKE): an empty clobber of $7 and $8 gives the pinned transform and count registers a second
       set, so the first scheduling pass no longer treats their model-message loads as register births and
       hoists them; li t0,5 then follows the table address as in retail. */
    __asm__ volatile("" : : : "$7", "$8");
loop:
    switch (s4->state) {
    case 0:
        s4->state++;
    case 1:
        if (s4->f130 <= 0x4000) {
            s4->state = 0x10;
            goto loop;
        }
        break;
    case 0x10:
        s4->f160 = 0;
        s4->f164 = s4->f20 << 13;
        s4->f104 = -0.25f;
        s4->f24 = func_001ACED8() - 0.5f;
        s4->state++;
    case 0x11:
        if (-s4->f24 <= s4->fD0[1]) {
            break;
        }
        s4->state = 0x20;
        goto loop;
    case 0x20:
        ba30_follow(s4->f2C, s4->f40);
        vec[0] = 0.0f;
        vec[1] = -12.0f / s4->f2B4->f2C;
        vec[2] = 0.0f;
        vec[3] = 0.0f;
        func_002DCE08(vec, s4->f210, vec);
        s4->fD0[0] += vec[0];
        s4->fD0[2] += vec[2];
        s4->f24 = vec_length(s4->fD0);
        s4->f28 = 1.0f;
        func_01B1B880(s4->f550, s4->f170);
        s4->state++;
        break;
    case 0x21:
        {
            s4->f24 += 0.7f;
            func_002DD038(vec, s4->f40, s4->f70);
            len = vec_length(vec);
            func_002DCEC8(vec, vec);
            func_002DCEC8(dir, s4->fD0);
            if (func_002DCEA0(vec, dir) < 0.0f || len <= 15.0f) {
                s4->state = 0x50;
                goto loop;
            }
            {
                float t = s4->f28;
                s4->f28 = t * 0.75f;
                s4->f410 = 1.0f - t;
            }
            func_002DCFF8(vec, dir, vec, 0.75f);
            func_002DCEC8(vec, vec);
            func_002DD068(vec, vec, s4->f24);
            s4->fD0[0] = vec[0];
            s4->fD0[1] = vec[1];
            s4->fD0[2] = vec[2];
        }
        break;
    case 0x50:
        {
            u8 *p0 = s4->f520;
            u8 *p1 = s4->fE0;
            u8 *p2 = s4->f140;

            ba30_01b20b60(p0);
            ba30_01b209e8(p0);
            ba30_01b26db8(p1);
            ba30_01b26cc0(p1);
            s4->fD0[0] = s4->fD0[1] = s4->fD0[2] = s4->fD0[3] = 0.0f;
            ba30_01b27f20(p2);
            ba30_01b27e78(p2);
        }
        s4->fAC *= ((func_001ACED8() - jitter_base) * 0.8f + 0.4f) * 1000.0f;
        ba30_start_model(s4->f420, s4->f170);
        len = s4->fAC;
        ba30_spawn_ring(s4->f30, len);
        s4->state++;
        s4->timer = 20;
        break;
    case 0x51:
        if (s4->timer <= 0) {
            s4->f568 = 0x1000;
            s4->state = 0x1000;
            goto loop;
        }
        break;
    case 0x1000:
        if ((s4->f508 & 4) && (s4->f568 & 0x2000)) {
            u8 *p0 = s4->f170;
            u8 *p1 = s4->f110;
            u8 *p2 = s4->f80;
            u8 *p3 = s4->f2C0;
            u8 *p4 = s4->f50;

            ba30_01b28db8(p0);
            ba30_01b28d10(p0);
            ba30_01b27968(p1);
            ba30_01b278c0(p1);
            ba30_01b26338(p2);
            ba30_01b26240(p2);
            ba30_01b20900(p3);
            ba30_01b20738(p3);
            ba30_01b26338(p4);
            ba30_01b26240(p4);
            ba30_01b2ccf0(a0->p00);
            ba30_01b2ccc8(a0->p00);
            s4->state = 0x2000;
        }
        break;
    }

    s4->timer--;
}
