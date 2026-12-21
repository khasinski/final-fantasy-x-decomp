/* PAL 0x01B024F8. Seven-state target effect, including per-target direction tests and instance creation. */
#include "p6_character_group.h"
#include "ovl_resident.h"

typedef float Vector[4];
typedef struct {
    P6TaskObj task;
    u32 state;
    u8 pad1C[0x0C];
    int frame, timer;
    int pending[8];
} Effect;
typedef struct {
    P6TaskObj *node;
    Effect *effect;
} Task_09246_24f8;
#define TARGET_OFFSET ((int)&((P6ChrGroup *)0)->slots)

extern int D_01B005C8, D_01B005CC, D_01B005D0;
extern u8 D_01B006F0[], D_01B00720[], D_01B00750[], D_01B00780[];
extern u8 D_01B009A8[], D_01B009C8[], D_01B009E8[], D_01B01050[];
extern P6ChrGroup D_01B00A20, D_01B00A20_2;
extern P6RotNode30 D_01B00F60, D_01B00F90, D_01B00FC0[];
extern P6Node30 D_01B010F0, D_01B01120[], D_01B01180[], D_01B01210[];
extern P6Obj150 D_01B012A0[2], D_01B013F0, D_01B01540, D_01B01690[];
extern P6PartObj D_01B01A80, D_01B01B80[];
extern u8 D_01B0CB50[];
extern void *D_01B0CB7C;

extern float func_002DCEA0(Vector, Vector);
extern void func_01B03178(void *);
extern void func_01B041E8(void *);
extern void func_01B042C8(void *);
extern void func_01B045A0(void *);
extern void func_01B046B8(void *);
extern void func_01B046F0(void *);
extern void func_01B04728(void *);
extern void func_01B074C8(void *);
extern void func_01B07998(void *);
extern void func_01B08650(void *);
extern void func_01B09F08(void *);
extern void func_01B09F40(void *);
extern void func_01B0A7B0(void *);
extern void func_01B048D0(void *);
extern void func_01B047C8(void *);
extern void func_01B0B808(void *);

typedef union {
    struct { P6ChrGroup *pool; P6Node *parent; int source, mode; u8 flags; u8 pad[3]; } init;
    struct { void *node; P6Node *parent; int actor; u8 flags; u8 pad[3]; } bind;
    struct { void *node; void *arg; } pair;
    struct { void *node; P6Node *parent; void *resource; P6Node30 *position; int id, mode; } setup;
    struct { void *node; int value; } control;
    P6LinkArg link;
    P6PartArg part;
    struct { P5Chr *target; P6IVec *angles; float *origin; } aim;
} MsgBuf;

typedef struct {
    Vector direction;   /* 0x00 */
    Vector reference;   /* 0x10 */
    MsgBuf u;           /* 0x20 */
    u8 pad38[8];        /* 0x38 */
    void *m48d0;        /* 0x40 */
    void *m47c8;        /* 0x44 */
    void *mb808;        /* 0x48 */
    int any_pending;    /* 0x4C (76) */
    int pendingOffset;        /* 0x50 (80) */
    int *pend_ptr;      /* 0x54 (84) */
    float *ref_ptr;     /* 0x58 (88) */
} Frame;

/* DEBT(FAKE): This C reconstruction reproduces split overlay addresses,
 * stack-relative message setup and the original LO-to-v0 transfer by hand. */
