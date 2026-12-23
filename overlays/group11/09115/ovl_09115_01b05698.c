#include "ffx/oef2.h"
#include "script.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"

typedef union {
    void *p;
    s32 i;
    float f;
    u8 b;
} EgoSlot;

extern s32 D_01B00698[3];
extern u8 D_01B00AA8[];
extern u8 D_01B02C00[];
extern u8 D_01B02CA0[];
extern EgoVec D_01B02EE0[2];
extern EgoVec D_01B02F40[2][4];
extern EgoIVec D_01B03220[2];
extern EgoIVec D_01B03250;
extern EgoStdMat D_01B03520[2][4];
extern EgoStdMat D_01B03FA0;
extern EgoNdPart D_01B042F0[2][4];
extern EgoNdPart D_01B046F0[4];
extern EgoNdPart D_01B04AF0;
extern OrbitFollower D_01B04C40[2][4];
extern u8 D_01B04E78[];

extern void func_01B0DB08(void *);
extern void func_01B094D8(void *);
extern void EgoNdPart_free(void *);
extern void func_01B117E8(void *);

static __inline__ void p6_cfa0(void *a0, void *a1)
{
    struct {
        void *a0;
        void *a1;
    } msg;
    msg.a0 = a0;
    msg.a1 = a1;
    func_01B0CFA0(&msg);
}

static __inline__ void p6_cfa0_after(void *a0, void *a1, float *dep)
{
    struct {
        void *a0;
        void *a1;
    } msg;
    msg.a0 = a0;
    /* DEBT(ORDER): keep msg.a1 = D_01B00A88 after *dep (e0->v.w = 1.0f) store in sched. */
    __asm__("" : "=m"(msg.a1), "+m"(*dep));
    msg.a1 = a1;
    func_01B0CFA0(&msg);
}

static __inline__ void p6_db08(void *a0, void *a1)
{
    struct {
        void *a0;
        void *a1;
    } msg;
    msg.a0 = a0;
    msg.a1 = a1;
    func_01B0DB08(&msg);
}

static __inline__ void p6_94d8(void *a0, void *a1)
{
    struct {
        void *a0;
        void *a1;
    } msg;
    msg.a1 = a1;
    msg.a0 = a0;
    func_01B094D8(&msg);
}

static __inline__ void p6_7fb0_c0(OrbitFollower *a0, void *a1, OrbitNode *a2, EgoIVec *rot, s32 zval)
{
    AttachFollower msg;
    msg.node = a0;
    /* DEBT(ORDER): keep rot->v.z = 0x1000 after msg.node store in sched. */
    __asm__("" : "+r"(zval), "+m"(msg.node));
    rot->v.z = zval;
    msg.parent = a1;
    msg.basis = a2;
    EgoCirPos_init(&msg);
}

static __inline__ void p6_7fb0(OrbitFollower *a0, void *a1, OrbitNode *a2)
{
    AttachFollower msg;
    msg.node = a0;
    msg.parent = a1;
    msg.basis = a2;
    EgoCirPos_init(&msg);
}

static __inline__ void p6_e7c0(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct {
        void *a0;
        void *a1;
        void *a2;
        void *a3;
        void *a4;
        void *a5;
    } msg;
    msg.a0 = a0;
    msg.a1 = a1;
    msg.a2 = a2;
    msg.a3 = a3;
    msg.a4 = a4;
    msg.a5 = a5;
    func_01B0E7C0(&msg);
}

static __inline__ void p6_e7c0_c10(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct {
        void *a0;
        void *a1;
        void *a2;
        void *a3;
        void *a4;
        void *a5;
    } msg;
    msg.a3 = a3;
    msg.a5 = a5;
    msg.a0 = a0;
    /* DEBT(ORDER): split msg.a3/a5/a0 stores before msg.a4/a1/a2 around o40->multiplier write. */
    __asm__("" : "+m"(msg.a3), "+m"(msg.a5), "+m"(msg.a0));
    msg.a4 = a4;
    msg.a1 = a1;
    msg.a2 = a2;
    func_01B0E7C0(&msg);
}

static __inline__ void p6_e7c0_c10b(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    struct {
        void *a0;
        void *a1;
        void *a2;
        void *a3;
        void *a4;
        void *a5;
    } msg;
    void *mp = &msg;
    msg.a0 = a0;
    msg.a1 = a1;
    msg.a2 = a2;
    msg.a3 = a3;
    msg.a4 = a4;
    msg.a5 = a5;
    /* DEBT(ORDER): keep a4/a5 live through msg stores so sched1 preserves a0->a4->a5 order and reload places oE7 in v1. */
    __asm__("" : "+r"(mp) : "r"(a4), "r"(a5));
    func_01B0E7C0(mp);
}

