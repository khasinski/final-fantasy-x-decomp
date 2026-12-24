#include "common.h"
#include "ffx/oef2.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0_overlay.h"
#include "scene.h"
#include "ego_trail.h"
#include "scene_translation.h"

/* One object pointer is sent with free, detach and unlink. */
typedef union {
    EgoNdPart *particle;
    EgoVec *offset;
    EgoIVec *rotation;
    EgoTask *task;
} AnimaObjectArg;

typedef struct {
    void *a;
    void *b;
    void *c;
    s16 d;
    s16 e;
    void *f;
} Msg9640;

extern EgoVec D_01B00860;
extern u8 g_ego_unit_scale_vec[];
extern s32 D_01B00B18;
extern u8 g_above_anima_pos_vec[];
extern u8 g_anima_bone_mat[];
extern EgoDttTail g_prop_trails[];
extern u8 g_prop_trail_history_bufs[][1024];
extern EgoVecStk g_prop_trail_histories[];
extern EgoSumVec g_prop_trail_sum_pos[];
extern EgoVec g_prop_trail_local_pos[];
extern EgoRtPos g_prop_trail_pos[];
extern void *g_prop_pos_base;
extern void *g_prop_parent_mat;
extern u8 g_prop_world_pos[];
extern u8 g_opening_se[];
extern EgoSe g_prop_landing_se, g_prop_rise_se;

extern struct Chr *AtelGetCharHandleFromBindPC(s32);
extern void Ch_GetPos(void *, float *, float *, float *);
extern void Ch_ResetMotion(void *);
extern s32 Ch_SetHideEvent(void *, s32);
extern void Ch_MotionSetHokan(void *, s32);
extern signed char Ch_GetWaitMotion(void *);
extern s32 op_oef2_sound_cue_check(s32);
struct Oef2Hdr;

