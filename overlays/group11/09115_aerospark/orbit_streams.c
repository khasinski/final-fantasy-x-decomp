#include "ffx/oef2.h"
#include "shared/ego/task_and_control_init.h"
#include "orbit.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"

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
extern EgoStdMat g_orbit_stream_mats[2][4];
extern EgoStdMat g_hit_part_mat;
extern EgoNdPart g_orbit_stream_parts[2][4];
extern EgoNdPart g_hit_part;
extern OrbitFollower g_orbit_stream_positions[2][4];
extern EgoSe g_hit_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoChr_get_yaw16_thunk(void *);

static __inline__ void get_target_optpos17(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_optpos17_thunk(&m);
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

static __inline__ void get_caster_yaw16(void *chr, void *yaw)
{
    struct {
        void *chr;
        void *yaw;
    } msg;
    msg.yaw = yaw;
    msg.chr = chr;
    EgoChr_get_yaw16_thunk(&msg);
}

static __inline__ void init_orbit_follower(OrbitFollower *follower, void *parent, OrbitNode *basis)
{
    AttachFollower msg;
    msg.node = follower;
    msg.parent = parent;
    msg.basis = basis;
    EgoCirPos_init(&msg);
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
            EgoNdPart *part = &g_orbit_stream_parts[0][0];
            OrbitNode *orbit;

            ego_vec_init(node, &g_scene_root);
            node->v.x = 1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;
            node->v.w = 0.12f;

            ego_ivec_init(rot, &g_scene_root);
            orbit = &g_orbit_circle;
            get_caster_yaw16(&g_ego_chrs, &rot->v);
            rot->v.z = 0x1000;
            init_orbit_follower(fol, &g_scene_root, orbit);
            fol->step = 0.065f;
            fol->multiplier = 0.8f;

            ego_std_mat_init(obj, &g_scene_root, &g_root_mat, (EgoVec *)fol, rot, node);
            obj->order = 0;
            ego_part_init(part, &g_effect_root, obj, g_particle_cfg, &g_particle_heap_mgr, 1);
        }
        {
            EgoVec *node = &g_orbit_stream_scales[1][0];
            EgoIVec *rot = &g_orbit_stream_rots[1];
            OrbitFollower *fol = &g_orbit_stream_positions[1][0];
            EgoStdMat *obj = &g_orbit_stream_mats[1][0];
            EgoNdPart *part = &g_orbit_stream_parts[1][0];

            ego_vec_init(node, &g_scene_root);
            node->v.w = 0.12f;
            node->v.x = -1.0f;
            node->v.y = 1.0f;
            node->v.z = 1.0f;

            ego_ivec_init(rot, &g_scene_root);
            get_caster_yaw16(&g_ego_chrs, &rot->v);
            rot->v.z = -0x1000;

            init_orbit_follower(fol, &g_scene_root, &g_orbit_circle);
            fol->multiplier = 0.8f;
            fol->step = -0.065f;

            ego_std_mat_init(obj, &g_scene_root, &g_root_mat, (EgoVec *)fol, rot, node);
            obj->order = 0;
            ego_part_init(part, &g_effect_root, obj, g_particle_cfg, &g_particle_heap_mgr, 1);
        }

        work->scale = 1.0f;
        work->state = 10;
        work->pairIndex = 0;
    }
        /* fall through */
    case 10: /* Spawn three more follower pairs as the lead follower advances. */
        if (g_orbit_stream_positions[0][0].progress - work->previousProgress >= work->scale * 0.05f) {
            OrbitNode *orbit = &g_orbit_circle;
            work->scale *= 0.9f;
            {
                s32 idx = work->pairIndex;
                OrbitFollower *f0 = &g_orbit_stream_positions[0][0];
                OrbitFollower *o40 = &g_orbit_stream_positions[0][idx + 1];
                EgoNdPart *o100 = &g_orbit_stream_parts[0][idx + 1];
                EgoVec *o30 = &g_orbit_stream_scales[0][idx + 1];
                EgoStdMat *oE7 = &g_orbit_stream_mats[0][idx + 1];
                EgoIVec *rot = &g_orbit_stream_rots[0];
                work->previousProgress = f0->progress;

                ego_vec_init(o30, &g_scene_root);
                o30->v.x = 1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                init_orbit_follower(o40, &g_scene_root, orbit);
                o40->step = g_orbit_stream_positions[0][0].step;
                o40->multiplier = g_orbit_stream_positions[0][0].multiplier;

                ego_std_mat_init(oE7, &g_scene_root, &g_root_mat, (EgoVec *)o40, rot, o30);
                oE7->order = 0;
                ego_part_init(o100, &g_effect_root, oE7, g_particle_cfg, &g_particle_heap_mgr, g_orbit_follower_particle_ids[work->pairIndex]);
            }
            {
                s32 idx = work->pairIndex;
                OrbitFollower *f1 = &g_orbit_stream_positions[1][0];
                OrbitFollower *o40 = &g_orbit_stream_positions[1][idx + 1];
                EgoNdPart *o100 = &g_orbit_stream_parts[1][idx + 1];
                EgoVec *o30 = &g_orbit_stream_scales[1][idx + 1];
                EgoStdMat *oE7 = &g_orbit_stream_mats[1][idx + 1];
                EgoIVec *rot = &g_orbit_stream_rots[1];

                ego_vec_init(o30, &g_scene_root);
                o30->v.x = -1.0f;
                o30->v.y = 1.0f;
                o30->v.z = 1.0f;
                o30->v.w = work->scale * 0.12f;

                init_orbit_follower(o40, &g_scene_root, orbit);
                o40->step = f1->step;
                o40->multiplier = f1->multiplier;

                ego_std_mat_init(oE7, &g_scene_root, &g_root_mat, (EgoVec *)o40, rot, o30);
                oE7->order = 0;
                ego_part_init(o100, &g_effect_root, oE7, g_particle_cfg, &g_particle_heap_mgr, g_orbit_follower_particle_ids[work->pairIndex]);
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
            get_target_optpos17(p2ca0, &e0->v);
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