void func_01B024F8(Task_09246_24f8 *task)
{
    register u32 r2 __asm__("$2");
    register u32 r3 __asm__("$3");
    register u32 r4 __asm__("$4");
    register u32 r5 __asm__("$5");
    register u32 r16 __asm__("$16");
    register u32 r17 __asm__("$17");
    register u32 r18 __asm__("$18") = 0x01B00000;
    u32 r19;
    register int *s5 __asm__("$21");
    Frame stk;
    Effect *effect = task->effect;

retry:
    switch (effect->state) {
    case 0: {
        MsgBuf *s0;
        u8 *s1;
        P6Node30 *s2;
        void *a0;

        {
            r2 = (u32)&D_01B005CC;
            r19 = 0x01B00000;
            __asm__ volatile("" : "+r"(r19));
            s0 = &stk.u;
            r19 = r19 + 0x9A8;
            r5 = *(int *)r2;
            r3 = 1;
            *(&s0->init.parent) = (P6Node *)r19;
            __asm__("");
            r2 = r18 + 0xA20;
            r17 = 0x01B00000;
            __asm__ volatile("" : "+r"(r17));
            stk.u.init.pool = (P6ChrGroup *)r2;
            s1 = (u8 *)(r17 + 0x1050);
            __asm__("" :  : "r"(s1));
            a0 = s0;
            stk.u.init.source = (int)r5;
            stk.u.init.flags = (u8)r3;
            stk.u.init.mode = 0;
            func_01B03178(a0);
        }

        s0->bind.parent = (P6Node *)r19;
        stk.u.bind.actor = D_01B005D0;
        stk.u.bind.node = s1;
        stk.u.bind.flags = 0;
        func_01B04728(s0);

        s2 = &D_01B010F0;
        s0->pair.arg = (P6Node *)r19;
        stk.u.pair.node = s2;
        func_01B074C8(s0);

        stk.u.pair.node = s1;
        s0->pair.arg = &s2->v;
        func_01B045A0(s0);

        {
            int id = D_01B005C8;
            float f0 = 1.0f;
            void *a0;
            __asm__("");
            r17 = 0x01B00000;
            __asm__ volatile("" : "+r"(r17));
            s2->v.w = f0;
            s0->setup.parent = (P6Node *)r19;
            s0->setup.resource = D_01B00780;
            __asm__("");
            s1 = (u8 *)(r17 + 0x9E8);
            s0->setup.position = s2;
            a0 = s0;
            __asm__ volatile("" : "+r"(a0));
            stk.u.setup.id = id;
            stk.u.setup.node = s1;
            stk.u.setup.mode = 0;
            func_01B09F40(a0);
        }

        stk.u.control.node = s1;
        stk.u.control.value = 0;
        func_01B09F08(s0);
        effect->state = 10;
        break;
    }
    case 10: {
        void *v0 = D_01B01050;
        MsgBuf *a1 = &stk.u;
        int v1 = 0xC2;
        void *a0;
        stk.u.control.node = v0;
        a0 = a1;
        a1->control.value = v1;
        func_01B042C8(a0);
        effect->timer = 0;
        effect->state++;
        break;
    }
    case 11: {
        if (effect->timer < 26)
            break;
        {
            P6Node30 *s0;
            P6Node30 *s1;
            P6RotNode30 *s2;
            P6Node *s3;
            P6Obj150 *s4;
            MsgBuf *s7;
            /* DEBT(REG): Keep s8 in $30 across adjacent calculations. */
            register int s8 __asm__("$30");
            float f20;
            {
                register u32 s4_h __asm__("$20");
                u32 s1_h;
                u8 *c1050;
                s2 = &D_01B00F90;
                r2 = 0x01B00000;
                s7 = &stk.u;
                __asm__ volatile("" : "+r"(r2) : "r"(s7));
                s3 = (P6Node *)(r2 + 0x9A8);
                stk.u.pair.node = s2;
                s4_h = 0x01B00000;
                s1_h = 0x01B00000;
                r16 = 0x01B00000;
                __asm__ volatile("" : "+r"(s4_h), "+r"(s1_h), "+r"(r16));
                s1 = (P6Node30 *)(s1_h + 0x1120);
                s4 = (P6Obj150 *)(s4_h + 0x1540);
                c1050 = (u8 *)(r16 + 0x1050);
                __asm__ volatile("" : "+r"(s1));
                s7->pair.arg = s3;
                func_01B07998(s7);
                f20 = 1.0f;
                stk.u.pair.node = c1050;
                s7->pair.arg = &s2->v;
                func_01B046B8(s7);
                s0 = &s1[1];
            }
            {
                void *v1_p = &D_01B013F0;
                void *v0_p;
                void *v1_p2;
                r4 = 0x01B00000;
                r2 = 0x01B00000;
                __asm__ volatile("" : "+r"(r4), "+r"(r2));
                stk.u.link.obj = v1_p;
                r5 = r4 + 0x720;
                v0_p = (void *)(r2 + 0x780);
                v1_p2 = (void *)&s1[-1];
                s7->link.parent = v0_p;
                r4 = (u32)s7;
                s7->link.n0 = v1_p2;
                s8 = 0;
                s7->link.n1 = s2;
                s7->link.n2 = (void *)r5;
                s7->link.ringParent = s3;
                func_01B08650((void *)r4);
            }
            {
                stk.u.pair.node = &s1[0];
                s7->pair.arg = s3;
                func_01B074C8(s7);
            }
            {
                r4 = (u32)s7;
                s1[0].v.y = 10.0f;
                s1[0].v.z = -32.0f;
                s1[0].v.x = 0.0f;
                s1[0].v.w = f20;
                stk.u.pair.node = s0;
                s7->pair.arg = s3;
                func_01B074C8((void *)r4);
            }
            {
                float f1 = -1.0f;
                u32 v1_h = 0x01B00000;
                float f0 = 2.2f;
                void *v1_p;
                u32 v0_h;
                void *v0_p;
                __asm__ volatile("" : "+r"(v1_h));
                v1_p = (void *)(v1_h + 0x13F0);
                stk.u.link.obj = s4;
                v0_h = 0x01B00000;
                __asm__ volatile("" : "+r"(v0_h) : "f"(f0));
                s0->v.y = f20;
                __asm__("");
                v0_p = (void *)(v0_h + 0x750);
                s0->v.z = f1;
                r4 = (u32)s7;
                __asm__("" :  : "m"(s0->v.z));
                s0->v.w = f0;
                s7->link.ringParent = s3;
                s7->link.parent = v1_p;
                stk.u.link.n0 = &s1[0];
                s7->link.n1 = v0_p;
                stk.u.link.n2 = s0;
                s0->v.x = f20;
                func_01B08650((void *)r4);
            }
            {
                void *a2 = D_01B0CB7C;
                r4 = (u32)&D_01B01A80;
                stk.u.part.obj = (void *)r4;
                s4->order = 1;
                r3 = (u32)D_01B009C8;
                s7->part.parent = (void *)r3;
                r5 = (u32)D_01B0CB50;
                stk.u.part.transform = s4;
                stk.u.part.res = a2;
                s7->part.heap = (void *)r5;
                stk.u.part.idx = 0;
                func_01B0A7B0(s7);
            }
            {
                u32 r60_h;
                P6Obj150 *d12a0;
                P6Node *s2_9a8;
                r3 = (u32)&D_01B00A20;
                __asm__("" :  : "r"(r3));
                if (((P6ChrGroup *)r3)->count > 0) {
                    int off;
                    s5 = effect->pending;
                    r60_h = 0x01B00000;
                    r17 = 0x01B00000;
                    r19 = 0x01B00000;
                    do {
                        u32 a0_ph;
                        off = s8 << 2;
                        r4 = 1;
                        r2 = (u32)((u8 *)s5 + off);
                        s8++;
                        __asm__ volatile("" : "+r"(r2), "+r"(r60_h), "+r"(r17), "+r"(r19));
                        *(int *)r2 = (int)r4;
                        a0_ph = 0x01B00000;
                        __asm__ volatile("" : "+r"(a0_ph));
                        r4 = a0_ph + 0xA20;
                        __asm__("" : "+r"(r4));
                        r3 = (u32)((P6ChrGroup *)r4)->count;
                        if (!(s8 < (int)r3))
                            break;
                    } while (1);
                    r16 = r60_h + 0xF60;
                } else {
                    r16 = 0x01B00000;
                    r17 = 0x01B00000;
                    r19 = 0x01B00000;
                    __asm__("" : "+r"(r16));
                    r16 = r16 + 0xF60;
                }
                r2 = 0x01B00000;
                __asm__ volatile("" : "+r"(r2));
                s2_9a8 = (P6Node *)(r2 + 0x9A8);
                stk.u.pair.node = (P6RotNode30 *)r16;
                r4 = (u32)s7;
                s7->pair.arg = s2_9a8;
                func_01B07998((void *)r4);
                {
                    void *a1_p;
                    void *v0_p;
                    d12a0 = (P6Obj150 *)(r17 + 0x12A0);
                    r4 = 0x01B00000;
                    stk.u.link.obj = d12a0;
                    __asm__ volatile("" : "+r"(d12a0), "+r"(r4));
                    a1_p = (void *)(r4 + 0x720);
                    r3 = r19 + 0x6F0;
                    v0_p = (void *)&d12a0[1];
                    s7->link.ringParent = s2_9a8;
                    r4 = (u32)s7;
                    __asm__ volatile("" : "+r"(r4));
                    s7->link.parent = v0_p;
                    s7->link.n0 = (void *)r3;
                    s7->link.n1 = (P6RotNode30 *)r16;
                    __asm__("");
                    s7->link.n2 = a1_p;
                    ((P6RotNode30 *)r16)->v.y = 0;
                    ((P6RotNode30 *)r16)->v.z = 0;
                    ((P6RotNode30 *)r16)->v.x = 0;
                    func_01B08650((void *)r4);
                    d12a0[0].order = 1;
                }
            }
        }
        effect->timer = 0;
        effect->state++;
        break;
    }
    case 12:
        effect->timer = 3;
        effect->state = 13;
        effect->frame = 0;
        /* fall through */
    case 13: {
        int i = 0;
        P6ChrGroup *v0_p = &D_01B00A20_2;
        int cnt;
        __asm__("" :  : "r"(v0_p));
        cnt = v0_p->count;
        stk.any_pending = 0;
        if (cnt > 0) {
            float *ref_v1 = stk.reference;
            /* DEBT(REG): Preserve the pending array base across calls. */
            /* DEBT(REG): Keep targetStride in $23 across adjacent calculations. */
            register int targetStride __asm__("$23");
            register u8 *sp_reg __asm__("$29");
            u8 *poolBytes = (u8 *)&D_01B00A20;
            u8 *rotationBytes = (u8 *)D_01B00FC0;
            u8 *transformBytes = (u8 *)D_01B01690;
            s5 = effect->pending;
            stk.ref_ptr = ref_v1;
            do {
                float *s2;
                int *pptr;
                u8 *tptr;
                {
                    targetStride = sizeof(P6ChrSlot);
                    tptr = poolBytes + i * targetStride;
                    stk.u.pair.arg = stk.direction;
                    r4 = (u32)(sp_reg + (int)&((Frame *)0)->u);
                    __asm__("" :  : "r"(r4));
                }
                s2 = (float *)&D_01B010F0.v;
                __asm__ volatile("" : "+r"(s2));
                r3 = (u32)(i << 2);
                pptr = (int *)((u8 *)s5 + r3);
                stk.pendingOffset = (int)r3;
                __asm__("");
                stk.pend_ptr = pptr;
                stk.u.pair.node = (P5Chr *)(tptr + TARGET_OFFSET);
                func_01B045A0((void *)r4);

                {
                    float *a0_d = stk.direction;
                    float *a1_d = stk.direction;
                    __asm__ volatile("" : "+r"(a0_d), "+r"(a1_d));
                    func_002DD038(a0_d, a1_d, s2);
                }
                func_002DCEC8(stk.direction, stk.direction);
                {
                    u32 a1_h = 0x01B00000;
                    float *a1_m;
                    __asm__("" : "+r"(a1_h), "+r"(sp_reg));
                    a1_m = (float *)(a1_h + 0x1340);
                    __asm__("" :  : "r"(a1_m));
                    func_002DCEC8(stk.ref_ptr, a1_m);
                }
                {
                    int pv0;
                    r4 = (u32)stk.pend_ptr;
                    pv0 = *(int *)r4;
                    if (pv0 != 0) {
                        float *a1_r = stk.ref_ptr;
                        float dot;
                        float lim;
                        dot = func_002DCEA0(stk.direction, a1_r);
                        lim = -0.9f;
                        if (dot <= lim) {
                            MsgBuf *s0;
                            int rotationStride;
                            P6Node *s3;
                            P6RotNode30 *s4;
                            P6Node30 *s2_pos;
                            P6Node30 *s1_scl;
                            float f20;
                            {
                                void *rv0;
                                u32 s3_h;
                                rotationStride = sizeof(P6RotNode30);
                                s3_h = 0x01B00000;
                                s0 = (MsgBuf *)(sp_reg + (int)&((Frame *)0)->u);
                                rv0 = rotationBytes + i * rotationStride;
                                __asm__ volatile("" : "+r"(s3_h) : "r"(s0));
                                s3 = (P6Node *)(s3_h + 0x9A8);
                                __asm__("");
                                s0->pair.arg = s3;
                                r4 = (u32)s0;
                                f20 = 1.0f;
                                __asm__("" : "+f"(f20), "+r"(targetStride), "+r"(rotationStride) : "m"(s0->pair.arg));
                                stk.u.pair.node = rv0;
                                func_01B07998((void *)r4);
                            }
                            {
                                P5Chr *tv0;
                                P6RotNode30 *rv1;
                                s0->aim.origin = s2;
                                tv0 = (P5Chr *)(poolBytes + i * targetStride + TARGET_OFFSET);
                                rv1 = (P6RotNode30 *)(rotationBytes + i * rotationStride);
                                r4 = (u32)s0;
                                stk.u.aim.target = tv0;
                                stk.u.aim.angles = &rv1->v;
                                func_01B046F0((void *)r4);
                                __asm__("" : "+r"(targetStride), "+r"(rotationStride));
                            }
                            {
                                u32 v0_h2;
                                u32 v0_r;
                                u32 v1_h2;
                                u32 v1_s;
                                r17 = (u32)(i * rotationStride);
                                v0_h2 = 0x01B00000;
                                __asm__ volatile("" : "+r"(v0_h2));
                                v0_r = v0_h2 + 0xFC0;
                                v1_h2 = 0x01B00000;
                                __asm__ volatile("" : "+r"(v1_h2));
                                r3 = v1_h2 + 0x1180;
                                s0->pair.arg = s3;
                                r4 = (u32)s0;
                                __asm__("" :  : "r"(r4));
                                s4 = (P6RotNode30 *)(r17 + v0_r);
                                s2_pos = (P6Node30 *)(r17 + r3);
                                r2 = (u32)s4->v.y;
                                v1_s = (u32)D_01B01210;
                                stk.u.pair.node = s2_pos;
                                __asm__ volatile("" : "+r"(v1_s));
                                r2 -= 0x2000;
                                s1_scl = (P6Node30 *)(r17 + v1_s);
                                s4->v.y = (int)r2;
                                func_01B074C8((void *)r4);
                            }
                            {
                                P5Chr *tv1;
                                r4 = (u32)s0;
                                tv1 = (P5Chr *)(poolBytes + i * targetStride + TARGET_OFFSET);
                                stk.u.pair.arg = &s2_pos->v;
                                stk.u.pair.node = tv1;
                                func_01B045A0((void *)r4);
                            }
                            {
                                float f1 = s2_pos->v.y;
                                float f0 = 0.1f;
                                r4 = (u32)s0;
                                s2_pos->v.w = f20;
                                f1 = f1 - f0;
                                stk.u.pair.node = s1_scl;
                                s0->pair.arg = s3;
                                s2_pos->v.y = f1;
                                func_01B074C8((void *)r4);
                            }
                            {
                                float f0 = 0.7f;
                                void *xf;
                                s1_scl->v.z = f20;
                                s1_scl->v.w = f0;
                                xf = transformBytes + i * sizeof(P6Obj150);
                                s0->link.ringParent = s3;
                                r4 = (u32)s0;
                                r2 = (u32)D_01B00780;
                                stk.u.link.obj = xf;
                                s0->link.parent = (void *)r2;
                                stk.u.link.n0 = s2_pos;
                                stk.u.link.n1 = s4;
                                stk.u.link.n2 = s1_scl;
                                s1_scl->v.y = f20;
                                s1_scl->v.x = f20;
                                func_01B08650((void *)r4);
                                __asm__("" : "+r"(i));
                            }
                            {
                                register void *xf __asm__("lo") = transformBytes + i * sizeof(P6Obj150);
                                void *v1_b;
                                void *a2_p;
                                register int a3_1 __asm__("$7");
                                void *t0_p;
                                int v0_1;
                                r4 = (u32)D_01B01B80;
                                v1_b = (void *)(r4 + (i * sizeof(P6PartObj)));
                                __asm__("" : "+r"(v1_b));
                                r5 = (u32)D_01B009C8;
                                __asm__("" : "+r"(r5) : "r"(v1_b));
                                a2_p = D_01B0CB50;
                                a3_1 = 1;
                                stk.u.part.transform = (void *)r2;
                                __asm__ volatile("" : "+r"(a2_p));
                                t0_p = D_01B0CB7C;
                                __asm__("" :  : "r"(a3_1), "l"(xf), "r"(r4));
                                r4 = (u32)*(P6Obj150 *volatile *)&stk.u.part.transform; /* DEBT(FAKE): volatile stack read steers load order */
                                v0_1 = 1;
                                ((P6Obj150 *)r4)->order = v0_1;
                                stk.u.part.obj = v1_b;
                                s0->part.parent = (void *)r5;
                                stk.u.part.res = t0_p;
                                s0->part.heap = a2_p;
                                s0->part.idx = a3_1;
                                func_01B0A7B0(s0);
                            }
                            {
                                r3 = (u32)(poolBytes + i * targetStride);
                                func_001C5E90(D_01B005D0, ((P5Chr *)(r3 + TARGET_OFFSET))->id, 0);
                            }
                            {
                                r3 = (u32)stk.pend_ptr;
                                *(int *)r3 = 0;
                            }
                        }
                    }
                }
                {
                    int *pv0;
                    u32 a0_h;
                    int pcnt;
                    int pval;
                    int ap;
                    int cond;
                    r4 = (u32)stk.pendingOffset;
                    i++;
                    __asm__("" :  : "r"(targetStride));
                    pv0 = (int *)((u8 *)s5 + r4);
                    a0_h = 0x01B00000;
                    __asm__ volatile("" : "+r"(a0_h));
                    r4 = a0_h + 0xA20;
                    __asm__ volatile("" : "+r"(r4));
                    pcnt = ((P6ChrGroup *)r4)->count;
                    pval = *pv0;
                    ap = stk.any_pending;
                    cond = (i < pcnt);
                    __asm__("");
                    ap |= pval;
                    stk.any_pending = ap;
                    if (!cond)
                        break;
                }
            } while (1);
        }
        {
            P6RotNode30 *rot;
            r3 = (u32)stk.any_pending;
            r4 = 0x01B00000;
            if ((int)r3 == 0)
                effect->state++;
            __asm__("" : "+r"(r4));
            rot = (P6RotNode30 *)(r4 + 0xF60);
            rot->v.y -= 0x1000;
        }
        break;
    }
    case 14:
        stk.u.control.node = D_01B01050;
        func_01B041E8(&stk.u);
        if (stk.u.control.value) {
            effect->state = 10000;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 10000:
        stk.m48d0 = D_01B01050;
        func_01B048D0(&stk.m48d0);
        stk.m47c8 = D_01B01050;
        func_01B047C8(&stk.m47c8);
        stk.mb808 = task->node;
        func_01B0B808(&stk.mb808);
        break;
    }
    effect->timer++;
}
