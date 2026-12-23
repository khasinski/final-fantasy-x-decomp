#include "ffx/oef2.h"
#include "ego_init.h"
#include "script.h"
#include "vu0.h"

#include "ovl_resident.h"

extern struct Oef2Hdr *D_01B00690;
extern s32 D_01B00698[3];
extern int D_01B006A8;
extern EgoVec D_01B007D0;
extern EgoIVec D_01B00830;
extern EgoStdMat D_01B00860;
extern EgoNode D_01B00A88;
extern EgoNode D_01B00AA8;
extern EgoChr D_01B02C00;
extern EgoChr D_01B02CA0;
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
extern EgoSe D_01B04E78;
extern struct HeapMgr D_01B13B30;
extern EgoPartRes *D_01B13B5C;

extern void func_01B09270(void *);
extern void func_01B094D8(void *);

static __inline__ void call_9270(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B09270(&m);
}

static __inline__ void call_part_50(EgoNdPart *part, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res,
                                    struct HeapMgr *heap, int index)
{
    EgoPartArg m;
    m.parent = parent;
    m.res = res;
    m.heap = heap;
    m.idx = index;
    m.obj = part;
    m.transform = transform;
    EgoNdPart_init(&m);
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
    EgoStdMat_init(&msg);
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
    EgoStdMat_init(mp);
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
    EgoNdPart_init(mp);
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
    EgoNdPart_init(mp);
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

            ego_vec_init(node, &D_01B00A88);
            node->v.x = 1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;
            node->v.w = 0.12f;

            ego_ivec_init(rot, &D_01B00A88);
            p6_94d8(&D_01B02C00, &rot->v);
            {
                /* DEBT(REG): keep &D_01B04BF0 in $5 (a1) instead of $6 (a2) in case 0 stream 0. */
                register OrbitNode *b0 __asm__("$5") = &D_01B04BF0;
                p6_7fb0_c0(fol, &D_01B00A88, b0, rot, 0x1000);
            }
            fol->step = 0.065f;
            fol->multiplier = 0.8f;

            ego_std_mat_init(obj, &D_01B00A88, &D_01B00860, (EgoVec *)fol, rot, node);
            obj->order = 0;
            p6_11798_c0a(&D_01B00AA8, obj, D_01B13B5C, &D_01B13B30, 1);
        }
        {
            EgoVec *node = &D_01B02F40[1][0];
            EgoIVec *rot = &D_01B03220[1];
            OrbitFollower *fol = &D_01B04C40[1][0];
            EgoStdMat *obj = &D_01B03520[1][0];

            ego_vec_init(node, &D_01B00A88);
            node->v.w = 0.12f;
            node->v.x = -1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;

            ego_ivec_init(rot, &D_01B00A88);
            p6_94d8(&D_01B02C00, &rot->v);
            rot->v.z = -0x1000;

            p6_7fb0(fol, &D_01B00A88, &D_01B04BF0);
            fol->multiplier = 0.8f;
            fol->step = -0.065f;

            ego_std_mat_init(obj, &D_01B00A88, &D_01B00860, (EgoVec *)fol, rot, node);
            obj->order = 0;
            p6_11798_c0b(&D_01B046F0[0], &D_01B00AA8, obj, D_01B13B5C, &D_01B13B30, 1);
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
                void *a88 = &D_01B00A88;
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

                ego_vec_init(o30, a88);
                o30->v.x = 1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                {
                    /* DEBT(REG): keep &D_01B04BF0 in $5 (a1) for pair 1 attach without shifting o40/oE7 regs. */
                    register OrbitNode *b1 __asm__("$5") = &D_01B04BF0;
                    p6_7fb0(o40, &D_01B00A88, b1);
                }
                o40->step = D_01B04C40[0][0].step;
                o40->multiplier = D_01B04C40[0][0].multiplier;

                p6_e7c0_c10(oE7, &D_01B00A88, &D_01B00860, o40, rot, o30);
                oE7->order = 0;
                pAA8 = &D_01B00AA8;
                ego_part_init(o100, pAA8, oE7, D_01B13B5C, &D_01B13B30, D_01B00698[work->pairIndex]);
            }
            {
                s32 idx = work->pairIndex;
                OrbitFollower *f1 = &D_01B04C40[1][0];
                OrbitFollower *o40 = &D_01B04C40[1][idx + 1];
                EgoNdPart *o100 = &D_01B042F0[1][idx + 1];
                EgoVec *o30 = &D_01B02F40[1][idx + 1];
                EgoStdMat *oE7 = &D_01B03520[1][idx + 1];

                ego_vec_init(o30, &D_01B00A88);
                o30->v.x = -1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                p6_7fb0(o40, &D_01B00A88, &D_01B04BF0);
                o40->step = f1->step;
                o40->multiplier = f1->multiplier;

                p6_e7c0_c10b(oE7, &D_01B00A88, &D_01B00860, o40, &D_01B03250, o30);
                oE7->order = 0;
                ego_part_init(o100, pAA8, oE7, D_01B13B5C, &D_01B13B30, D_01B00698[work->pairIndex]);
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
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 50: /* Final flash/impact burst and tear-down of all eight orbit part objects. */
        if (1.0f <= D_01B04C40[0][0].progress) {
            float vec[4];
            EgoVec *e0;
            EgoVec *e1;
            OrbitNode *orbit;
            EgoChr *p2ca0;
            EgoStdMat *p3fa0;
            EgoNdPart *p4af0;
            EgoNdPart *p42f0;
            EgoSe *p4e78;
            s32 i;

            MsSetDamage(D_01B006A8, -5, 0);
            e0 = &D_01B02EE0[0];
            orbit = &D_01B04BF0;
            p2ca0 = &D_01B02CA0;
            p3fa0 = &D_01B03FA0;
            p4af0 = &D_01B04AF0;
            p42f0 = p4af0 - 8;

            ego_vec_init(e0, &D_01B00A88);
            e1 = e0 + 1;
            call_9270(p2ca0, &e0->v);
            sceVu0Normalize(vec, orbit->axisX);
            sceVu0ScaleVector(vec, vec, 5.0f);
            sceVu0AddVector(&e0->v.x, &e0->v.x, vec);
            e0->v.w = 1.0f;

            ego_vec_init(e1, &D_01B00A88);
            e1->v.x = 1.0f;
            e1->v.y = 1.0f;
            e1->v.z = 1.0f;
            e1->v.w = 0.1f;

            ego_std_mat_init(p3fa0, &D_01B00A88, &D_01B00860, e0, &D_01B00830, e1);
            p3fa0->order = 1;
            call_part_50(p4af0, &D_01B00AA8, p3fa0, D_01B13B5C, &D_01B13B30, 2);
            p4e78 = &D_01B04E78;
            ego_se_init(p4e78, &D_01B00A88, p3fa0, &D_01B007D0, D_01B00690, 1);
            ego_se_start(p4e78, 0);
            TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00690, 5, 0));

            for (i = 0; i < 8; i++, p42f0++) {
                ego_part_free(p42f0);
                ego_part_stop(p42f0);
            }
            work->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(task->self);
        break;
    }
    work->frames++;
    work->ticks++;
}
