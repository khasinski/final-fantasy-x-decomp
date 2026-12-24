#include "ffx/oef2.h"
#include "ego_init.h"
#include "script.h"
#include "vu0.h"

#include "ovl_resident.h"

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_orbit_follower_particle_ids[3];
extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoChr g_ego_chrs;
extern EgoChr g_target_ego_chr;
extern EgoVec g_hit_part_vecs[2];
extern EgoVec g_orbit_stream_scales[2][4];
extern EgoIVec g_orbit_stream_rots[2];
extern EgoIVec g_orbit_reverse_stream_rot;
extern EgoStdMat g_orbit_stream_mats[2][4];
extern EgoStdMat g_hit_part_mat;
extern EgoNdPart g_orbit_stream_parts[2][4];
extern EgoNdPart g_orbit_reverse_stream_parts[4];
extern EgoNdPart g_hit_part;
extern OrbitFollower g_orbit_stream_positions[2][4];
extern EgoSe g_hit_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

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
    /* DEBT(REG): keep g_particle_cfg in $2 (v0) instead of $3 (v1) during case 0 stream 0 setup. */
    register void *r2 __asm__("$2") = a3;
    void *p42f0;
    /* DEBT(REG): keep &msg in $4 (a0) so obj->order = 0 schedules after lui v0, %hi(g_orbit_stream_parts). */
    register void *mp __asm__("$4");
    msg.a3 = r2;
    /* DEBT(ORDER): store msg.a3 before materializing &g_orbit_stream_parts[0][0] and keep $4 free for mp. */
    __asm__("" : "+m"(msg.a3), "=m"(msg.a0) : "r"(a1), "r"(a4), "r"(a5) : "$4");
    p42f0 = &g_orbit_stream_parts[0][0];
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
    /* DEBT(REG): keep g_particle_cfg in $2 (v0) instead of swapping $2/$3 with &g_orbit_reverse_stream_parts[0]. */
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

