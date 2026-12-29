/* Both Anima summons share this task. A model descends and rises, the
 * paired props move, then the caster appears with the first model attached.
 * MsGetAnimaChainOff skips the second motion of the pair. Each update
 * advances the two clocks and the frame counter once. */
#include "common.h"

/* Each container's manifest assigns the runtime addresses. */
extern void EgoVec_init(void *);
extern void EgoVec_detach_thunk(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoStdMat_detach_thunk(void *);
extern void EgoAddVec_init(void *);
extern void EgoAddVec_detach_thunk(void *);
extern void EgoAddIVec_init(void *);
extern void EgoAddIVec_detach_thunk(void *);
extern void EgoSumVec_init(void *);
extern void EgoSumVec_detach_thunk(void *);
extern void EgoRtPos_init(void *);
extern void EgoRtPos_detach_thunk(void *);
extern void EgoVecStk_init(void *);
extern void EgoVecStk_detach(void *);
struct EgoDttTailInit;
extern void EgoDttTail_init(struct EgoDttTailInit *);
extern void EgoDttTail_detach(void *);
extern void EgoOmd_init(void *);
extern void EgoOmd_detach_thunk(void *);
extern void EgoNdPart_init(void *);
extern void EgoNdPart_free(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoChr_set_hide_thunk(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoListItm_unlink(void *);

#include "shared/draw/vu0_overlay.h"
#include "shared/ego/objects.h"
#include "shared/ego/trail.h"
#include "ffx/oef2.h"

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

extern s32 g_camera_state;
extern struct Oef2Hdr *g_effect_oef2 __asm__("D_01B00730");
extern struct Oef2Hdr *g_model_se_oef2 __asm__("D_01B00734");
extern s32 g_caster_id;
extern u8 g_target_id __asm__("D_01B00748");
extern Chr *g_caster_chr __asm__("D_01B02410");
extern Chr *g_prop_chr;             /* model 0x300F */
extern Chr *g_prop_pair_chrs[2];    /* model 0x3010 */
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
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
extern EgoFloat4 g_prop_world_pos __asm__("D_01B020F0"); /* g_prop_mat.worldMatrix[3] */
extern EgoStdMat g_prop_pair_mats[2] __asm__("D_01B02170");
extern EgoVec g_caster_scale __asm__("D_01B02420");
extern EgoIVec g_caster_rot __asm__("D_01B02480");
extern EgoFloat4 g_caster_local_mtx[4] __asm__("D_01B024D0"); /* g_caster_mat.localMatrix */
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
extern s8 MsGetAnimaChainOff(void);
extern s8 Ch_GetWaitMotion(Chr *);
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
extern s8 Ch_SetShadowMode(Chr *, s32);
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

void anima_summon_scene_task(EgoTaskCall *call)
{
    Scene *scene = call->context;
    s32 i;
    float elapsed;
    float phaseTime;
    s32 frame;
    EgoChr *target = &g_target_ego_chr;

    elapsed = scene->elapsed + (1.0f / 30.0f);
    phaseTime = scene->phaseTime + (1.0f / 30.0f);
    frame = scene->frame + 1;
    scene->elapsed = elapsed;
    scene->phaseTime = phaseTime;
    scene->frame = frame;

again:
    switch (scene->state) {
    case 0:
        if (MsGetAnimaChainOff()) {
            TkSetVibrateStream(7, 1, op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_VIBRATIONS, 0));
        } else {
            TkSetVibrateStream(7, 0, op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_VIBRATIONS, 0));
        }
        scene->state = 100;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 100:
        {
            EgoSe *sound = &g_scene_ses[0];

            ego_se_init(sound, &g_scene_root, &g_target_mat, &g_root_pos, g_model_se_oef2, 1);
            sound->flags |= 6;
            ego_se_start(sound, 0);
        }
        scene->frame = 0;
        scene->state++;
        break;

    case 101:
        if (scene->frame < 60) {
            break;
        }
        scene->elapsed = 0.0f;
        scene->state = 90;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 90:
        ego_chr_set_hide_thunk(target, 1);
        g_target_pos.v.x = 100.0f;
        g_target_pos.v.y = 0.0f;
        g_target_pos.v.z = -50.0f;
        ego_vec_init(&scene->smokePos, &g_scene_root);
        sceVu0CopyVector(&scene->smokePos.v, &g_above_caster_pos_v);
        ego_vec_init(&scene->smokeScale, &g_scene_root);
        scene->smokeScale.v.x = 1.0f;
        scene->smokeScale.v.w = 0.9f;
        scene->smokeScale.v.y = 1.0f;
        scene->smokeScale.v.z = 1.0f;
        ego_std_mat_init(&scene->smokeMat, &g_scene_root, &g_root_mat, &scene->smokePos, &g_root_rot, &scene->smokeScale);
        ego_part_init(&scene->smoke, &g_effect_root, &scene->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 4);
        while (op_oef2_sound_cue_check(2)) {
        }
#ifdef SCENE_09196
        {
            EgoSe *sound = &g_scene_ses[6];

            ego_se_init(sound, &g_scene_root, &g_root_mat, &g_root_pos, g_model_se_oef2, 6);
            sound->flags |= 6;
            ego_se_start(sound, 0);
        }
#else
        start_sound(&g_scene_ses[6], &scene->smokeMat, 6);
#endif
        g_camera_state = 90;
        scene->state++;

    case 91:
        if (scene->elapsed < 2.2f) {
            break;
        }
        ChN_ReadSystemMGRP(0x300F, 1);
        g_prop_chr = Ch_Allocate(0x300F);
        Ch_SetShadowMode(g_prop_chr, 0);
        Ch_ResetMotion(g_prop_chr);
        Ch_EnClip(g_prop_chr, 0);
        Ch_SetHideEffect(g_prop_chr, 1);
        Ch_SetOrgMatrix(g_prop_chr, g_prop_mat.worldMatrix);
        Ch_SetHideEffect(g_prop_chr, 0);
        Ch_SetSysMotion(g_prop_chr, 1, 178);
        Ch_MotionSetHokan(g_prop_chr, 0);
        ego_add_ivec_init(&scene->propSpin, &g_prop_rot);
        scene->propSpin.v.x = 0;
        scene->propSpin.v.y = 1024;
        scene->propSpin.v.z = 0;
        ego_add_vec_init(&scene->propVelocity, &g_prop_pos_offset);
        scene->propVelocity.v.x = 0.0f;
        scene->propVelocity.v.z = 0.0f;
        scene->propVelocity.v.w = 0.0f;
        scene->propVelocity.v.y = 3.0f;
        ego_add_vec_init(&scene->propAcceleration, &scene->propVelocity);
        scene->propAcceleration.v.y = 0.45000002f;
        scene->propAcceleration.v.x = 0.0f;
        scene->propAcceleration.v.z = 0.0f;
        scene->propAcceleration.v.w = 0.0f;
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
        scene->state = 20;
        scene->count = 0;
        scene->frame = 0;
        scene->phaseTime = 0.0f;

    case 20:
        if (scene->count < 4 && scene->phaseTime >= 0.17f) {
            u32 random = MsRnd();

            ego_vec_init(&scene->ringPos[scene->count], &g_scene_root);
            sceVu0CopyVector(&scene->ringPos[scene->count].v, &g_prop_world_pos);
            scene->ringPos[scene->count].v.y += 320.0f;
            ego_vec_init(&scene->ringScale[scene->count], &g_scene_root);
            sceVu0CopyVector(&scene->ringScale[scene->count].v, &g_ego_unit_scale_v);
            scene->ringScale[scene->count].v.y = 2.0f;
            scene->ringScale[scene->count].v.w = 0.0f;
            ego_ivec_init(&scene->ringRot[scene->count], &g_scene_root);
            scene->ringRot[scene->count].v.x = 0x8000;
            scene->ringRot[scene->count].v.y = random & 0xFFFF;
            scene->ringRot[scene->count].v.z = 0;
            ego_add_ivec_init(&scene->ringSpin[scene->count], &scene->ringRot[scene->count]);
            scene->ringSpin[scene->count].v.x = 0;
            scene->ringSpin[scene->count].v.y = (random & 0x400) + 512;
            scene->ringSpin[scene->count].v.z = 0;
            ego_add_vec_init(&scene->ringGrowth[scene->count], &scene->ringScale[scene->count]);
            sceVu0CopyVector(&scene->ringGrowth[scene->count].v, &g_root_pos.v);
            scene->ringGrowth[scene->count].v.w = (frnd() - 0.99f) * 0.0004f + 0.0001f;
            ego_std_mat_init(&scene->ringMats[scene->count], &g_scene_root, &g_root_mat, &scene->ringPos[scene->count],
                             &scene->ringRot[scene->count],
                             &scene->ringScale[scene->count]);
            ego_omd_init(&scene->ringMeshes[scene->count], &g_effect_root, &scene->ringMats[scene->count],
                         op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_MODELS, 0));
            scene->ringMeshes[scene->count].alpha = 64;
            scene->phaseTime = 0.0f;
            scene->count++;
        }
#ifdef SCENE_09196
        if (scene->frame == 44) {
            g_camera_state = 10;
        }
#endif
        if (scene->frame < 45) {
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
            g_prop_mat.parent = &g_scene_origin_pos_mat;
            Ch_SetSysMotion(g_prop_chr, 1, 179);
            Ch_MotionSetHokan(g_prop_chr, 0);
            for (i = 0; i < 4; i++) {
                ego_omd_detach_thunk(&scene->ringMeshes[i]);
            }
            for (i = 0; i < 2; i++) {
                ego_vec_detach(&g_prop_trail_local_pos[i]);
                ego_sum_vec_detach(&g_prop_trail_sum_pos[i]);
                ego_rt_pos_detach(&g_prop_trail_pos[i]);
                ego_vec_stk_detach(&g_prop_trail_histories[i]);
                ego_dtt_tail_detach(&g_prop_trails[i]);
            }
            scene->phaseTime = 0.0f;
            scene->frame = 0;
            scene->state = 30;
        }
        break;

    case 30:
        scene->state = 31;
        break;

    case 31:
        if (scene->frame < 7) {
            break;
        }
        {
            g_prop_pos_offset.v.y = 0.0f;
            scene->propAcceleration.v.y = 0.0f;
            scene->propVelocity.v.y = 0.0f;
            sceVu0CopyVector(&scene->smokePos.v, &g_caster_btl_pos);
            scene->smokePos.v.y -= 7.5f;
            scene->smokeScale.v.w = 0.2f;
            free_particles(&scene->smoke);
            ego_part_init(&scene->smoke, &g_effect_root, &scene->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 1);
            while (op_oef2_sound_cue_check(2)) {
            }
            start_sound(&g_scene_ses[7], &scene->smokeMat, 7);
            op_oef2_stream_cue(op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_SOUNDS, 8), 0, 2);
            start_sound(&g_scene_ses[1], &scene->smokeMat, 2);
            g_camera_state = 100;
            scene->state++;
        }
        break;

    case 32:
        if (scene->propSpin.v.y >= 0) {
            scene->propSpin.v.y -= 64;
            break;
        }
        if (scene->frame == 119) {
            s32 count;
            s32 j;
            u8 *list;

            g_camera_state = 20;
            ego_add_ivec_detach(&scene->propSpin);
            g_prop_pos_offset.v.y -= g_caster_scale.v.y * 150.0f;
            scene->propVelocity.v.y = 0.0f;
            scene->propAcceleration.v.y = -0.012f;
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
        if (scene->frame < 120) {
            break;
        }
        {
            if (!(scene->smoke.flags & 4)) {
                free_particles(&scene->smoke);
            }
            start_sound(&g_scene_ses[2], &scene->smokeMat, 3);
            scene->phaseTime = 0.0f;
            scene->state = 40;
        }

    case 40:
        if (scene->phaseTime < 1.3f) {
            break;
        }
        {
            EgoIVec *casterRot;

            ego_add_vec_detach(&scene->propAcceleration);
            scene->propVelocity.v.y = -0.7f;
            sceVu0CopyVector(&scene->smokeScale.v, &g_ego_unit_scale_v);
            scene->smokePos.v.y += 6.0f;
            scene->smokeScale.v.w = 0.15f;
            ego_part_init(&scene->smoke, &g_effect_root, &scene->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 6);
            g_caster_scale.v.w *= 4.0f;
            ChN_ReadSystemMGRP(0x3010, 1);
            ego_vec_init(&scene->pairPos, &g_scene_root);
            scene->pairPos.v.x = 0.0f;
            scene->pairPos.v.y = -0.1f;
            scene->pairPos.v.z = 205.0f;
            scene->pairPos.v.w = 1.0f;
            ego_vec_init(&scene->pairScale, &g_scene_root);
            scene->pairScale.v.x = 1.0f;
            scene->pairScale.v.w = 0.1f;
            scene->pairScale.v.y = 1.0f;
            scene->pairScale.v.z = 1.0f;
            casterRot = &g_caster_rot;
            for (i = 0; i < 2; i++) {
                g_prop_pair_chrs[i] = Ch_Allocate(0x3010);
                Ch_SetShadowMode(g_prop_pair_chrs[i], 0);
                Ch_ResetMotion(g_prop_pair_chrs[i]);
                Ch_EnClip(g_prop_pair_chrs[i], 0);
                ego_vec_init(&scene->pairChrPos[i], &g_scene_root);
                sceVu0CopyVector(&scene->pairChrPos[i].v, &g_caster_btl_pos);
                ego_add_vec_init(&scene->pairChrVelocity[i], &scene->pairChrPos[i]);
                scene->pairChrVelocity[i].v.x = 0.0f;
                scene->pairChrVelocity[i].v.y = -0.2f;
                scene->pairChrVelocity[i].v.z = 0.0f;
                ego_ivec_init(&scene->pairChrRot[i], &g_scene_root);
                scene->pairChrRot[i].v.x = 0;
                scene->pairChrRot[i].v.y = casterRot->v.y + 40960 - i * 16384;
                scene->pairChrRot[i].v.z = 0;
                ego_std_mat_init(&g_prop_pair_mats[i], &g_scene_root, &g_root_mat, &scene->pairChrPos[i],
                                 &scene->pairChrRot[i], &g_caster_scale);
                g_prop_pair_mats[i].order = 1;
                Ch_SetOrgMatrix(g_prop_pair_chrs[i], g_prop_pair_mats[i].localMatrix);
                Ch_SetSysMotion(g_prop_pair_chrs[i], 1, 176);
                Ch_MotionSetHokan(g_prop_pair_chrs[i], 0);
                ego_std_mat_init(&g_prop_pair_origin_mats[i], &g_scene_root, &g_root_mat, &g_scene_origin_pos,
                                 &scene->pairChrRot[i], &g_ego_unit_scale);
                ego_std_mat_init(&scene->pairMats[i], &g_scene_root, &g_prop_pair_origin_mats[i], &scene->pairPos,
                                 &g_root_rot, &scene->pairScale);
                ego_part_init(&scene->pairParts[i], &g_effect_root, &scene->pairMats[i], g_particle_cfg,
                              &g_particle_heap_mgr, 3);
            }
            g_camera_state = 30;
            scene->state = 50;
        }

    case 50:
        if (Ch_GetWaitMotion(g_prop_pair_chrs[0])) {
            break;
        }
        if (MsGetAnimaChainOff()) {
            scene->state = 54;
            break;
        }
        scene->frame = 0;
        scene->state++;
        break;

    case 51:
        if (scene->frame == 1) {
#ifndef SCENE_09196
            g_camera_state = 40;
#endif
            sceVu0CopyVector(&scene->pairChrPos[1].v, &g_caster_btl_pos);
            Ch_SetSysMotion(g_prop_pair_chrs[1], 1, 177);
            Ch_MotionSetHokan(g_prop_pair_chrs[1], 0);
#ifdef SCENE_09196
            g_camera_state = 40;
#endif
        }
        if (scene->frame < 2) {
            break;
        }
        {
            g_prop_pos_offset.v.y = g_caster_scale.v.y * -150.0f;
            free_particles(&scene->smoke);
            ego_part_init(&scene->smoke, &g_effect_root, &scene->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 3);
            scene->count = 8;
            scene->phaseTime = 0.0f;
            {
                EgoSe *sound = &g_scene_ses[3];

                ego_se_init(sound, &g_scene_root, &scene->smokeMat, &g_root_pos, g_model_se_oef2, 5);
                sound->flags |= 6;
                ego_se_start(sound, 0);
            }
            while (op_oef2_sound_cue_check(2)) {
            }
            start_sound(&g_scene_ses[8], &scene->smokeMat, 8);
            op_oef2_stream_cue(op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_SOUNDS, 9), 1, 2);
            scene->frame = 0;
            scene->state++;
        }

    case 52:
        if (scene->count > 0 && scene->phaseTime >= 0.1f) {
            s32 burst = scene->count - 1;

            scene->count = burst;
            scene->phaseTime = 0.0f;
            ego_vec_init(&scene->burstPos[burst], &g_scene_root);
            scene->burstPos[burst].v.x = 0.0f;
            scene->burstPos[burst].v.y = 0.0f;
            scene->burstPos[burst].v.z = burst * 18.0f + 70.0f;
            scene->burstPos[burst].v.w = 1.0f;
            ego_vec_init(&scene->burstScale[burst], &g_scene_root);
            sceVu0CopyVector(&scene->burstScale[burst].v, &g_ego_unit_scale_v);
            scene->burstScale[burst].v.w = (frnd() - 0.99f) * 0.05f + 0.05f;
            ego_ivec_init(&scene->burstRot[burst], &g_scene_root);
            scene->burstRot[burst].v.x = 0;
            scene->burstRot[burst].v.y = MsRnd() & 0xFFFF;
            scene->burstRot[burst].v.z = 0;
            ego_std_mat_init(&scene->burstMats[burst], &g_scene_root, &g_prop_pair_origin_mat_1, &scene->burstPos[burst],
                             &scene->burstRot[burst], &scene->burstScale[burst]);
            scene->burstMats[burst].order = 1;
            ego_part_init(&scene->burstParts[burst], &g_effect_root, &scene->burstMats[burst], g_particle_cfg, &g_particle_heap_mgr, 0);
        }
        if (scene->frame < 30) {
            break;
        }
        g_camera_state = 50;
        g_prop_pos_offset.v.y = g_caster_scale.v.y * -150.0f;
        sceVu0CopyVector(&scene->pairChrPos[0].v, &g_caster_btl_pos);
        Ch_ResetMotion(g_prop_pair_chrs[0]);
        Ch_SetSysMotion(g_prop_pair_chrs[0], 1, 177);
        Ch_MotionSetHokan(g_prop_pair_chrs[0], 0);
        scene->count = 8;
        scene->phaseTime = 0.0f;
        scene->state++;
        scene->frame = 0;

    case 53:
        if (scene->count > 0 && scene->phaseTime >= 0.1f) {
            s32 burst = scene->count - 1;

            scene->phaseTime = 0.0f;
            scene->count = burst;
            scene->burstPos[burst].v.x = 0.0f;
            scene->burstPos[burst].v.y = 0.0f;
            scene->burstPos[burst].v.z = burst * 18.0f + 70.0f;
            scene->burstPos[burst].v.w = 1.0f;
            sceVu0CopyVector(&scene->burstScale[burst].v, &g_ego_unit_scale_v);
            scene->burstScale[burst].v.w = (frnd() - 0.99f) * 0.05f + 0.05f;
            scene->burstRot[burst].v.x = 0;
            scene->burstRot[burst].v.y = MsRnd() & 0xFFFF;
            scene->burstRot[burst].v.z = 0;
            {
                Scene *shifted = (Scene *)((u8 *)scene + burst * sizeof(EgoStdMat)); /* its burstMats[0] is scene->burstMats[burst] */

                shifted->burstMats[0].parent = &g_prop_pair_origin_mats[0];
                free_particles(&scene->burstParts[burst]);
                ego_part_init(&scene->burstParts[burst], &g_effect_root, shifted->burstMats, g_particle_cfg,
                              &g_particle_heap_mgr, 0);
            }
        }
        if (scene->frame < 30) {
            break;
        }
#ifdef SCENE_09196
        g_camera_state = 60;
#endif
        scene->state++;

    case 54:
        g_camera_state = 60;
        MsSetChrVisible(g_caster_id, 1);
        Ch_SetSysMotion(g_caster_chr, 1, 201);
        Ch_MotionSetHokan(g_caster_chr, 0);
        Ch_SetOrgMatrix(g_caster_chr, g_caster_local_mtx);
        for (i = 0; i < 2; i++) {
            Ch_Dispose(g_prop_pair_chrs[i]);
        }
        scene->phaseTime = 0.0f;
        scene->frame = 0;
        scene->state++;
        break;

    case 55:
        {
            for (i = 0; i < 2; i++) {
                ego_std_mat_detach(&scene->pairMats[i]);
                free_particles(&scene->pairParts[i]);
            }
            if (!MsGetAnimaChainOff()) {
                for (i = 0; i < 8; i++) {
                    ego_std_mat_detach(&scene->burstMats[i]);
                    free_particles(&scene->burstParts[i]);
                }
            }
            scene->smokePos.v.y -= 2.0f;
            scene->smokeScale.v.w = 0.35f;
            free_particles(&scene->smoke);
            ego_part_init(&scene->smoke, &g_effect_root, &scene->smokeMat, g_particle_cfg, &g_particle_heap_mgr, 2);
            scene->state++;
        }

    case 56:
        ego_std_mat_init(&g_caster_bone_mat, &g_scene_root, &g_root_mat, &g_caster_bone_pos.position, &g_caster_rot,
                         &g_ego_unit_scale);
        scene->propVelocity.v.y = 0.0f;
        {
            g_prop_mat.parent = &g_caster_bone_mat;
            g_prop_rot.v.y = 0;
            g_prop_pos.b = &g_root_pos;
            g_prop_pos_offset.v.x = g_caster_scale.v.x + g_caster_scale.v.x;
            g_prop_pos_offset.v.z = g_caster_scale.v.z * 15.0f;
            g_prop_pos_offset.v.y = g_caster_scale.v.y * -317.0f;
        }
        Ch_SetSysMotion(g_prop_chr, 1, 177);
        Ch_MotionSetHokan(g_prop_chr, 0);
        scene->frame = 0;
        start_sound(&g_scene_ses[4], &scene->smokeMat, 4);
        while (op_oef2_sound_cue_check(2)) {
        }
        start_sound(&g_scene_ses[9], &scene->smokeMat, 9);
        op_oef2_stream_cue(op_oef2_a_get(g_model_se_oef2, OEF2_TABLE_SOUNDS, 0), 0, 2);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 12, 12, 2);
        scene->phaseTime = 0.0f;
        scene->state++;

    case 57:
        if (scene->phaseTime < 1.2f) {
            break;
        }
        g_camera_state = 70;
        scene->state++;

    case 58:
        if (scene->phaseTime < 4.45f) {
            break;
        }
        scene->propVelocity.v.z = -0.4f;
        scene->propVelocity.v.y = -1.0f;
        scene->state = 70;
        break;

    case 70:
        op_et_bindeff(g_caster_chr);
        g_camera_state = 80;
        scene->phaseTime = 0.0f;
        scene->state++;
        break;

    case 71:
        if (scene->frame < 178) {
            break;
        }
        g_camera_state = 110;
        Ch_SetSysMotion(g_caster_chr, 1, 200);
        Ch_MotionSetHokan(g_caster_chr, 0);
        while (op_oef2_sound_cue_check(2)) {
        }
        {
            EgoSe *sound = &g_scene_ses[5];

            ego_se_init(sound, &g_scene_root, &g_root_mat, &g_root_pos, g_model_se_oef2, 0);
            sound->flags |= 6;
            ego_se_start(sound, 0);
        }
        scene->frame = 0;
        scene->state = 80;
        break;

    case 80:
        if (scene->frame < 126) {
            break;
        }
        scene->state = 10000;

    case 10000:
        g_camera_state = 10000;
        scene->state++;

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