extern void EgoVecStk_detach(void *);
extern void EgoVecStk_init(void *);
extern void EgoDttTail_detach(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoChr_init(void *);
extern void EgoVec_detach_thunk(void *);
extern void EgoAddVec_init(void *);
extern void EgoAddVec_detach_thunk(void *);
extern void EgoSumVec_init(void *);
extern void EgoSumVec_detach_thunk(void *);
extern void EgoRtPos_init(void *);
extern void EgoRtPos_detach_thunk(void *);
extern void EgoAddIVec_init(void *);
extern void EgoAddIVec_detach_thunk(void *);
extern void EgoStdMat_init(void *);
extern void EgoOmd_init(void *);
extern void EgoOmd_detach_thunk(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoNdPart_free(void *);
extern void EgoListItm_unlink(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL1(EgoVec_detach_thunk)
DEF_CALL1(EgoSumVec_detach_thunk)
DEF_CALL1(EgoRtPos_detach_thunk)
DEF_CALL1(EgoVecStk_detach)
DEF_CALL1(EgoDttTail_detach)
DEF_CALL1(EgoOmd_detach_thunk)
DEF_CALL2(EgoChr_set_clip_thunk)
DEF_CALL2(EgoChr_set_org_mtx_thunk)
DEF_CALL2(EgoChr_play_motion_thunk)
DEF_CALL2(func_01B0F5A0)
DEF_CALL2(EgoAddVec_init)
DEF_CALL2(func_01B11310)
DEF_CALL2(EgoAddIVec_init)
DEF_CALL2(EgoSe_start_thunk)
DEF_CALL4(EgoSumVec_init)
DEF_CALL4(EgoRtPos_init)
DEF_CALL4(EgoOmd_init)
DEF_CALL6(EgoStdMat_init)
DEF_CALL6(EgoSe_init)
DEF_CALL6(EgoNdPart_init)

static __inline__ void call_EgoChr_init(void *a, void *b, s32 c, u8 d)
{
    CharacterNodeInit m;
    m.characterId = c;
    m.flags = d;
    m.object = a;
    m.parent = b;
    EgoChr_init(&m);
}

static __inline__ void call_EgoVecStk_init(void *a, void *b, void *c, s16 d, s16 e, void *f)
{
    Msg9640 m;
    m.a = a;
    m.f = f;
    m.c = c;
    m.b = b;
    m.d = d;
    m.e = e;
    EgoVecStk_init(&m);
}

static __inline__ void call_EgoDttTail_init(void *a, void *b, void *c)
{
    EgoDttTailInit m;
    m.tail = a;
    m.history = c;
    m.parent = b;
    EgoDttTail_init(&m);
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
        call_EgoSe_init(g_opening_se, &D_01B00B20, D_01B00DE0, &D_01B00860, g_model_se_oef2, 0);
        call_EgoSe_start_thunk(g_opening_se, 0);
        call_func_01B0F5A0(&w->actorPosition, &D_01B00B20);
        Ch_GetPos(AtelGetCharHandleFromBindPC(22), &w->actorPosition.v.x, &w->actorPosition.v.y, &w->actorPosition.v.z);
        w->actorPosition.v.w = 1.0f;
        call_func_01B0F5A0(&w->actorScale, &D_01B00B20);
        w->actorScale.v.x = 1.0f;
        w->actorScale.v.y = 1.0f;
        w->actorScale.v.z = 1.0f;
        w->actorScale.v.w = 1.0f;
        call_EgoStdMat_init(&w->actorTransform, &D_01B00B20, D_01B008F0, &w->actorPosition, g_root_rot, &w->actorScale);
        call_EgoNdPart_init(&w->actorParticles, D_01B00B40, &w->actorTransform, g_particle_cfg, &g_particle_heap_mgr, (void *)5);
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
        call_func_01B0F5A0(&w->eventPosition, &D_01B00B20);
        sceVu0CopyVector(&w->eventPosition.v, g_above_anima_pos_vec);
        call_func_01B0F5A0(&w->eventScale, &D_01B00B20);
        w->eventScale.v.x = 1.0f;
        w->eventScale.v.w = 0.9f;
        w->eventScale.v.y = 1.0f;
        w->eventScale.v.z = 1.0f;
        call_EgoStdMat_init(&w->eventTransform, &D_01B00B20, D_01B008F0, &w->eventPosition, g_root_rot, &w->eventScale);
        call_EgoNdPart_init(&w->eventParticles, D_01B00B40, &w->eventTransform, g_particle_cfg, &g_particle_heap_mgr, (void *)4);
        D_01B00B18 = 90;
        w->state++;

    case 91:
        if (w->time < 2.2f) {
            break;
        }
        {
            call_EgoChr_init(&g_ego_chrs[1], &D_01B00B20, 21, 1);
            Ch_ResetMotion(g_ego_chrs[1].chr);
            call_EgoChr_set_clip_thunk(&g_ego_chrs[1], 0);
            call_EgoChr_set_org_mtx_thunk(&g_ego_chrs[1], &D_01B01FC0);
            Ch_SetHideEvent(g_ego_chrs[1].chr, 0);
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1002);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            call_EgoAddIVec_init(&w->rotationStep, &g_prop_rot);
            w->rotationStep.v.x = 0;
            w->rotationStep.v.y = 1024;
            w->rotationStep.v.z = 0;
            call_EgoAddVec_init(&w->offsetStep, &g_prop_pos_offset);
            w->offsetStep.v.x = 0.0f;
            w->offsetStep.v.z = 0.0f;
            w->offsetStep.v.w = 0.0f;
            w->offsetStep.v.y = 3.0f;
            call_EgoAddVec_init(&w->offsetAcceleration, &w->offsetStep);
            w->offsetAcceleration.v.y = 0.45000002f;
            w->offsetAcceleration.v.x = 0.0f;
            w->offsetAcceleration.v.z = 0.0f;
            w->offsetAcceleration.v.w = 0.0f;
            for (i = 0; i < 2; i++) {
                call_func_01B0F5A0(&g_prop_trail_local_pos[i], &D_01B00B20);
                g_prop_trail_local_pos[i].v.y = 81250.0f;
                g_prop_trail_local_pos[i].v.w = 1.0f;
                call_EgoSumVec_init(&g_prop_trail_sum_pos[i], &D_01B00B20, &g_prop_trail_local_pos[i], g_prop_pos);
                call_EgoRtPos_init(&g_prop_trail_pos[i], &D_01B00B20, &g_prop_trail_local_pos[i], &D_01B01FC0);
                call_EgoVecStk_init(&g_prop_trail_histories[i], &D_01B00B20, g_prop_trail_history_bufs[i], 64, 16, &g_prop_trail_pos[i]);
                call_EgoDttTail_init(&g_prop_trails[i], D_01B00B40, &g_prop_trail_histories[i]);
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

            call_func_01B0F5A0(&w->positions[w->index], &D_01B00B20);
            sceVu0CopyVector(&w->positions[w->index].v, g_prop_world_pos);
            w->positions[w->index].v.y += 320.0f;
            call_func_01B0F5A0(&w->scales[w->index], &D_01B00B20);
            sceVu0CopyVector(&w->scales[w->index].v, g_ego_unit_scale_vec);
            w->scales[w->index].v.y = 2.0f;
            w->scales[w->index].v.w = 0.0f;
            call_func_01B11310(&w->rotations[w->index], &D_01B00B20);
            w->rotations[w->index].v.x = 0x8000;
            w->rotations[w->index].v.y = r & 0xFFFF;
            w->rotations[w->index].v.z = 0;
            call_EgoAddIVec_init(&w->rotationSteps[w->index], &w->rotations[w->index]);
            w->rotationSteps[w->index].v.x = 0;
            w->rotationSteps[w->index].v.y = (r & 0x400) + 512;
            w->rotationSteps[w->index].v.z = 0;
            call_EgoAddVec_init(&w->scaleSteps[w->index], &w->scales[w->index]);
            sceVu0CopyVector(&w->scaleSteps[w->index].v, &D_01B00860.v);
            w->scaleSteps[w->index].v.w = (frnd() - 0.99f) * 0.0004f + 0.0001f;
            call_EgoStdMat_init(&w->transforms[w->index], &D_01B00B20, D_01B008F0, &w->positions[w->index], &w->rotations[w->index], &w->scales[w->index]);
            call_EgoOmd_init(&w->models[w->index], D_01B00B40, &w->transforms[w->index], op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_MODELS, 0));
            w->models[w->index].alpha = 64;
            w->timer = 0.0f;
            w->index++;
        }
        if (Ch_GetWaitMotion(g_ego_chrs[1].chr)) {
            break;
        }
        {
            D_01B00B18 = 10;
            {
                float *dst = &g_prop_pos_offset.v.x;
                float *src = &D_01B00860.v.x;

                VU0_6C38_COPY_XYZ(dst, src);
            }
            g_prop_pos_offset.v.y += -200.0f;
            g_prop_pos_base = &D_01B00860;
            g_prop_parent_mat = D_01B00DE0;
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1003);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            for (i = 0; i < 4; i++) {
                call_EgoOmd_detach_thunk(&w->models[i]);
            }
            for (i = 0; i < 2; i++) {
                call_EgoVec_detach_thunk(&g_prop_trail_local_pos[i]);
                call_EgoSumVec_detach_thunk(&g_prop_trail_sum_pos[i]);
                call_EgoRtPos_detach_thunk(&g_prop_trail_pos[i]);
                call_EgoVecStk_detach(&g_prop_trail_histories[i]);
                call_EgoDttTail_detach(&g_prop_trails[i]);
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
            AnimaObjectArg m56;

            g_prop_pos_offset.v.y = 0.0f;
            w->offsetAcceleration.v.y = 0.0f;
            w->offsetStep.v.y = 0.0f;
            sceVu0CopyVector(&w->eventPosition.v, &g_anima_start_pos);
            w->eventPosition.v.y -= 0.1f;
            w->eventScale.v.w = 0.2f;
            m56.particle = &w->eventParticles;
            EgoNdPart_free(&m56);
            call_EgoNdPart_init(&w->eventParticles, D_01B00B40, &w->eventTransform, g_particle_cfg, &g_particle_heap_mgr, (void *)1);
            call_EgoSe_init(&g_prop_landing_se, &D_01B00B20, &w->eventTransform, &D_01B00860, g_model_se_oef2, (void *)1);
            g_prop_landing_se.flags |= 6;
            call_EgoSe_start_thunk(&g_prop_landing_se, 0);
            D_01B00B18 = 100;
            w->state++;
        }
        break;

    case 32:
        if (w->rotationStep.v.y >= 0) {
            w->rotationStep.v.y -= 64;
            break;
        }
        if (Ch_GetWaitMotion(g_ego_chrs[1].chr)) {
            break;
        }
        {
            AnimaObjectArg m60;

            m60.rotation = &w->rotationStep;
            EgoAddIVec_detach_thunk(&m60);
            g_prop_pos_offset.v.y -= g_anima_scale.v.y * 150.0f;
            w->offsetStep.v.y = 0.0f;
            w->offsetAcceleration.v.y = -0.009f;
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1000);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            call_EgoSe_init(&g_prop_rise_se, &D_01B00B20, &w->eventTransform, &D_01B00860, g_model_se_oef2, (void *)2);
            g_prop_rise_se.flags |= 6;
            call_EgoSe_start_thunk(&g_prop_rise_se, 0);
            D_01B00B18 = 20;
            w->state = 40;
            w->timer = 0.0f;
        }
        break;

    case 40:
        if (w->timer < 1.6f) {
            break;
        }
        {
            AnimaObjectArg m64;
            AnimaObjectArg m68;

            m64.offset = &w->offsetAcceleration;
            EgoAddVec_detach_thunk(&m64);
            w->offsetStep.v.y = -0.7f;
            m68.particle = &w->eventParticles;
            EgoNdPart_free(&m68);
            call_EgoNdPart_init(&w->eventParticles, D_01B00B40, &w->eventTransform, g_particle_cfg, &g_particle_heap_mgr, (void *)3);
            w->state = 50;
        }

    case 50:
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        w->state = 200;
        break;

    case 200:
        Ch_SetHideEvent(g_ego_chrs[0].chr, 0);
        call_EgoChr_play_motion_thunk(&g_ego_chrs[0], (void *)0x3007105A);
        Ch_MotionSetHokan(g_ego_chrs[0].chr, 0);
        w->state++;
        w->frames = 0;
        w->timer = 0.0f;
        break;

    case 201:
        if (w->frames < 2) {
            break;
        }
        D_01B00B18 = 60;
        w->state = 202;
        break;

    case 202:
        {
            AnimaObjectArg m72;

            call_EgoStdMat_init(g_anima_bone_mat, &D_01B00B20, D_01B008F0, D_01B022F0, &g_anima_rot, D_01B00890);
            w->offsetStep.v.y = 0.0f;
            {
                EgoVec *d = &g_prop_pos_offset;

                g_prop_parent_mat = (void *)g_anima_bone_mat;
                g_prop_rot.v.y = 0;
                d->v.x = g_anima_scale.v.x + g_anima_scale.v.x;
                d->v.z = g_anima_scale.v.z * 15.0f;
                g_prop_pos_base = &D_01B00860;
                d->v.y = g_anima_scale.v.y * -317.0f;
            }
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1001);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            w->eventScale.v.w = 0.35f;
            m72.particle = &w->eventParticles;
            EgoNdPart_free(&m72);
            call_EgoNdPart_init(&w->eventParticles, D_01B00B40, &w->eventTransform, g_particle_cfg, &g_particle_heap_mgr, (void *)2);
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 12, 12, 2);
            w->state++;
        }

    case 203:
        if (w->timer < 2.0f) {
            break;
        }
        D_01B00B18 = 70;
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
        D_01B00B18 = 80;
        w->state++;

    case 72:
        if (Ch_GetWaitMotion(g_ego_chrs[0].chr)) {
            break;
        }
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        call_EgoChr_play_motion_thunk(&g_ego_chrs[0], (void *)0x3007105B);
        Ch_MotionSetHokan(g_ego_chrs[0].chr, 0);
        D_01B00B18 = 110;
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
        {
            AnimaObjectArg m76;

            D_01B00B18 = 10000;
            m76.task = arg->task;
            EgoListItm_unlink(&m76);
        }
        break;
    }
}