void aerospark_orbit_streams_task(EgoTaskCall *task)
{
    OrbitWork *work = task->context;

again:
    switch (work->state) {
    case 0: /* Initialize the two lead orbit streams and fall through to state 10. */
    {
        {
            EgoVec *node = &g_orbit_stream_scales[0][0];
            OrbitFollower *fol = &g_orbit_stream_positions[0][0];
            EgoStdMat *obj = &g_orbit_stream_mats[0][0];
            EgoIVec *rot = &g_orbit_stream_rots[0];

            ego_vec_init(node, &g_scene_root);
            node->v.x = 1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;
            node->v.w = 0.12f;

            ego_ivec_init(rot, &g_scene_root);
            p6_94d8(&g_ego_chrs, &rot->v);
            {
                /* DEBT(REG): keep &g_orbit_circle in $5 (a1) instead of $6 (a2) in case 0 stream 0. */
                register OrbitNode *b0 __asm__("$5") = &g_orbit_circle;
                p6_7fb0_c0(fol, &g_scene_root, b0, rot, 0x1000);
            }
            fol->step = 0.065f;
            fol->multiplier = 0.8f;

            ego_std_mat_init(obj, &g_scene_root, &g_root_mat, (EgoVec *)fol, rot, node);
            obj->order = 0;
            p6_11798_c0a(&g_effect_root, obj, g_particle_cfg, &g_particle_heap_mgr, 1);
        }
        {
            EgoVec *node = &g_orbit_stream_scales[1][0];
            EgoIVec *rot = &g_orbit_stream_rots[1];
            OrbitFollower *fol = &g_orbit_stream_positions[1][0];
            EgoStdMat *obj = &g_orbit_stream_mats[1][0];

            ego_vec_init(node, &g_scene_root);
            node->v.w = 0.12f;
            node->v.x = -1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;

            ego_ivec_init(rot, &g_scene_root);
            p6_94d8(&g_ego_chrs, &rot->v);
            rot->v.z = -0x1000;

            p6_7fb0(fol, &g_scene_root, &g_orbit_circle);
            fol->multiplier = 0.8f;
            fol->step = -0.065f;

            ego_std_mat_init(obj, &g_scene_root, &g_root_mat, (EgoVec *)fol, rot, node);
            obj->order = 0;
            p6_11798_c0b(&g_orbit_reverse_stream_parts[0], &g_effect_root, obj, g_particle_cfg, &g_particle_heap_mgr, 1);
        }

        work->scale = 1.0f;
        work->state = 10;
        work->pairIndex = 0;
    }
        /* fall through */
    case 10: /* Spawn three more follower pairs as the lead follower advances. */
        if (g_orbit_stream_positions[0][0].progress - work->previousProgress >= work->scale * 0.05f) {
            /* DEBT(REG): keep g_effect_root in $18 (s2) across both p6_11798 calls in case 10. */
            register void *pAA8 __asm__("$18");
            work->scale *= 0.9f;
            {
                s32 idx = work->pairIndex;
                OrbitFollower *f0 = &g_orbit_stream_positions[0][0];
                OrbitFollower *o40 = &g_orbit_stream_positions[0][1] + idx;
                EgoVec *o30 = &g_orbit_stream_scales[0][1] + idx;
                void *a88 = &g_scene_root;
                EgoStdMat *oE7 = &g_orbit_stream_mats[0][1] + idx;
                EgoNdPart *o100;
                EgoIVec *rot;

                {
                    float prog = f0->progress;
                    rot = &g_orbit_stream_rots[0];
                    /* DEBT(ORDER): delay o100 (idx << 8) until f0->progress loads so high(g_scene_root) precedes high(g_orbit_stream_parts+256) and mult1 stays in $4. */
                    __asm__("" : "+r"(idx) : "f"(prog));
                    work->previousProgress = prog;
                    o100 = &g_orbit_stream_parts[0][1] + idx;
                }

                ego_vec_init(o30, a88);
                o30->v.x = 1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                {
                    /* DEBT(REG): keep &g_orbit_circle in $5 (a1) for pair 1 attach without shifting o40/oE7 regs. */
                    register OrbitNode *b1 __asm__("$5") = &g_orbit_circle;
                    p6_7fb0(o40, &g_scene_root, b1);
                }
                o40->step = g_orbit_stream_positions[0][0].step;
                o40->multiplier = g_orbit_stream_positions[0][0].multiplier;

                p6_e7c0_c10(oE7, &g_scene_root, &g_root_mat, o40, rot, o30);
                oE7->order = 0;
                pAA8 = &g_effect_root;
                ego_part_init(o100, pAA8, oE7, g_particle_cfg, &g_particle_heap_mgr, g_orbit_follower_particle_ids[work->pairIndex]);
            }
            {
                s32 idx = work->pairIndex;
                OrbitFollower *f1 = &g_orbit_stream_positions[1][0];
                OrbitFollower *o40 = &g_orbit_stream_positions[1][idx + 1];
                EgoNdPart *o100 = &g_orbit_stream_parts[1][idx + 1];
                EgoVec *o30 = &g_orbit_stream_scales[1][idx + 1];
                EgoStdMat *oE7 = &g_orbit_stream_mats[1][idx + 1];

                ego_vec_init(o30, &g_scene_root);
                o30->v.x = -1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                p6_7fb0(o40, &g_scene_root, &g_orbit_circle);
                o40->step = f1->step;
                o40->multiplier = f1->multiplier;

                p6_e7c0_c10b(oE7, &g_scene_root, &g_root_mat, o40, &g_orbit_reverse_stream_rot, o30);
                oE7->order = 0;
                ego_part_init(o100, pAA8, oE7, g_particle_cfg, &g_particle_heap_mgr, g_orbit_follower_particle_ids[work->pairIndex]);
            }

            if (++work->pairIndex >= 3) {
                work->state++;
            }
        }
        break;
    case 11: /* Once the lead follower slows down, accelerate all followers to converge. */
        if (g_orbit_stream_positions[0][0].step <= 0.005f) {
            s32 i;
            OrbitFollower *f = &g_orbit_stream_positions[0][0];
            OrbitFollower *g = &g_orbit_stream_positions[1][0];
            for (i = 0; i < 4; i++, f++, g++) {
                g->multiplier = 1.17f;
                f->multiplier = 1.17f;
            }
            work->state = 50;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 50: /* Final flash/impact burst and tear-down of all eight orbit part objects. */
        if (1.0f <= g_orbit_stream_positions[0][0].progress) {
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

            MsSetDamage(g_caster_id, -5, 0);
            e0 = &g_hit_part_vecs[0];
            orbit = &g_orbit_circle;
            p2ca0 = &g_target_ego_chr;
            p3fa0 = &g_hit_part_mat;
            p4af0 = &g_hit_part;
            p42f0 = p4af0 - 8;

            ego_vec_init(e0, &g_scene_root);
            e1 = e0 + 1;
            call_9270(p2ca0, &e0->v);
            sceVu0Normalize(vec, orbit->axisX);
            sceVu0ScaleVector(vec, vec, 5.0f);
            sceVu0AddVector(&e0->v.x, &e0->v.x, vec);
            e0->v.w = 1.0f;

            ego_vec_init(e1, &g_scene_root);
            e1->v.x = 1.0f;
            e1->v.y = 1.0f;
            e1->v.z = 1.0f;
            e1->v.w = 0.1f;

            ego_std_mat_init(p3fa0, &g_scene_root, &g_root_mat, e0, &g_root_rot, e1);
            p3fa0->order = 1;
            call_part_50(p4af0, &g_effect_root, p3fa0, g_particle_cfg, &g_particle_heap_mgr, 2);
            p4e78 = &g_hit_se;
            ego_se_init(p4e78, &g_scene_root, p3fa0, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(p4e78, 0);
            TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));

            for (i = 0; i < 8; i++, p42f0++) {
                ego_part_free(p42f0);
                ego_part_stop(p42f0);
            }
            work->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(task->task);
        break;
    }
    work->frames++;
    work->ticks++;
}
