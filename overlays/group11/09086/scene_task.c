#include "common.h"
#include "ffx/oef2.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"
#include "shared/draw/vu0_overlay.h"
#include "scene.h"
#include "shared/ego/objects.h"
#include "shared/ego/trail.h"
#include "shared/task/scene_translation.h"

extern EgoVec g_root_pos;
extern u8 g_ego_unit_scale_vec[];
extern s32 g_camera_state;
extern u8 g_above_anima_pos_vec[];
extern EgoStdMat g_anima_bone_mat;
extern EgoDttTail g_prop_trails[];
extern u8 g_prop_trail_history_bufs[][1024];
extern EgoVecStk g_prop_trail_histories[];
extern EgoSumVec g_prop_trail_sum_pos[];
extern EgoVec g_prop_trail_local_pos[];
extern EgoRtPos g_prop_trail_pos[];
extern void *g_prop_parent_mat;
extern u8 g_prop_world_pos[];
extern EgoSe g_opening_se;
extern EgoSe g_prop_landing_se, g_prop_rise_se;

extern struct Chr *AtelGetCharHandleFromBindPC(s32);
extern void Ch_GetPos(void *, float *, float *, float *);
extern void Ch_ResetMotion(void *);
extern s32 Ch_SetHideEvent(void *, s32);
extern void Ch_MotionSetHokan(void *, s32);
extern signed char Ch_GetWaitMotion(void *);
extern s32 op_oef2_sound_cue_check(s32);
struct Oef2Hdr;

extern void EgoChr_play_motion_thunk(void *);
extern void EgoAddVec_init(void *);
extern void EgoAddVec_detach_thunk(void *);
extern void EgoRtPos_init(void *);
extern void EgoRtPos_detach_thunk(void *);
extern void EgoAddIVec_detach_thunk(void *);

/* Takes the object in a union, as the original does: its store may then not change places with others. */
typedef union {
    void *object;
    s32 word;
} ObjectRef;

static __inline__ void free_particles(EgoNdPart *part)
{
    ObjectRef m[1];
    m[0].object = part;
    EgoNdPart_free(m);
}

static __inline__ void ego_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

static __inline__ void ego_add_vec_init(EgoVec *step, EgoVec *target)
{
    struct { EgoVec *step; EgoVec *target; } m;
    m.step = step;
    m.target = target;
    EgoAddVec_init(&m);
}

static __inline__ void ego_add_vec_detach(EgoVec *step)
{
    EgoVec *m = step;
    EgoAddVec_detach_thunk(&m);
}

static __inline__ void ego_add_ivec_detach(EgoIVec *step)
{
    EgoIVec *m = step;
    EgoAddIVec_detach_thunk(&m);
}

static __inline__ void ego_rt_pos_init(EgoRtPos *pos, EgoNode *parent, EgoVec *local, EgoStdMat *mat)
{
    EgoRtPosInit m;
    m.object = pos;
    m.parent = parent;
    m.local = local;
    m.source = mat;
    EgoRtPos_init(&m);
}

static __inline__ void ego_rt_pos_detach(EgoRtPos *pos)
{
    EgoRtPos *m = pos;
    EgoRtPos_detach_thunk(&m);
}

/* Tier 1.5: dst.xyz = src.xyz through vf1/vf2, dst.w kept. */
#define VU0_6C38_COPY_XYZ(dst, src) \
    OVL_COPY_XYZ(dst, src)

