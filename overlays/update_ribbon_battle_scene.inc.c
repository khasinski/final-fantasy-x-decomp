/* Scene update shared by overlays 09196 and 09577: the task that summons Anima. Each update advances both clocks and the
 * frame once. Sibling of overlays/group11/09086/ovl_09086_effect_sequence.c. */
#include "common.h"

/* The two containers link the runtime at different addresses; these labels must come before the headers that use them. */
extern void EgoVec_init(void *) __asm__(SYM_initNode);
extern void EgoVec_detach_thunk(void *) __asm__(SYM_closeNode);
extern void EgoIVec_init(void *) __asm__(SYM_initRotation);
extern void EgoStdMat_init(void *) __asm__(SYM_setupTransform);
extern void EgoStdMat_detach_thunk(void *) __asm__(SYM_unlinkTransform);
extern void EgoAddVec_init(void *) __asm__(SYM_driftLink);
extern void EgoAddVec_detach_thunk(void *) __asm__(SYM_unlinkDrift);
extern void EgoAddIVec_init(void *) __asm__(SYM_spinLink);
extern void EgoAddIVec_detach_thunk(void *) __asm__(SYM_unlinkSpin);
extern void EgoSumVec_init(void *) __asm__(SYM_linkA);
extern void EgoSumVec_detach_thunk(void *) __asm__(SYM_closeA);
extern void EgoRtPos_init(void *) __asm__(SYM_linkB);
extern void EgoRtPos_detach_thunk(void *) __asm__(SYM_closeB);
extern void EgoVecStk_init(void *) __asm__(SYM_initRibbon);
extern void EgoVecStk_detach(void *) __asm__(SYM_closeRibbon);
struct EgoDttTailInit;
extern void EgoDttTail_init(struct EgoDttTailInit *) __asm__(SYM_initPass);
extern void EgoDttTail_detach(void *) __asm__(SYM_closePass);
extern void EgoOmd_init(void *) __asm__(SYM_openDraw);
extern void EgoOmd_detach_thunk(void *) __asm__(SYM_closeDraw);
extern void EgoNdPart_init(void *) __asm__(SYM_makeEmitter);
extern void EgoNdPart_free(void *) __asm__(SYM_stopEmitter);
extern void EgoSe_init(void *) __asm__(SYM_initEffect);
extern void EgoSe_start_thunk(void *) __asm__(SYM_modeEffect);
extern void EgoChr_set_hide_thunk(void *) __asm__(SYM_startChild);
extern void EgoChr_detach_thunk(void *) __asm__(SYM_closeFirst);
extern void EgoChr_restore_thunk(void *) __asm__(SYM_closeSecond);
extern void EgoListItm_unlink(void *) __asm__(SYM_closeOwner);

#include "vu0_overlay.h"
#include "ego_objects.h"
#include "ego_trail.h"

enum { ANIMA_RINGS = 4, ANIMA_BURSTS = 8 };

typedef struct {
    EgoVec propVelocity;                /* 0x0000 added to g_prop_pos_offset */
    EgoVec propAcceleration;            /* 0x0030 added to propVelocity */
    EgoIVec propSpin;                   /* 0x0060 added to g_prop_rot */
    EgoVec ringPos[ANIMA_RINGS];        /* 0x0090 meshes that open one after the other above the prop */
    EgoVec ringScale[ANIMA_RINGS];      /* 0x0150 */
    EgoVec ringGrowth[ANIMA_RINGS];     /* 0x0210 added to ringScale */
    EgoIVec ringRot[ANIMA_RINGS];       /* 0x02D0 */
    EgoIVec ringSpin[ANIMA_RINGS];      /* 0x0390 added to ringRot */
    EgoStdMat ringMats[ANIMA_RINGS];    /* 0x0450 */
    EgoOmd ringMeshes[ANIMA_RINGS];     /* 0x0990 */
    EgoVec pairChrPos[2];               /* 0x0A30 */
    EgoVec pairChrVelocity[2];          /* 0x0A90 added to pairChrPos */
    EgoIVec pairChrRot[2];              /* 0x0AF0 */
    EgoNdPart smoke;                    /* 0x0B50 guess: the particles that change with every phase */
    EgoStdMat smokeMat;                 /* 0x0C50 */
    EgoVec smokePos;                    /* 0x0DA0 */
    EgoVec smokeScale;                  /* 0x0DD0 */
    EgoNdPart pairParts[2];             /* 0x0E00 */
    EgoStdMat pairMats[2];              /* 0x1000 */
    EgoVec pairPos;                     /* 0x12A0 */
    EgoVec pairScale;                   /* 0x12D0 */
    EgoNdPart burstParts[ANIMA_BURSTS]; /* 0x1300 */
    EgoStdMat burstMats[ANIMA_BURSTS];  /* 0x1B00 */
    EgoVec burstPos[ANIMA_BURSTS];      /* 0x2580 */
    EgoVec burstScale[ANIMA_BURSTS];    /* 0x2700 */
    EgoIVec burstRot[ANIMA_BURSTS];     /* 0x2880 */
    EgoTask task;                       /* 0x2A00 */
    u32 state;                          /* 0x2A18 */
    float elapsed;                      /* 0x2A1C */
    float phaseTime;                    /* 0x2A20 */
    s32 count;                          /* 0x2A24 rings opened, then bursts left */
    s32 frame;                          /* 0x2A28 */
} Scene;