static __inline__ void p6_11798(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5)
{
    struct {
        void *a0;
        void *a1;
        void *a2;
        void *a3;
        void *a4;
        s32 a5;
    } msg;
    msg.a0 = a0;
    msg.a1 = a1;
    msg.a2 = a2;
    msg.a3 = a3;
    msg.a4 = a4;
    msg.a5 = a5;
    func_01B11798(&msg);
}

static __inline__ void p6_11798_c0a(void *a1, void *a2, void *a3, void *a4, s32 a5)
{
    struct {
        void *a0;
        void *a1;
        void *a2;
        void *a3;
        void *a4;
        s32 a5;
    } msg;
    /* DEBT(REG): keep D_01B13B5C in $2 (v0) instead of $3 (v1) during case 0 stream 0 setup. */
    register void *r2 __asm__("$2") = a3;
    void *p42f0;
    /* DEBT(REG): keep &msg in $4 (a0) so obj->order = 0 schedules after lui v0, %hi(D_01B042F0). */
    register void *mp __asm__("$4");
    msg.a3 = r2;
    /* DEBT(ORDER): store msg.a3 before materializing &D_01B042F0[0][0] and keep $4 free for mp. */
    __asm__("" : "+m"(msg.a3), "=m"(msg.a0) : "r"(a1), "r"(a4), "r"(a5) : "$4");
    p42f0 = &D_01B042F0[0][0];
    mp = &msg;
    /* DEBT(ORDER): emit move a0, sp ahead of msg.a0 = p42f0 store. */
    __asm__("" : "+r"(mp) : "r"(p42f0) : "memory");
    msg.a0 = p42f0;
    msg.a1 = a1;
    msg.a2 = a2;
    msg.a4 = a4;
    msg.a5 = a5;
    func_01B11798(mp);
}

static __inline__ void p6_11798_c0b(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5)
{
    struct {
        void *a0;
        void *a1;
        void *a2;
        void *a3;
        void *a4;
        s32 a5;
    } msg;
    /* DEBT(REG): keep D_01B13B5C in $2 (v0) instead of swapping $2/$3 with &D_01B046F0[0]. */
    register void *r2 __asm__("$2") = a3;
    void *mp;
    /* DEBT(ORDER): keep $4 free for &msg and hold a0/a2/a5 live across r2 load. */
    __asm__("" : "+r"(r2) : "r"(a0), "r"(a2), "r"(a5) : "$4");
    msg.a0 = a0;
    msg.a1 = a1;
    mp = &msg;
    /* DEBT(ORDER): order move a0, sp after msg.a0 store. */
    __asm__("" : "+r"(mp) : "m"(msg.a0));
    msg.a2 = a2;
    msg.a3 = r2;
    msg.a4 = a4;
    msg.a5 = a5;
    func_01B11798(mp);
}

static __inline__ void p6_9270(void *a0, void *a1)
{
    struct {
        void *a0;
        void *a1;
    } msg;
    msg.a0 = a0;
    msg.a1 = a1;
    func_01B09270(&msg);
}

static __inline__ void p6_118f0(void *a0)
{
    void *msg = a0;
    EgoNdPart_free(&msg);
}

static __inline__ void p6_117e8(void *a0)
{
    void *msg = a0;
    func_01B117E8(&msg);
}

static __inline__ void p6_127f0(void *a0)
{
    void *msg = a0;
    EgoListItm_unlink(&msg);
}