void anima_summon_event_scene_task(EgoTaskCall *arg)
{
    AnimaScene *w = arg->context;
    s32 i;
    float t;
    float u;
    s32 n;

    t = w->time + (1.0f / 30.0f);
    u = w->timer + (1.0f / 30.0f);
    n = w->frames + 1;
    w->time = t;
    w->timer = u;
    w->frames = n;

again:
    switch (w->state) {
    case 0:
        w->state = 100;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 100:
        ego_se_init(&g_opening_se, &g_scene_root, &g_scene_origin_pos_mat, &g_root_pos, g_model_se_oef2, 0);
        ego_se_start(&g_opening_se, 0);
        ego_vec_init(&w->actorPosition, &g_scene_root);
        Ch_GetPos(AtelGetCharHandleFromBindPC(22), &w->actorPosition.v.x, &w->actorPosition.v.y, &w->actorPosition.v.z);
        w->actorPosition.v.w = 1.0f;
        ego_vec_init(&w->actorScale, &g_scene_root);
        w->actorScale.v.x = 1.0f;
        w->actorScale.v.y = 1.0f;
        w->actorScale.v.z = 1.0f;
        w->actorScale.v.w = 1.0f;
        ego_std_mat_init(&w->actorTransform, &g_scene_root, &g_root_mat, &w->actorPosition, &g_root_rot, &w->actorScale);
        ego_part_init(&w->actorParticles, &g_effect_root, &w->actorTransform, (EgoPartRes *)g_particle_cfg, &g_particle_heap_mgr, 5);
        w->frames = 0;
        w->state++;
        break;

    case 101:
        if (w->frames < 25) {
            break;
        }
        TkSetVibrateStream(7, 1, op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_VIBRATIONS, 0));
        w->state++;
        break;

    case 102:
        if (w->frames < 85) {
            break;
        }
        w->time = 0.0f;
        w->state = 90;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 90:
        ego_vec_init(&w->eventPosition, &g_scene_root);
        sceVu0CopyVector(&w->eventPosition.v, g_above_anima_pos_vec);
        ego_vec_init(&w->eventScale, &g_scene_root);
        w->eventScale.v.x = 1.0f;
        w->eventScale.v.w = 0.9f;
        w->eventScale.v.y = 1.0f;
        w->eventScale.v.z = 1.0f;
        ego_std_mat_init(&w->eventTransform, &g_scene_root, &g_root_mat, &w->eventPosition, &g_root_rot, &w->eventScale);
        ego_part_init(&w->eventParticles, &g_effect_root, &w->eventTransform, (EgoPartRes *)g_particle_cfg, &g_particle_heap_mgr, 4);
        g_camera_state = 90;
        w->state++;

    case 91:
        if (w->time < 2.2f) {
            break;
        }
        {
            ego_chr_init(&g_ego_chrs[1], &g_scene_root, 21, 1);
            Ch_ResetMotion((void *)g_ego_chrs[1].chr);
            ego_chr_set_clip(&g_ego_chrs[1], 0);
            ego_chr_set_org_mtx(&g_ego_chrs[1], &g_prop_mat);
            Ch_SetHideEvent((void *)g_ego_chrs[1].chr, 0);
            ego_chr_play_motion(&g_ego_chrs[1], 0x300F1002);
            Ch_MotionSetHokan((void *)g_ego_chrs[1].chr, 0);
            ego_add_ivec_init(&w->rotationStep, &g_prop_rot);
            w->rotationStep.v.x = 0;
            w->rotationStep.v.y = 1024;
            w->rotationStep.v.z = 0;
            ego_add_vec_init(&w->offsetStep, &g_prop_pos_offset);
            w->offsetStep.v.x = 0.0f;
            w->offsetStep.v.z = 0.0f;
            w->offsetStep.v.w = 0.0f;
            w->offsetStep.v.y = 3.0f;
            ego_add_vec_init(&w->offsetAcceleration, &w->offsetStep);
            w->offsetAcceleration.v.y = 0.45000002f;
            w->offsetAcceleration.v.x = 0.0f;
            w->offsetAcceleration.v.z = 0.0f;
            w->offsetAcceleration.v.w = 0.0f;
            for (i = 0; i < 2; i++) {
                ego_vec_init(&g_prop_trail_local_pos[i], &g_scene_root);
                g_prop_trail_local_pos[i].v.y = 81250.0f;
                g_prop_trail_local_pos[i].v.w = 1.0f;
                ego_sum_vec_init(&g_prop_trail_sum_pos[i], &g_scene_root, &g_prop_trail_local_pos[i], &g_prop_pos.base);
                ego_rt_pos_init(&g_prop_trail_pos[i], &g_scene_root, &g_prop_trail_local_pos[i], &g_prop_mat);
                ego_vec_stk_init(&g_prop_trail_histories[i], &g_scene_root, g_prop_trail_history_bufs[i], 64, 16, &g_prop_trail_pos[i].node);
                ego_dtt_tail_init(&g_prop_trails[i], &g_effect_root, &g_prop_trail_histories[i]);
                g_prop_trails[i].priority = i * 3 + 4;
            }
            g_prop_trail_local_pos[0].v.x = -6000.0f;
            g_prop_trail_local_pos[0].v.z = 3000.0f;
            g_prop_trail_local_pos[1].v.x = 4000.0f;
            g_prop_trail_local_pos[1].v.z = 0.0f;
            w->state = 20;
            w->index = 0;
            w->frames = 0;
            w->timer = 0.0f;
        }

    case 20:
        if (w->index < 4 && w->timer >= 0.17f) {
            u32 r = MsRnd();

            ego_vec_init(&w->positions[w->index], &g_scene_root);
            sceVu0CopyVector(&w->positions[w->index].v, g_prop_world_pos);
            w->positions[w->index].v.y += 320.0f;
            ego_vec_init(&w->scales[w->index], &g_scene_root);
            sceVu0CopyVector(&w->scales[w->index].v, g_ego_unit_scale_vec);
            w->scales[w->index].v.y = 2.0f;
            w->scales[w->index].v.w = 0.0f;
            ego_ivec_init(&w->rotations[w->index], &g_scene_root);
            w->rotations[w->index].v.x = 0x8000;
            w->rotations[w->index].v.y = r & 0xFFFF;
            w->rotations[w->index].v.z = 0;
            ego_add_ivec_init(&w->rotationSteps[w->index], &w->rotations[w->index]);
            w->rotationSteps[w->index].v.x = 0;
            w->rotationSteps[w->index].v.y = (r & 0x400) + 512;
            w->rotationSteps[w->index].v.z = 0;
            ego_add_vec_init(&w->scaleSteps[w->index], &w->scales[w->index]);
            sceVu0CopyVector(&w->scaleSteps[w->index].v, &g_root_pos.v);
            w->scaleSteps[w->index].v.w = (frnd() - 0.99f) * 0.0004f + 0.0001f;
            ego_std_mat_init(&w->transforms[w->index], &g_scene_root, &g_root_mat, &w->positions[w->index], &w->rotations[w->index], &w->scales[w->index]);
            ego_omd_init(&w->models[w->index], &g_effect_root, &w->transforms[w->index], op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_MODELS, 0));
            w->models[w->index].alpha = 64;
            w->timer = 0.0f;
            w->index++;
        }
        if (Ch_GetWaitMotion((void *)g_ego_chrs[1].chr)) {
            break;
        }
        {
            g_camera_state = 10;
            {
                float *dst = &g_prop_pos_offset.v.x;
                float *src = &g_root_pos.v.x;

                VU0_6C38_COPY_XYZ(dst, src);
            }
            g_prop_pos_offset.v.y += -200.0f;
            g_prop_pos.b = &g_root_pos;
            g_prop_parent_mat = &g_scene_origin_pos_mat;
            ego_chr_play_motion(&g_ego_chrs[1], 0x300F1003);
            Ch_MotionSetHokan((void *)g_ego_chrs[1].chr, 0);
            for (i = 0; i < 4; i++) {
                ego_omd_detach_thunk(&w->models[i]);
            }
            for (i = 0; i < 2; i++) {
                ego_vec_detach(&g_prop_trail_local_pos[i]);
                ego_sum_vec_detach(&g_prop_trail_sum_pos[i]);
                ego_rt_pos_detach(&g_prop_trail_pos[i]);
                ego_vec_stk_detach(&g_prop_trail_histories[i]);
                ego_dtt_tail_detach(&g_prop_trails[i]);
            }
            w->timer = 0.0f;
            w->frames = 0;
            w->state = 30;
        }
        break;

    case 30:
        w->state = 31;
        break;

    case 31:
        if (g_anima_pos.v.y <= g_prop_pos_offset.v.y) {
            g_prop_pos_offset.v.y = 0.0f;
            w->offsetAcceleration.v.y = 0.0f;
            w->offsetStep.v.y = 0.0f;
            sceVu0CopyVector(&w->eventPosition.v, &g_anima_start_pos);
            w->eventPosition.v.y -= 0.1f;
            w->eventScale.v.w = 0.2f;
            free_particles(&w->eventParticles);
            ego_part_init(&w->eventParticles, &g_effect_root, &w->eventTransform, (EgoPartRes *)g_particle_cfg, &g_particle_heap_mgr, 1);
            ego_se_init(&g_prop_landing_se, &g_scene_root, &w->eventTransform, &g_root_pos, g_model_se_oef2, 1);
            g_prop_landing_se.flags |= 6;
            ego_se_start(&g_prop_landing_se, 0);
            g_camera_state = 100;
            w->state++;
        }
        break;

    case 32:
        if (w->rotationStep.v.y >= 0) {
            w->rotationStep.v.y -= 64;
            break;
        }
        if (Ch_GetWaitMotion((void *)g_ego_chrs[1].chr)) {
            break;
        }
        {
            ego_add_ivec_detach(&w->rotationStep);
            g_prop_pos_offset.v.y -= g_anima_scale.v.y * 150.0f;
            w->offsetStep.v.y = 0.0f;
            w->offsetAcceleration.v.y = -0.009f;
            ego_chr_play_motion(&g_ego_chrs[1], 0x300F1000);
            Ch_MotionSetHokan((void *)g_ego_chrs[1].chr, 0);
            ego_se_init(&g_prop_rise_se, &g_scene_root, &w->eventTransform, &g_root_pos, g_model_se_oef2, 2);
            g_prop_rise_se.flags |= 6;
            ego_se_start(&g_prop_rise_se, 0);
            g_camera_state = 20;
            w->state = 40;
            w->timer = 0.0f;
        }
        break;

    case 40:
        if (w->timer < 1.6f) {
            break;
        }
        {
            ego_add_vec_detach(&w->offsetAcceleration);
            w->offsetStep.v.y = -0.7f;
            free_particles(&w->eventParticles);
            ego_part_init(&w->eventParticles, &g_effect_root, &w->eventTransform, (EgoPartRes *)g_particle_cfg, &g_particle_heap_mgr, 3);
            w->state = 50;
        }

    case 50:
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        w->state = 200;
        break;

    case 200:
        Ch_SetHideEvent((void *)g_ego_chrs[0].chr, 0);
        ego_chr_play_motion(&g_ego_chrs[0], 0x3007105A);
        Ch_MotionSetHokan((void *)g_ego_chrs[0].chr, 0);
        w->state++;
        w->frames = 0;
        w->timer = 0.0f;
        break;

    case 201:
        if (w->frames < 2) {
            break;
        }
        g_camera_state = 60;
        w->state = 202;
        break;

    case 202:
        {
            ego_std_mat_init(&g_anima_bone_mat, &g_scene_root, &g_root_mat, &g_anima_bone_pos.position, &g_anima_rot, &g_ego_unit_scale);
            w->offsetStep.v.y = 0.0f;
            {
                EgoVec *d = &g_prop_pos_offset;

                g_prop_parent_mat = &g_anima_bone_mat;
                g_prop_rot.v.y = 0;
                d->v.x = g_anima_scale.v.x + g_anima_scale.v.x;
                d->v.z = g_anima_scale.v.z * 15.0f;
                g_prop_pos.b = &g_root_pos;
                d->v.y = g_anima_scale.v.y * -317.0f;
            }
            ego_chr_play_motion(&g_ego_chrs[1], 0x300F1001);
            Ch_MotionSetHokan((void *)g_ego_chrs[1].chr, 0);
            w->eventScale.v.w = 0.35f;
            free_particles(&w->eventParticles);
            ego_part_init(&w->eventParticles, &g_effect_root, &w->eventTransform, (EgoPartRes *)g_particle_cfg, &g_particle_heap_mgr, 2);
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 12, 12, 2);
            w->state++;
        }

    case 203:
        if (w->timer < 2.0f) {
            break;
        }
        g_camera_state = 70;
        w->state++;

    case 204:
        if (w->timer < 4.3f) {
            break;
        }
        w->offsetStep.v.z = -0.4f;
        w->offsetStep.v.y = -1.0f;
        w->state = 70;
        break;

    case 70:
        w->state = 71;
        w->timer = 0.0f;

    case 71:
        g_camera_state = 80;
        w->state++;

    case 72:
        if (Ch_GetWaitMotion((void *)g_ego_chrs[0].chr)) {
            break;
        }
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        ego_chr_play_motion(&g_ego_chrs[0], 0x3007105B);
        Ch_MotionSetHokan((void *)g_ego_chrs[0].chr, 0);
        g_camera_state = 110;
        w->state = 80;
        break;

    case 80:
        w->state = 81;
        w->timer = 0.0f;

    case 81:
        if (w->timer < 4.0f) {
            break;
        }

    case 10000:
        g_camera_state = 10000;
        ego_task_unlink(arg->task);
        break;
    }
}