#if defined(__R5900__)
typedef char SceneLayout[offsetof(Scene, smokeMat) == 0xC50 && offsetof(Scene, burstPos) == 0x2580 && offsetof(Scene, state) == 0x2A18 ? 1 : -1];
#endif

extern s32 g_camera_state __asm__(SYM_phase);
extern struct Oef2Hdr *g_effect_oef2 __asm__("D_01B00730");
extern struct Oef2Hdr *g_model_se_oef2 __asm__("D_01B00734");
extern s32 g_caster_id __asm__(SYM_character);
extern u8 g_target_id __asm__("D_01B00748");
extern Chr *g_caster_chr __asm__("D_01B02410");
extern Chr *g_prop_chr __asm__(SYM_leadActor);          /* model 0x300F */
extern Chr *g_prop_pair_chrs[2] __asm__(SYM_actors);    /* model 0x3010 */
extern EgoNode g_scene_root __asm__(SYM_resource);
extern EgoNode g_effect_root __asm__(SYM_emitterManager);
extern struct HeapMgr g_particle_heap_mgr __asm__(SYM_emitterTable);
extern EgoPartRes *g_particle_cfg __asm__(SYM_emitterResource);
extern EgoVec g_root_pos __asm__("D_01B00860");
extern EgoVec g_ego_unit_scale __asm__("D_01B00890");
extern EgoFloat4 g_ego_unit_scale_v __asm__("D_01B008B0"); /* g_ego_unit_scale.v */
extern EgoIVec g_root_rot __asm__("D_01B008C0");
extern EgoStdMat g_root_mat __asm__("D_01B008F0");
extern EgoFloat4 g_caster_btl_pos __asm__("D_01B00BC0");
extern EgoFloat4 g_above_caster_pos_v __asm__("D_01B00E00"); /* g_above_caster_pos.v */
extern EgoVec g_scene_origin_pos __asm__("D_01B00E10");
extern EgoStdMat g_scene_origin_pos_mat __asm__("D_01B00E40");
extern EgoStdMat g_prop_pair_origin_mats[2] __asm__("D_01B00F90");
extern EgoStdMat g_prop_pair_origin_mat_1 __asm__("D_01B010E0"); /* g_prop_pair_origin_mats[1] */
extern EgoStdMat g_caster_bone_mat __asm__("D_01B01230"); /* at g_caster_bone_pos */
extern EgoDttTail g_prop_trails[2] __asm__("D_01B01380");
extern EgoFloat4 g_prop_trail_history_bufs[2][64] __asm__("D_01B013D0");
extern EgoVecStk g_prop_trail_histories[2] __asm__("D_01B01BD0");
extern EgoSumVec g_prop_trail_sum_pos[2] __asm__("D_01B01C50");
extern EgoVec g_prop_trail_local_pos[2] __asm__("D_01B01D00");
extern EgoRtPos g_prop_trail_pos[2] __asm__("D_01B01EB0");
extern EgoSumVec g_prop_pos __asm__("D_01B01F50");
extern EgoVec g_prop_pos_offset __asm__("D_01B01F90");
extern EgoIVec g_prop_rot __asm__("D_01B01FF0");
extern EgoStdMat g_prop_mat __asm__("D_01B02020");
extern EgoFloat4 g_prop_world_pos __asm__("D_01B020F0"); /* g_prop_mat.mA0[3] */
extern EgoStdMat g_prop_pair_mats[2] __asm__("D_01B02170");
extern EgoVec g_caster_scale __asm__("D_01B02420");
extern EgoIVec g_caster_rot __asm__("D_01B02480");
extern EgoFloat4 g_caster_local_mtx[4] __asm__("D_01B024D0"); /* g_caster_mat.m20 */
extern EgoBonePos g_caster_bone_pos __asm__("D_01B02600");
extern EgoVec g_target_pos __asm__("D_01B02690");
extern EgoStdMat g_target_mat __asm__("D_01B026F0");
extern EgoChr g_target_ego_chr __asm__("D_01B02840");
extern EgoSe g_scene_ses[10] __asm__("D_01B02A20");

