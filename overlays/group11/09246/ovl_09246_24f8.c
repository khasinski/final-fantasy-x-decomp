/* PAL 0x01B024F8. Seven-state target effect, including per-target direction tests and instance creation. */
#include "p6_character_group.h"
#include "ovl_resident.h"

typedef float Vector[4];
typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x0C];
    int frame, timer;
    int pending[8];
} Effect;
typedef struct {
    EgoTask *node;
    Effect *effect;
} Task_09246_24f8;
typedef union {
    void *p;
    u8 *b;
    int *ip;
    EgoTgts *grp;
    uptr u;
    int i;
} Reg24F8;

extern int g_effect_oef2, g_effect_id, g_caster_id;
extern u8 g_root_pos[], g_ego_unit_scale[], g_root_rot[], g_root_mat[];
extern u8 g_scene_root[], g_effect_root[], D_01B009E8[], g_caster_ego_chr[];
extern EgoTgts D_01B00A20, D_01B00A20_2;
extern EgoIVec D_01B00F60, g_caster_rot, g_target_part_rots[];
extern EgoVec g_caster_ground_pos, D_01B01120[], D_01B01180[], g_target_part_scales[];
extern EgoStdMat D_01B012A0[2], g_caster_mat, D_01B01540, g_target_part_mats[];
extern EgoNdPart g_caster_part, g_target_parts[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern float sceVu0InnerProduct(Vector, Vector);
extern void EgoTgts_init(void *);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoChr_get_yaw16_to_pos_thunk(void *);
extern void EgoChr_init(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoListItm_unlink(void *);

typedef union {
    struct { EgoTgts *pool; EgoNode *parent; int source, mode; u8 flags; u8 pad[3]; } init;
    struct { void *node; EgoNode *parent; int actor; u8 flags; u8 pad[3]; } bind;
    struct { void *node; void *arg; } pair;
    struct { void *node; EgoNode *parent; void *resource; EgoVec *position; int id, mode; } setup;
    struct { void *node; int value; } control;
    EgoStdMatInit link;
    EgoPartArg part;
    struct { EgoChr *target; EgoInt4 *angles; float *origin; } aim;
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
void tail_scene_task(Task_09246_24f8 *task)
{
    register Reg24F8 r2 __asm__("$2");
    register Reg24F8 r3 __asm__("$3");
    register uptr r4 __asm__("$4");
    register Reg24F8 r5 __asm__("$5");
    register uptr r16 __asm__("$16");
    register uptr r17 __asm__("$17");
    register uptr r18 __asm__("$18") = 0x01B00000;
    uptr r19;
    register int *s5 __asm__("$21");
    Frame stk;
    Effect *effect = task->effect;

retry:
    switch (effect->state) {
    case 0: {
        MsgBuf *s0;
        u8 *s1;
        EgoVec *s2;
        void *a0;

        {
            r2.ip = &g_effect_id;
            r19 = 0x01B00000;
            __asm__ volatile("" : "+r"(r19));
            s0 = &stk.u;
            r19 = r19 + 0x9A8;
            r5.i = *r2.ip;
            r3.u = 1;
            *(&s0->init.parent) = (EgoNode *)r19;
            __asm__("");
            r2.u = r18 + 0xA20;
            r17 = 0x01B00000;
            __asm__ volatile("" : "+r"(r17));
            stk.u.init.pool = (EgoTgts *)r2.u;
            s1 = (u8 *)(r17 + 0x1050);
            __asm__("" :  : "r"(s1));
            a0 = s0;
            stk.u.init.source = r5.i;
            stk.u.init.flags = (u8)r3.u;
            stk.u.init.mode = 0;
            EgoTgts_init(a0);
        }

        s0->bind.parent = (EgoNode *)r19;
        stk.u.bind.actor = g_caster_id;
        stk.u.bind.node = s1;
        stk.u.bind.flags = 0;
        EgoChr_init(s0);

        s2 = &g_caster_ground_pos;
        s0->pair.arg = (EgoNode *)r19;
        stk.u.pair.node = s2;
        EgoVec_init(s0);

        stk.u.pair.node = s1;
        s0->pair.arg = &s2->v;
        EgoChr_get_ground_pos_thunk(s0);

        {
            int id = g_effect_oef2;
            float f0 = 1.0f;
            void *a0;
            __asm__("");
            r17 = 0x01B00000;
            __asm__ volatile("" : "+r"(r17));
            s2->v.w = f0;
            s0->setup.parent = (EgoNode *)r19;
            s0->setup.resource = g_root_mat;
            __asm__("");
            s1 = (u8 *)(r17 + 0x9E8);
            s0->setup.position = s2;
            a0 = s0;
            __asm__ volatile("" : "+r"(a0));
            stk.u.setup.id = id;
            stk.u.setup.node = s1;
            stk.u.setup.mode = 0;
            EgoSe_init(a0);
        }

        stk.u.control.node = s1;
        stk.u.control.value = 0;
        EgoSe_start_thunk(s0);
        effect->state = 10;
        break;
    }
    case 10: {
        void *v0 = g_caster_ego_chr;
        MsgBuf *a1 = &stk.u;
        int v1 = 0xC2;
        void *a0;
        stk.u.control.node = v0;
        a0 = a1;
        a1->control.value = v1;
        EgoChr_play_motion_thunk(a0);
        effect->timer = 0;
        effect->state++;
        break;
    }
    case 11: {
        if (effect->timer < 26)
            break;
        {
            EgoVec *s0;
            EgoVec *s1;
            EgoIVec *s2;
            EgoNode *s3;
            EgoStdMat *s4;
            MsgBuf *s7;
            /* DEBT(REG): Keep s8 in $30 across adjacent calculations. */
            register int s8 __asm__("$30");
            float f20;
            {
                register uptr s4_h __asm__("$20");
                uptr s1_h;
                u8 *c1050;
                s2 = &g_caster_rot;
                r2.u = 0x01B00000;
                s7 = &stk.u;
                __asm__ volatile("" : "+r"(r2.u) : "r"(s7));
                s3 = (EgoNode *)(r2.u + 0x9A8);
                stk.u.pair.node = s2;
                s4_h = 0x01B00000;
                s1_h = 0x01B00000;
                r16 = 0x01B00000;
                __asm__ volatile("" : "+r"(s4_h), "+r"(s1_h), "+r"(r16));
                s1 = (EgoVec *)(s1_h + 0x1120);
                s4 = (EgoStdMat *)(s4_h + 0x1540);
                c1050 = (u8 *)(r16 + 0x1050);
                __asm__ volatile("" : "+r"(s1));
                s7->pair.arg = s3;
                EgoIVec_init(s7);
                f20 = 1.0f;
                stk.u.pair.node = c1050;
                s7->pair.arg = &s2->v;
                EgoChr_get_yaw16_thunk(s7);
                s0 = &s1[1];
            }
            {
                void *v1_p = &g_caster_mat;
                void *v0_p;
                void *v1_p2;
                r4 = 0x01B00000;
                r2.u = 0x01B00000;
                __asm__ volatile("" : "+r"(r4), "+r"(r2.u));
                stk.u.link.obj = v1_p;
                r5.u = r4 + 0x720;
                v0_p = (void *)(r2.u + 0x780);
                v1_p2 = (void *)&s1[-1];
                s7->link.parent = v0_p;
                s7->link.n0 = v1_p2;
                s8 = 0;
                s7->link.n1 = s2;
                s7->link.n2 = (void *)r5.u;
                s7->link.ringParent = s3;
                EgoStdMat_init(s7);
            }
            {
                stk.u.pair.node = &s1[0];
                s7->pair.arg = s3;
                EgoVec_init(s7);
            }
            {
                s1[0].v.y = 10.0f;
                s1[0].v.z = -32.0f;
                s1[0].v.x = 0.0f;
                s1[0].v.w = f20;
                stk.u.pair.node = s0;
                s7->pair.arg = s3;
                EgoVec_init(s7);
            }
            {
                float f1 = -1.0f;
                uptr v1_h = 0x01B00000;
                float f0 = 2.2f;
                void *v1_p;
                uptr v0_h;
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
                r4 = (uptr)s7;
                __asm__("" :  : "m"(s0->v.z));
                s0->v.w = f0;
                s7->link.ringParent = s3;
                s7->link.parent = v1_p;
                stk.u.link.n0 = &s1[0];
                s7->link.n1 = v0_p;
                stk.u.link.n2 = s0;
                s0->v.x = f20;
                EgoStdMat_init((void *)r4);
            }
            {
                void *a2 = g_particle_cfg;
                r4 = (uptr)&g_caster_part;
                stk.u.part.obj = (void *)r4;
                s4->order = 1;
                r3.p = g_effect_root;
                s7->part.parent = r3.p;
                r5.p = g_particle_heap_mgr;
                stk.u.part.transform = s4;
                stk.u.part.res = a2;
                s7->part.heap = r5.p;
                stk.u.part.idx = 0;
                EgoNdPart_init(s7);
            }
            {
                uptr r60_h;
                EgoStdMat *d12a0;
                EgoNode *s2_9a8;
                r3.grp = &D_01B00A20;
                __asm__("" :  : "r"(r3.grp));
                if (r3.grp->count > 0) {
                    int off;
                    s5 = effect->pending;
                    r60_h = 0x01B00000;
                    r17 = 0x01B00000;
                    r19 = 0x01B00000;
                    do {
                        uptr a0_ph;
                        off = s8 << 2;
                        r4 = 1;
                        r2.ip = (int *)((u8 *)s5 + off);
                        s8++;
                        __asm__ volatile("" : "+r"(r2.ip), "+r"(r60_h), "+r"(r17), "+r"(r19));
                        *r2.ip = (int)r4;
                        a0_ph = 0x01B00000;
                        __asm__ volatile("" : "+r"(a0_ph));
                        r4 = a0_ph + 0xA20;
                        __asm__("" : "+r"(r4));
                        r3.i = ((EgoTgts *)r4)->count;
                        if (!(s8 < r3.i))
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
                r2.u = 0x01B00000;
                __asm__ volatile("" : "+r"(r2.u));
                s2_9a8 = (EgoNode *)(r2.u + 0x9A8);
                stk.u.pair.node = (EgoIVec *)r16;
                r4 = (uptr)s7;
                s7->pair.arg = s2_9a8;
                EgoIVec_init((void *)r4);
                {
                    void *a1_p;
                    void *v0_p;
                    d12a0 = (EgoStdMat *)(r17 + 0x12A0);
                    r4 = 0x01B00000;
                    stk.u.link.obj = d12a0;
                    __asm__ volatile("" : "+r"(d12a0), "+r"(r4));
                    a1_p = (void *)(r4 + 0x720);
                    r3.u = r19 + 0x6F0;
                    v0_p = (void *)&d12a0[1];
                    s7->link.ringParent = s2_9a8;
                    r4 = (uptr)s7;
                    __asm__ volatile("" : "+r"(r4));
                    s7->link.parent = v0_p;
                    s7->link.n0 = (void *)r3.u;
                    s7->link.n1 = (EgoIVec *)r16;
                    __asm__("");
                    s7->link.n2 = a1_p;
                    ((EgoIVec *)r16)->v.y = 0;
                    ((EgoIVec *)r16)->v.z = 0;
                    ((EgoIVec *)r16)->v.x = 0;
                    EgoStdMat_init((void *)r4);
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
        EgoTgts *v0_p = &D_01B00A20_2;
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
            u8 *rotationBytes = (u8 *)g_target_part_rots;
            u8 *transformBytes = (u8 *)g_target_part_mats;
            s5 = effect->pending;
            stk.ref_ptr = ref_v1;
            do {
                float *s2;
                int *pptr;
                u8 *tptr;
                {
                    targetStride = sizeof(EgoChrSlot);
                    tptr = poolBytes + i * targetStride;
                    stk.u.pair.arg = stk.direction;
                    r4 = (uptr)&((Frame *)sp_reg)->u;
                    __asm__("" :  : "r"(r4));
                }
                s2 = (float *)&g_caster_ground_pos.v;
                __asm__ volatile("" : "+r"(s2));
                r3.i = i << 2;
                pptr = (int *)((u8 *)s5 + r3.i);
                stk.pendingOffset = r3.i;
                __asm__("");
                stk.pend_ptr = pptr;
                stk.u.pair.node = &((EgoTgts *)tptr)->slots[0].character;
                EgoChr_get_ground_pos_thunk((void *)r4);

                {
                    float *a0_d = stk.direction;
                    float *a1_d = stk.direction;
                    __asm__ volatile("" : "+r"(a0_d), "+r"(a1_d));
                    sceVu0SubVector(a0_d, a1_d, s2);
                }
                sceVu0Normalize(stk.direction, stk.direction);
                {
                    uptr a1_h = 0x01B00000;
                    float *a1_m;
                    __asm__("" : "+r"(a1_h), "+r"(sp_reg));
                    a1_m = (float *)(a1_h + 0x1340);
                    __asm__("" :  : "r"(a1_m));
                    sceVu0Normalize(stk.ref_ptr, a1_m);
                }
                {
                    int pv0;
                    r4 = (uptr)stk.pend_ptr;
                    pv0 = *(int *)r4;
                    if (pv0 != 0) {
                        float *a1_r = stk.ref_ptr;
                        float dot;
                        float lim;
                        dot = sceVu0InnerProduct(stk.direction, a1_r);
                        lim = -0.9f;
                        if (dot <= lim) {
                            MsgBuf *s0;
                            int rotationStride;
                            EgoNode *s3;
                            EgoIVec *s4;
                            EgoVec *s2_pos;
                            EgoVec *s1_scl;
                            float f20;
                            {
                                void *rv0;
                                uptr s3_h;
                                rotationStride = sizeof(EgoIVec);
                                s3_h = 0x01B00000;
                                s0 = &((Frame *)sp_reg)->u;
                                rv0 = rotationBytes + i * rotationStride;
                                __asm__ volatile("" : "+r"(s3_h) : "r"(s0));
                                s3 = (EgoNode *)(s3_h + 0x9A8);
                                __asm__("");
                                s0->pair.arg = s3;
                                f20 = 1.0f;
                                __asm__("" : "+f"(f20), "+r"(targetStride), "+r"(rotationStride) : "m"(s0->pair.arg));
                                stk.u.pair.node = rv0;
                                EgoIVec_init(s0);
                            }
                            {
                                EgoChr *tv0;
                                EgoIVec *rv1;
                                s0->aim.origin = s2;
                                tv0 = &((EgoTgts *)(poolBytes + i * targetStride))->slots[0].character;
                                rv1 = (EgoIVec *)(rotationBytes + i * rotationStride);
                                stk.u.aim.target = tv0;
                                stk.u.aim.angles = &rv1->v;
                                EgoChr_get_yaw16_to_pos_thunk(s0);
                                __asm__("" : "+r"(targetStride), "+r"(rotationStride));
                            }
                            {
                                uptr v0_h2;
                                uptr v0_r;
                                uptr v1_h2;
                                uptr v1_s;
                                r17 = (u32)(i * rotationStride);
                                v0_h2 = 0x01B00000;
                                __asm__ volatile("" : "+r"(v0_h2));
                                v0_r = v0_h2 + 0xFC0;
                                v1_h2 = 0x01B00000;
                                __asm__ volatile("" : "+r"(v1_h2));
                                r3.u = v1_h2 + 0x1180;
                                s0->pair.arg = s3;
                                r4 = (uptr)s0;
                                __asm__("" :  : "r"(r4));
                                s4 = (EgoIVec *)(r17 + v0_r);
                                s2_pos = (EgoVec *)(r17 + r3.u);
                                r2.i = s4->v.y;
                                v1_s = (uptr)g_target_part_scales;
                                stk.u.pair.node = s2_pos;
                                __asm__ volatile("" : "+r"(v1_s));
                                r2.i -= 0x2000;
                                s1_scl = (EgoVec *)(r17 + v1_s);
                                s4->v.y = r2.i;
                                EgoVec_init((void *)r4);
                            }
                            {
                                EgoChr *tv1;
                                tv1 = &((EgoTgts *)(poolBytes + i * targetStride))->slots[0].character;
                                stk.u.pair.arg = &s2_pos->v;
                                stk.u.pair.node = tv1;
                                EgoChr_get_ground_pos_thunk(s0);
                            }
                            {
                                float f1 = s2_pos->v.y;
                                float f0 = 0.1f;
                                s2_pos->v.w = f20;
                                f1 = f1 - f0;
                                stk.u.pair.node = s1_scl;
                                s0->pair.arg = s3;
                                s2_pos->v.y = f1;
                                EgoVec_init(s0);
                            }
                            {
                                float f0 = 0.7f;
                                void *xf;
                                s1_scl->v.z = f20;
                                s1_scl->v.w = f0;
                                xf = transformBytes + i * sizeof(EgoStdMat);
                                s0->link.ringParent = s3;
                                r2.p = g_root_mat;
                                stk.u.link.obj = xf;
                                s0->link.parent = r2.p;
                                stk.u.link.n0 = s2_pos;
                                stk.u.link.n1 = s4;
                                stk.u.link.n2 = s1_scl;
                                s1_scl->v.y = f20;
                                s1_scl->v.x = f20;
                                EgoStdMat_init(s0);
                                __asm__("" : "+r"(i));
                            }
                            {
                                register void *xf __asm__("lo") = transformBytes + i * sizeof(EgoStdMat);
                                void *v1_b;
                                void *a2_p;
                                register int a3_1 __asm__("$7");
                                void *t0_p;
                                int v0_1;
                                r4 = (uptr)g_target_parts;
                                v1_b = (void *)(r4 + (i * sizeof(EgoNdPart)));
                                __asm__("" : "+r"(v1_b));
                                r5.p = g_effect_root;
                                __asm__("" : "+r"(r5.p) : "r"(v1_b));
                                a2_p = g_particle_heap_mgr;
                                a3_1 = 1;
                                stk.u.part.transform = r2.p;
                                __asm__ volatile("" : "+r"(a2_p));
                                t0_p = g_particle_cfg;
                                __asm__("" :  : "r"(a3_1), "l"(xf), "r"(r4));
                                r4 = (uptr)*(EgoStdMat *volatile *)&stk.u.part.transform; /* DEBT(FAKE): volatile stack read steers load order */
                                v0_1 = 1;
                                ((EgoStdMat *)r4)->order = v0_1;
                                stk.u.part.obj = v1_b;
                                s0->part.parent = r5.p;
                                stk.u.part.res = t0_p;
                                s0->part.heap = a2_p;
                                s0->part.idx = a3_1;
                                EgoNdPart_init(s0);
                            }
                            {
                                r3.b = poolBytes + i * targetStride;
                                MsSetDamage(g_caster_id, ((EgoTgts *)r3.b)->slots[0].character.id, 0);
                            }
                            {
                                r3.ip = stk.pend_ptr;
                                *r3.ip = 0;
                            }
                        }
                    }
                }
                {
                    int *pv0;
                    uptr a0_h;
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
                    pcnt = ((EgoTgts *)r4)->count;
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
            EgoIVec *rot;
            r3.i = stk.any_pending;
            r4 = 0x01B00000;
            if (r3.i == 0)
                effect->state++;
            __asm__("" : "+r"(r4));
            rot = (EgoIVec *)(r4 + 0xF60);
            rot->v.y -= 0x1000;
        }
        break;
    }
    case 14:
        stk.u.control.node = g_caster_ego_chr;
        EgoChr_check_motion_thunk(&stk.u);
        if (stk.u.control.value) {
            effect->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        stk.m48d0 = g_caster_ego_chr;
        EgoChr_detach_thunk(&stk.m48d0);
        stk.m47c8 = g_caster_ego_chr;
        EgoChr_restore_thunk(&stk.m47c8);
        stk.mb808 = task->node;
        EgoListItm_unlink(&stk.mb808);
        break;
    }
    effect->timer++;
}