void aerospark_orbit_streams_task(OrbitTask *task)
{
    OrbitWork *work = task->work;

again:
    switch (work->state) {
    case 0: /* Initialize the two lead orbit streams and fall through to state 10. */
    {
        {
            EgoVec *node = &D_01B02F40[0][0];
            OrbitFollower *fol = &D_01B04C40[0][0];
            EgoStdMat *obj = &D_01B03520[0][0];
            EgoIVec *rot = &D_01B03220[0];

            p6_cfa0(node, D_01B00A88);
            node->v.x = 1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;
            node->v.w = 0.12f;

            p6_db08(rot, D_01B00A88);
            p6_94d8(D_01B02C00, &rot->v);
            {
                /* DEBT(REG): keep &D_01B04BF0 in $5 (a1) instead of $6 (a2) in case 0 stream 0. */
                register OrbitNode *b0 __asm__("$5") = &D_01B04BF0;
                p6_7fb0_c0(fol, D_01B00A88, b0, rot, 0x1000);
            }
            fol->step = 0.065f;
            fol->multiplier = 0.8f;

            p6_e7c0(obj, D_01B00A88, D_01B00860, fol, rot, node);
            obj->order = 0;
            p6_11798_c0a(D_01B00AA8, obj, D_01B13B5C, D_01B13B30, 1);
        }
        {
            EgoVec *node = &D_01B02F40[1][0];
            EgoIVec *rot = &D_01B03220[1];
            OrbitFollower *fol = &D_01B04C40[1][0];
            EgoStdMat *obj = &D_01B03520[1][0];

            p6_cfa0(node, D_01B00A88);
            node->v.w = 0.12f;
            node->v.x = -1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;

            p6_db08(rot, D_01B00A88);
            p6_94d8(D_01B02C00, &rot->v);
            rot->v.z = -0x1000;

            p6_7fb0(fol, D_01B00A88, &D_01B04BF0);
            fol->multiplier = 0.8f;
            fol->step = -0.065f;

            p6_e7c0(obj, D_01B00A88, D_01B00860, fol, rot, node);
            obj->order = 0;
            p6_11798_c0b(&D_01B046F0[0], D_01B00AA8, obj, D_01B13B5C, D_01B13B30, 1);
        }

        work->scale = 1.0f;
        work->state = 10;
        work->pairIndex = 0;
    }
        /* fall through */
    case 10: /* Spawn three more follower pairs as the lead follower advances. */
        if (D_01B04C40[0][0].progress - work->previousProgress >= work->scale * 0.05f) {
            /* DEBT(REG): keep D_01B00AA8 in $18 (s2) across both p6_11798 calls in case 10. */
            register void *pAA8 __asm__("$18");
            work->scale *= 0.9f;
            {
                s32 idx = work->pairIndex;
                OrbitFollower *f0 = &D_01B04C40[0][0];
                OrbitFollower *o40 = &D_01B04C40[0][1] + idx;
                EgoVec *o30 = &D_01B02F40[0][1] + idx;
                void *a88 = D_01B00A88;
                EgoStdMat *oE7 = &D_01B03520[0][1] + idx;
                EgoNdPart *o100;
                EgoIVec *rot;

                {
                    float prog = f0->progress;
                    rot = &D_01B03220[0];
                    /* DEBT(ORDER): delay o100 (idx << 8) until f0->progress loads so high(D_01B00A88) precedes high(D_01B042F0+256) and mult1 stays in $4. */
                    __asm__("" : "+r"(idx) : "f"(prog));
                    work->previousProgress = prog;
                    o100 = &D_01B042F0[0][1] + idx;
                }

                p6_cfa0(o30, a88);
                o30->v.x = 1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                {
                    /* DEBT(REG): keep &D_01B04BF0 in $5 (a1) for pair 1 attach without shifting o40/oE7 regs. */
                    register OrbitNode *b1 __asm__("$5") = &D_01B04BF0;
                    p6_7fb0(o40, D_01B00A88, b1);
                }
                o40->step = D_01B04C40[0][0].step;
                o40->multiplier = D_01B04C40[0][0].multiplier;

                p6_e7c0_c10(oE7, D_01B00A88, D_01B00860, o40, rot, o30);
                oE7->order = 0;
                pAA8 = D_01B00AA8;
                p6_11798(o100, pAA8, oE7, D_01B13B5C, D_01B13B30, D_01B00698[work->pairIndex]);
            }
            {
                s32 idx = work->pairIndex;
                OrbitFollower *f1 = &D_01B04C40[1][0];
                OrbitFollower *o40 = &D_01B04C40[1][idx + 1];
                EgoNdPart *o100 = &D_01B042F0[1][idx + 1];
                EgoVec *o30 = &D_01B02F40[1][idx + 1];
                EgoStdMat *oE7 = &D_01B03520[1][idx + 1];

                p6_cfa0(o30, D_01B00A88);
                o30->v.x = -1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                p6_7fb0(o40, D_01B00A88, &D_01B04BF0);
                o40->step = f1->step;
                o40->multiplier = f1->multiplier;

                p6_e7c0_c10b(oE7, D_01B00A88, D_01B00860, o40, &D_01B03250, o30);
                oE7->order = 0;
                p6_11798(o100, pAA8, oE7, D_01B13B5C, D_01B13B30, D_01B00698[work->pairIndex]);
            }

            if (++work->pairIndex >= 3) {
                work->state++;
            }
        }
        break;
    case 11: /* Once the lead follower slows down, accelerate all followers to converge. */
        if (D_01B04C40[0][0].step <= 0.005f) {
            s32 i;
            OrbitFollower *f = &D_01B04C40[0][0];
            OrbitFollower *g = &D_01B04C40[1][0];
            for (i = 0; i < 4; i++, f++, g++) {
                g->multiplier = 1.17f;
                f->multiplier = 1.17f;
            }
            work->state = 50;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 50: /* Final flash/impact burst and tear-down of all eight orbit part objects. */
        if (1.0f <= D_01B04C40[0][0].progress) {
            float vec[4];
            EgoVec *e0;
            EgoVec *e1;
            OrbitNode *orbit;
            void *p2ca0;
            EgoStdMat *p3fa0;
            EgoNdPart *p4af0;
            EgoNdPart *p42f0;
            s32 i;

            MsSetDamage(D_01B006A8, -5, 0);
            e0 = &D_01B02EE0[0];
            orbit = &D_01B04BF0;
            p2ca0 = D_01B02CA0;
            p3fa0 = &D_01B03FA0;
            p4af0 = &D_01B04AF0;
            p42f0 = p4af0 - 8;

            p6_cfa0(e0, D_01B00A88);
            e1 = e0 + 1;
            p6_9270(p2ca0, &e0->v.x);
            sceVu0Normalize(vec, orbit->axisX);
            sceVu0ScaleVector(vec, vec, 5.0f);
            sceVu0AddVector(&e0->v.x, &e0->v.x, vec);
            e0->v.w = 1.0f;
            p6_cfa0_after(e1, D_01B00A88, &e0->v.w);
            {
                void *msg[6];
                EgoSlot *p = (EgoSlot *)msg;
                {
                    float f01 = 0.1f;
                    void *v0;
                    void *v1;
                    /* DEBT(ORDER): load 0.1f literal ahead of D_01B00860 materialization. */
                    __asm__("" : "+f"(f01));
                    v0 = D_01B00860;
                    /* DEBT(ORDER): keep v0 in $2 and avoid $3/$6 conflict so v1 = D_01B00830 lands in $3. */
                    __asm__("" : "+r"(p), "+f"(f01) : "r"(v0) : "$3", "$6");
                    msg[0] = p3fa0;
                    e1->v.z = 1.0f;
                    v1 = D_01B00830;
                    /* DEBT(ORDER): keep e1->v.w = 0.1f store after lui v1, %hi(D_01B00830). */
                    __asm__("" : "+r"(v0) : : "memory");
                    e1->v.w = f01;
                    p[2].p = v0;
                    msg[3] = e0;
                    p[4].p = v1;
                    msg[5] = e1;
                    /* DEBT(ORDER): keep p[1].p = D_01B00A88 store after msg[5] = e1. */
                    __asm__("" : "=m"(p[1]));
                    e1->v.y = 1.0f;
                    e1->v.x = 1.0f;
                    p[1].p = D_01B00A88;
                    func_01B0E7C0(p);
                }
                {
                    void *d3b5c = D_01B13B5C;
                    void *paa8 = D_01B00AA8;
                    /* DEBT(REG): keep D_01B13B30 in $5 (a1) instead of $8 (t0) across 11798 setup. */
                    register void *p3b30 __asm__("$5");
                    /* DEBT(REG): keep immediate 2 in $6 (a2) instead of reusing $2 (v0). */
                    register s32 two __asm__("$6");
                    /* DEBT(REG): keep immediate 1 in $2 (v0) for p3fa0->order store. */
                    register s32 one __asm__("$2");
                    /* DEBT(ORDER): reserve $2/$4/$5/$6 across d3b5c/paa8 loads so d3b5c lands in $7 (a3) and paa8 in $3 (v1). */
                    __asm__("" : "=m"(p[1]) : : "$4", "$2", "$5", "$6");
                    p3b30 = D_01B13B30;
                    one = 1;
                    p3fa0->order = one;
                    p[1].p = paa8;
                    two = 2;
                    msg[3] = d3b5c;
                    p[4].p = p3b30;
                    p[5].i = two;
                    msg[0] = p4af0;
                    msg[2] = p3fa0;
                    func_01B11798(p);
                }
                {
                    /* DEBT(REG): keep D_01B00690 in $5 (a1) instead of swapping $4/$5 with D_01B00A88. */
                    register void *d690 __asm__("$5") = D_01B00690;
                    void *p7d0;
                    /* DEBT(REG): keep D_01B04E78 in $17 (s1) (reusing e1) so p stays in $16 (s0) and e0 in $18 (s2). */
                    register void *p4e78 __asm__("$17");
                    p[1].p = D_01B00A88;
                    msg[2] = p3fa0;
                    p7d0 = D_01B007D0;
                    p[3].p = p7d0;
                    msg[4] = d690;
                    p4e78 = D_01B04E78;
                    p[5].i = 1;
                    msg[0] = p4e78;
                    func_01B10F28(p);
                    msg[0] = p4e78;
                    msg[1] = (void *)0;
                    func_01B10EF0(p);
                }
            }
            TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00690, 5, 0));

            for (i = 0; i < 8; i++, p42f0++) {
                p6_118f0(p42f0);
                p6_117e8(p42f0);
            }
            work->state = 10000;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 10000:
        p6_127f0(task->self);
        break;
    }
    work->frames++;
    work->ticks++;
}