extern void op_et_bindeff(Chr *);
extern void Ch_SetSysMotion(Chr *, s32, s32);
extern void Ch_MotionSetHokan(Chr *, s32);
extern void Ch_ResetMotion(Chr *);
extern s32 op_oef2_sound_cue_check(s32);
extern s32 MsGetAnimaChainOff(void);
extern s32 Ch_GetWaitMotion(Chr *);
extern void *op_oef2_a_get(struct Oef2Hdr *, s32, s32);
extern void TkSetVibrateStream(s32, s32, void *);
extern float frnd(void);
extern u32 MsRnd(void);
extern s32 MsSetChrVisible(s32, s32);
extern void Ch_SetOrgMatrix(Chr *, void *);
extern void Ch_Dispose(Chr *);
extern s32 op_oef2_tex_clut_cue_multi(struct Oef2Hdr *, s32, s32, s32);
extern s32 op_oef2_stream_cue(void *, s32, s32);
extern void ChN_ReadSystemMGRP(s32, s32);
extern s32 Ch_SetShadowMode(Chr *, s32);
extern s32 Ch_EnClip(Chr *, s32);
extern s32 Ch_SetHideEffect(Chr *, s32);
extern Chr *Ch_Allocate(s32);
extern u8 *MsGetBattleList(s32, s32 *);

/* `velocity` is added to `position` every frame. */
static __inline__ void ego_add_vec_init(EgoVec *velocity, EgoVec *position)
{
    struct { EgoVec *velocity; EgoVec *position; } m;
    m.velocity = velocity;
    m.position = position;
    EgoAddVec_init(&m);
}

static __inline__ void ego_add_vec_detach(EgoVec *velocity)
{
    EgoVec *m = velocity;
    EgoAddVec_detach_thunk(&m);
}

static __inline__ void ego_rt_pos_init(EgoRtPos *position, EgoNode *parent, EgoVec *local, EgoStdMat *source)
{
    EgoRtPosInit m;
    m.object = position;
    m.parent = parent;
    m.local = local;
    m.source = source;
    EgoRtPos_init(&m);
}

static __inline__ void ego_rt_pos_detach(EgoRtPos *position)
{
    EgoRtPos *m = position;
    EgoRtPos_detach_thunk(&m);
}

static __inline__ void ego_chr_set_hide_thunk(EgoChr *chr, int hide)
{
    struct { EgoChr *chr; int hide; } m;
    m.chr = chr;
    m.hide = hide;
    EgoChr_set_hide_thunk(&m);
}

/* Start sound `index`; bit 1 of the flags: it has no position. */
static __inline__ void start_sound(EgoSe *se, EgoStdMat *frame, int index)
{
    ego_se_init(se, &g_scene_root, frame, &g_root_pos, g_model_se_oef2, index);
    se->flags |= 6;
    ego_se_start(se, 0);
}

/* These two take the object in a union, as the original does: its store may then not change places with others. */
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

static __inline__ void ego_add_ivec_detach(EgoIVec *spin)
{
    ObjectRef m[1];
    m[0].object = spin;
    EgoAddIVec_detach_thunk(m);
}

/* An EgoStdMat by its parent alone. In EgoStdMat the member shares a union with the world angles, and a union would tie the
 * store to every other access. */
typedef struct {
    u8 pad000[0x12C];
    EgoStdMat *parent;                  /* 0x12C */
} EgoStdMatLink;

#define EGO_STD_MAT_PARENT(mat) (((EgoStdMatLink *)(mat))->parent)

void UPDATE_SCENE(EgoTaskCall *call)
{
    Scene *w = call->context;
    s32 i;
    float t;
    float u;
    s32 n;
    EgoChr *target = &g_target_ego_chr;

    t = w->elapsed + (1.0f / 30.0f);
    u = w->phaseTime + (1.0f / 30.0f);
    n = w->frame + 1;
    w->elapsed = t;
    w->phaseTime = u;
    w->frame = n;

again:
    switch (w->state) {
    case 0:
        if (MsGetAnimaChainOff()) {
            TkSetVibrateStream(7, 1, op_oef2_a_get(g_model_se_oef2, 5, 0));
        } else {
            TkSetVibrateStream(7, 0, op_oef2_a_get(g_model_se_oef2, 5, 0));
        }
        w->state = 100;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 100:
        {
            EgoSe *e = &g_scene_ses[0];

            ego_se_init(e, &g_scene_root, &g_target_mat, &g_root_pos, g_model_se_oef2, 1);
            e->flags |= 6;
            ego_se_start(e, 0);
        }
        w->frame = 0;
        w->state++;
        break;

    case 101:
        if (w->frame < 60) {
            break;
        }
        w->elapsed = 0.0f;
        w->state = 90;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 90:
        ego_chr_set_hide_thunk(target, 1);
        g_target_pos.v.x = 100.0f;
        g_target_pos.v.y = 0.0f;
        g_target_pos.v.z = -50.0f;
        ego_vec_init(&w->smokePos, &g_scene_root);
        sceVu0CopyVector(&w->smokePos.v, &g_above_caster_pos_v);
        ego_vec_init(&w->smokeScale, &g_scene_root);
        w->smokeScale.v.x = 1.0f;
        w->smokeScale.v.w = 0.9f;
        w->smokeScale.v.y = 1.0f;
        w->smokeScale.v.z = 1.0f;
        ego_std_mat_init(&w->smokeMat, &g_scene_root, &g_root_mat, &w->smokePos, &g_root_rot, &w->smokeScale);
        ego_part_init(&w->smoke, &g_effect_root, &w->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 4);
        while (op_oef2_sound_cue_check(2)) {
        }
#ifdef SCENE_09196
        {
            EgoSe *e = &g_scene_ses[6];

            ego_se_init(e, &g_scene_root, &g_root_mat, &g_root_pos, g_model_se_oef2, 6);
            e->flags |= 6;
            ego_se_start(e, 0);
        }
#else
        start_sound(&g_scene_ses[6], &w->smokeMat, 6);
#endif
        g_camera_state = 90;
        w->state++;

    case 91:
        if (w->elapsed < 2.2f) {
            break;
        }
        ChN_ReadSystemMGRP(0x300F, 1);
        g_prop_chr = Ch_Allocate(0x300F);
        Ch_SetShadowMode(g_prop_chr, 0);
        Ch_ResetMotion(g_prop_chr);
        Ch_EnClip(g_prop_chr, 0);
        Ch_SetHideEffect(g_prop_chr, 1);
        Ch_SetOrgMatrix(g_prop_chr, g_prop_mat.mA0);
        Ch_SetHideEffect(g_prop_chr, 0);
        Ch_SetSysMotion(g_prop_chr, 1, 178);
        Ch_MotionSetHokan(g_prop_chr, 0);
        ego_add_ivec_init(&w->propSpin, &g_prop_rot);
        w->propSpin.v.x = 0;
        w->propSpin.v.y = 1024;
        w->propSpin.v.z = 0;
        ego_add_vec_init(&w->propVelocity, &g_prop_pos_offset);
        w->propVelocity.v.x = 0.0f;
        w->propVelocity.v.z = 0.0f;
        w->propVelocity.v.w = 0.0f;
        w->propVelocity.v.y = 3.0f;
        ego_add_vec_init(&w->propAcceleration, &w->propVelocity);
        w->propAcceleration.v.y = 0.45000002f;
        w->propAcceleration.v.x = 0.0f;
        w->propAcceleration.v.z = 0.0f;
        w->propAcceleration.v.w = 0.0f;
        for (i = 0; i < 2; i++) {
            ego_vec_init(&g_prop_trail_local_pos[i], &g_scene_root);
            g_prop_trail_local_pos[i].v.y = 81250.0f;
            g_prop_trail_local_pos[i].v.w = 1.0f;
            ego_sum_vec_init(&g_prop_trail_sum_pos[i], &g_scene_root, &g_prop_trail_local_pos[i], &g_prop_pos.base);
            ego_rt_pos_init(&g_prop_trail_pos[i], &g_scene_root, &g_prop_trail_local_pos[i], &g_prop_mat);
            ego_vec_stk_init(&g_prop_trail_histories[i], &g_scene_root, g_prop_trail_history_bufs[i], 64,
                             sizeof(EgoFloat4), &g_prop_trail_pos[i].node);
            ego_dtt_tail_init(&g_prop_trails[i], &g_effect_root, &g_prop_trail_histories[i]);
            g_prop_trails[i].priority = i * 3 + 4;
        }
        g_prop_trail_local_pos[0].v.x = -6000.0f;
        g_prop_trail_local_pos[0].v.z = 3000.0f;
        g_prop_trail_local_pos[1].v.x = 4000.0f;
        g_prop_trail_local_pos[1].v.z = 0.0f;
        w->state = 20;
        w->count = 0;
        w->frame = 0;
        w->phaseTime = 0.0f;

    case 20:
        if (w->count < 4 && w->phaseTime >= 0.17f) {
            u32 r = MsRnd();

            ego_vec_init(&w->ringPos[w->count], &g_scene_root);
            sceVu0CopyVector(&w->ringPos[w->count].v, &g_prop_world_pos);
            w->ringPos[w->count].v.y += 320.0f;
            ego_vec_init(&w->ringScale[w->count], &g_scene_root);
            sceVu0CopyVector(&w->ringScale[w->count].v, &g_ego_unit_scale_v);
            w->ringScale[w->count].v.y = 2.0f;
            w->ringScale[w->count].v.w = 0.0f;
            ego_ivec_init(&w->ringRot[w->count], &g_scene_root);
            w->ringRot[w->count].v.x = 0x8000;
            w->ringRot[w->count].v.y = r & 0xFFFF;
            w->ringRot[w->count].v.z = 0;
            ego_add_ivec_init(&w->ringSpin[w->count], &w->ringRot[w->count]);
            w->ringSpin[w->count].v.x = 0;
            w->ringSpin[w->count].v.y = (r & 0x400) + 512;
            w->ringSpin[w->count].v.z = 0;
            ego_add_vec_init(&w->ringGrowth[w->count], &w->ringScale[w->count]);
            sceVu0CopyVector(&w->ringGrowth[w->count].v, &g_root_pos.v);
            w->ringGrowth[w->count].v.w = (frnd() - 0.99f) * 0.0004f + 0.0001f;
            ego_std_mat_init(&w->ringMats[w->count], &g_scene_root, &g_root_mat, &w->ringPos[w->count],
                             &w->ringRot[w->count],
                             &w->ringScale[w->count]);
            ego_omd_init(&w->ringMeshes[w->count], &g_effect_root, &w->ringMats[w->count],
                         op_oef2_a_get(g_model_se_oef2, 4, 0));
            w->ringMeshes[w->count].alpha = 64;
            w->phaseTime = 0.0f;
            w->count++;
        }
#ifdef SCENE_09196
        if (w->frame == 44) {
            g_camera_state = 10;
        }
#endif
        if (w->frame < 45) {
            break;
        }
        {
#ifndef SCENE_09196
            g_camera_state = 10;
#endif
            {
                float *dst = &g_prop_pos_offset.v.x;
                float *src = &g_root_pos.v.x;

                OVL_COPY_XYZ(dst, src);
            }
            g_prop_pos_offset.v.y -= 200.0f;
            g_prop_pos.b = &g_root_pos;
            EGO_STD_MAT_PARENT(&g_prop_mat) = &g_scene_origin_pos_mat;
            Ch_SetSysMotion(g_prop_chr, 1, 179);
            Ch_MotionSetHokan(g_prop_chr, 0);
            for (i = 0; i < 4; i++) {
                ego_omd_detach_thunk(&w->ringMeshes[i]);
            }
            for (i = 0; i < 2; i++) {
                ego_vec_detach(&g_prop_trail_local_pos[i]);
                ego_sum_vec_detach(&g_prop_trail_sum_pos[i]);
                ego_rt_pos_detach(&g_prop_trail_pos[i]);
                ego_vec_stk_detach(&g_prop_trail_histories[i]);
                ego_dtt_tail_detach(&g_prop_trails[i]);
            }
            w->phaseTime = 0.0f;
            w->frame = 0;
            w->state = 30;
        }
        break;

    case 30:
        w->state = 31;
        break;

    case 31:
        if (w->frame < 7) {
            break;
        }
        {
            g_prop_pos_offset.v.y = 0.0f;
            w->propAcceleration.v.y = 0.0f;
            w->propVelocity.v.y = 0.0f;
            sceVu0CopyVector(&w->smokePos.v, &g_caster_btl_pos);
            w->smokePos.v.y -= 7.5f;
            w->smokeScale.v.w = 0.2f;
            free_particles(&w->smoke);
            ego_part_init(&w->smoke, &g_effect_root, &w->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 1);
            while (op_oef2_sound_cue_check(2)) {
            }
            start_sound(&g_scene_ses[7], &w->smokeMat, 7);
            op_oef2_stream_cue(op_oef2_a_get(g_model_se_oef2, 6, 8), 0, 2);
            start_sound(&g_scene_ses[1], &w->smokeMat, 2);
            g_camera_state = 100;
            w->state++;
        }
        break;

    case 32:
        if (w->propSpin.v.y >= 0) {
            w->propSpin.v.y -= 64;
            break;
        }
        if (w->frame == 119) {
            s32 count;
            s32 j;
            u8 *list;

            g_camera_state = 20;
            ego_add_ivec_detach(&w->propSpin);
            g_prop_pos_offset.v.y -= g_caster_scale.v.y * 150.0f;
            w->propVelocity.v.y = 0.0f;
            w->propAcceleration.v.y = -0.012f;
            Ch_SetSysMotion(g_prop_chr, 1, 176);
            Ch_MotionSetHokan(g_prop_chr, 0);
#ifdef SCENE_09196
            list = MsGetBattleList(11, &count);
            for (j = 0; j < count; j++) {
                MsSetChrVisible(*list, 0);
                list++;
            }
#else
            list = MsGetBattleList(16, &count);
            for (j = 0; j < count; j++) {
                if (*list != g_caster_id && *list != g_target_id) {
                    MsSetChrVisible(*list, 0);
                }
                list++;
            }
#endif
        }
        if (w->frame < 120) {
            break;
        }
        {
            if (!(w->smoke.flags & 4)) {
                free_particles(&w->smoke);
            }
            start_sound(&g_scene_ses[2], &w->smokeMat, 3);
            w->phaseTime = 0.0f;
            w->state = 40;
        }

    case 40:
        if (w->phaseTime < 1.3f) {
            break;
        }
        {
            EgoIVec *cr;

            ego_add_vec_detach(&w->propAcceleration);
            w->propVelocity.v.y = -0.7f;
            sceVu0CopyVector(&w->smokeScale.v, &g_ego_unit_scale_v);
            w->smokePos.v.y += 6.0f;
            w->smokeScale.v.w = 0.15f;
            ego_part_init(&w->smoke, &g_effect_root, &w->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 6);
            g_caster_scale.v.w *= 4.0f;
            ChN_ReadSystemMGRP(0x3010, 1);
            ego_vec_init(&w->pairPos, &g_scene_root);
            w->pairPos.v.x = 0.0f;
            w->pairPos.v.y = -0.1f;
            w->pairPos.v.z = 205.0f;
            w->pairPos.v.w = 1.0f;
            ego_vec_init(&w->pairScale, &g_scene_root);
            w->pairScale.v.x = 1.0f;
            w->pairScale.v.w = 0.1f;
            w->pairScale.v.y = 1.0f;
            w->pairScale.v.z = 1.0f;
            cr = &g_caster_rot;
            for (i = 0; i < 2; i++) {
                g_prop_pair_chrs[i] = Ch_Allocate(0x3010);
                Ch_SetShadowMode(g_prop_pair_chrs[i], 0);
                Ch_ResetMotion(g_prop_pair_chrs[i]);
                Ch_EnClip(g_prop_pair_chrs[i], 0);
                ego_vec_init(&w->pairChrPos[i], &g_scene_root);
                sceVu0CopyVector(&w->pairChrPos[i].v, &g_caster_btl_pos);
                ego_add_vec_init(&w->pairChrVelocity[i], &w->pairChrPos[i]);
                w->pairChrVelocity[i].v.x = 0.0f;
                w->pairChrVelocity[i].v.y = -0.2f;
                w->pairChrVelocity[i].v.z = 0.0f;
                ego_ivec_init(&w->pairChrRot[i], &g_scene_root);
                w->pairChrRot[i].v.x = 0;
                w->pairChrRot[i].v.y = cr->v.y + 40960 - i * 16384;
                w->pairChrRot[i].v.z = 0;
                ego_std_mat_init(&g_prop_pair_mats[i], &g_scene_root, &g_root_mat, &w->pairChrPos[i],
                                 &w->pairChrRot[i], &g_caster_scale);
                g_prop_pair_mats[i].order = 1;
                Ch_SetOrgMatrix(g_prop_pair_chrs[i], g_prop_pair_mats[i].m20);
                Ch_SetSysMotion(g_prop_pair_chrs[i], 1, 176);
                Ch_MotionSetHokan(g_prop_pair_chrs[i], 0);
                ego_std_mat_init(&g_prop_pair_origin_mats[i], &g_scene_root, &g_root_mat, &g_scene_origin_pos,
                                 &w->pairChrRot[i], &g_ego_unit_scale);
                ego_std_mat_init(&w->pairMats[i], &g_scene_root, &g_prop_pair_origin_mats[i], &w->pairPos,
                                 &g_root_rot, &w->pairScale);
                ego_part_init(&w->pairParts[i], &g_effect_root, &w->pairMats[i], g_particle_cfg,
                              &g_particle_heap_mgr, 3);
            }
            g_camera_state = 30;
            w->state = 50;
        }

    case 50:
        if (Ch_GetWaitMotion(g_prop_pair_chrs[0])) {
            break;
        }
        if (MsGetAnimaChainOff()) {
            w->state = 54;
            break;
        }
        w->frame = 0;
        w->state++;
        break;

    case 51:
        if (w->frame == 1) {
#ifndef SCENE_09196
            g_camera_state = 40;
#endif
            sceVu0CopyVector(&w->pairChrPos[1].v, &g_caster_btl_pos);
            Ch_SetSysMotion(g_prop_pair_chrs[1], 1, 177);
            Ch_MotionSetHokan(g_prop_pair_chrs[1], 0);
#ifdef SCENE_09196
            g_camera_state = 40;
#endif
        }
        if (w->frame < 2) {
            break;
        }
        {
            g_prop_pos_offset.v.y = g_caster_scale.v.y * -150.0f;
            free_particles(&w->smoke);
            ego_part_init(&w->smoke, &g_effect_root, &w->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 3);
            w->count = 8;
            w->phaseTime = 0.0f;
            {
                EgoSe *e = &g_scene_ses[3];

                ego_se_init(e, &g_scene_root, &w->smokeMat, &g_root_pos, g_model_se_oef2, 5);
                e->flags |= 6;
                ego_se_start(e, 0);
            }
            while (op_oef2_sound_cue_check(2)) {
            }
            start_sound(&g_scene_ses[8], &w->smokeMat, 8);
            op_oef2_stream_cue(op_oef2_a_get(g_model_se_oef2, 6, 9), 1, 2);
            w->frame = 0;
            w->state++;
        }

    case 52:
        if (w->count > 0 && w->phaseTime >= 0.1f) {
            s32 k = w->count - 1;

            w->count = k;
            w->phaseTime = 0.0f;
            ego_vec_init(&w->burstPos[k], &g_scene_root);
            w->burstPos[k].v.x = 0.0f;
            w->burstPos[k].v.y = 0.0f;
            w->burstPos[k].v.z = k * 18.0f + 70.0f;
            w->burstPos[k].v.w = 1.0f;
            ego_vec_init(&w->burstScale[k], &g_scene_root);
            sceVu0CopyVector(&w->burstScale[k].v, &g_ego_unit_scale_v);
            w->burstScale[k].v.w = (frnd() - 0.99f) * 0.05f + 0.05f;
            ego_ivec_init(&w->burstRot[k], &g_scene_root);
            w->burstRot[k].v.x = 0;
            w->burstRot[k].v.y = MsRnd() & 0xFFFF;
            w->burstRot[k].v.z = 0;
            ego_std_mat_init(&w->burstMats[k], &g_scene_root, &g_prop_pair_origin_mat_1, &w->burstPos[k],
                             &w->burstRot[k], &w->burstScale[k]);
            w->burstMats[k].order = 1;
            ego_part_init(&w->burstParts[k], &g_effect_root, &w->burstMats[k], g_particle_cfg, &g_particle_heap_mgr, 0);
        }
        if (w->frame < 30) {
            break;
        }
        g_camera_state = 50;
        g_prop_pos_offset.v.y = g_caster_scale.v.y * -150.0f;
        sceVu0CopyVector(&w->pairChrPos[0].v, &g_caster_btl_pos);
        Ch_ResetMotion(g_prop_pair_chrs[0]);
        Ch_SetSysMotion(g_prop_pair_chrs[0], 1, 177);
        Ch_MotionSetHokan(g_prop_pair_chrs[0], 0);
        w->count = 8;
        w->phaseTime = 0.0f;
        w->state++;
        w->frame = 0;

    case 53:
        if (w->count > 0 && w->phaseTime >= 0.1f) {
            s32 k = w->count - 1;

            w->phaseTime = 0.0f;
            w->count = k;
            w->burstPos[k].v.x = 0.0f;
            w->burstPos[k].v.y = 0.0f;
            w->burstPos[k].v.z = k * 18.0f + 70.0f;
            w->burstPos[k].v.w = 1.0f;
            sceVu0CopyVector(&w->burstScale[k].v, &g_ego_unit_scale_v);
            w->burstScale[k].v.w = (frnd() - 0.99f) * 0.05f + 0.05f;
            w->burstRot[k].v.x = 0;
            w->burstRot[k].v.y = MsRnd() & 0xFFFF;
            w->burstRot[k].v.z = 0;
            {
                Scene *shifted = (Scene *)((u8 *)w + k * sizeof(EgoStdMat)); /* its burstMats[0] is w->burstMats[k] */

                EGO_STD_MAT_PARENT(shifted->burstMats) = &g_prop_pair_origin_mats[0];
                free_particles(&w->burstParts[k]);
                ego_part_init(&w->burstParts[k], &g_effect_root, shifted->burstMats, g_particle_cfg,
                              &g_particle_heap_mgr, 0);
            }
        }
        if (w->frame < 30) {
            break;
        }
#ifdef SCENE_09196
        g_camera_state = 60;
#endif
        w->state++;

    case 54:
        g_camera_state = 60;
        MsSetChrVisible(g_caster_id, 1);
        Ch_SetSysMotion(g_caster_chr, 1, 201);
        Ch_MotionSetHokan(g_caster_chr, 0);
        Ch_SetOrgMatrix(g_caster_chr, g_caster_local_mtx);
        for (i = 0; i < 2; i++) {
            Ch_Dispose(g_prop_pair_chrs[i]);
        }
        w->phaseTime = 0.0f;
        w->frame = 0;
        w->state++;
        break;

    case 55:
        {
            for (i = 0; i < 2; i++) {
                ego_std_mat_detach(&w->pairMats[i]);
                free_particles(&w->pairParts[i]);
            }
            if (!MsGetAnimaChainOff()) {
                for (i = 0; i < 8; i++) {
                    ego_std_mat_detach(&w->burstMats[i]);
                    free_particles(&w->burstParts[i]);
                }
            }
            w->smokePos.v.y -= 2.0f;
            w->smokeScale.v.w = 0.35f;
            free_particles(&w->smoke);
            ego_part_init(&w->smoke, &g_effect_root, &w->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 2);
            w->state++;
        }

    case 56:
        ego_std_mat_init(&g_caster_bone_mat, &g_scene_root, &g_root_mat, &g_caster_bone_pos.position, &g_caster_rot,
                         &g_ego_unit_scale);
        w->propVelocity.v.y = 0.0f;
        {
            EGO_STD_MAT_PARENT(&g_prop_mat) = &g_caster_bone_mat;
            g_prop_rot.v.y = 0;
            g_prop_pos.b = &g_root_pos;
            g_prop_pos_offset.v.x = g_caster_scale.v.x + g_caster_scale.v.x;
            g_prop_pos_offset.v.z = g_caster_scale.v.z * 15.0f;
            g_prop_pos_offset.v.y = g_caster_scale.v.y * -317.0f;
        }
        Ch_SetSysMotion(g_prop_chr, 1, 177);
        Ch_MotionSetHokan(g_prop_chr, 0);
        w->frame = 0;
        start_sound(&g_scene_ses[4], &w->smokeMat, 4);
        while (op_oef2_sound_cue_check(2)) {
        }
        start_sound(&g_scene_ses[9], &w->smokeMat, 9);
        op_oef2_stream_cue(op_oef2_a_get(g_model_se_oef2, 6, 0), 0, 2);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 12, 12, 2);
        w->phaseTime = 0.0f;
        w->state++;

    case 57:
        if (w->phaseTime < 1.2f) {
            break;
        }
        g_camera_state = 70;
        w->state++;

    case 58:
        if (w->phaseTime < 4.45f) {
            break;
        }
        w->propVelocity.v.z = -0.4f;
        w->propVelocity.v.y = -1.0f;
        w->state = 70;
        break;

    case 70:
        op_et_bindeff(g_caster_chr);
        g_camera_state = 80;
        w->phaseTime = 0.0f;
        w->state++;
        break;

    case 71:
        if (w->frame < 178) {
            break;
        }
        g_camera_state = 110;
        Ch_SetSysMotion(g_caster_chr, 1, 200);
        Ch_MotionSetHokan(g_caster_chr, 0);
        while (op_oef2_sound_cue_check(2)) {
        }
        {
            EgoSe *e = &g_scene_ses[5];

            ego_se_init(e, &g_scene_root, &g_root_mat, &g_root_pos, g_model_se_oef2, 0);
            e->flags |= 6;
            ego_se_start(e, 0);
        }
        w->frame = 0;
        w->state = 80;
        break;

    case 80:
        if (w->frame < 126) {
            break;
        }
        w->state = 10000;

    case 10000:
        g_camera_state = 10000;
        w->state++;

    case 10001:
        {
            Ch_ResetMotion(g_caster_chr);
            ego_chr_detach(target);
            ego_chr_restore(target);
            ego_task_unlink(call->task);
        }
        break;
    }
#ifdef SCENE_09196
    MsGetChrBtlPos(g_caster_id, &g_caster_btl_pos.x);
    g_caster_btl_pos.w = 1.0f;
#endif
}
