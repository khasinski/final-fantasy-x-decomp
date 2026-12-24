/* Group 11 effect 09641 (Aerospark under water): the target, the hits of the sparks, their light and sound. */
#include "../../ego_scene_calls.h"
#include "ovl_resident.h"

typedef struct SceneWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames;            /* 0x28 */
    s32 stateFrames;            /* 0x2C */
} SceneWork;

/* The work of aerospark_uw_camera_task, see ovl_09641_b828.c. */
typedef struct CameraWork {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float speed;                /* 0x1C */
    u8 pad20[0x14];
    s32 totalFrames;            /* 0x34 */
    s32 stateFrames;            /* 0x38 */
} CameraWork;

extern struct Oef2Hdr *g_effect_oef2;  /* resources of the effect */
extern int D_01B00B78[];        /* bones that are hit */
extern int g_caster_id;          /* target */
extern EgoVec g_root_pos;       /* position 0 */
extern EgoVec D_01B00CD0;       /* scale 1 */
extern EgoIVec g_root_rot;      /* rotation 0 */
extern EgoStdMat g_root_mat;    /* world */
extern EgoNode g_scene_root;      /* parent of the positions, matrices and sounds */
extern EgoNode g_effect_root;      /* parent of the blur and the particles */
extern BlurNode g_scene_blur;
extern EgoBoneMat g_caster_bone_mat;
extern ModelLight g_bg_light;
extern EgoChr g_target_ego_chr[];     /* caster, target */
extern SceneTranslation g_offset_positions[];
extern EgoVec g_caster_bone_part_scale;
extern EgoVec g_scene_vecs_tail[];
extern EgoIVec g_scene_rots[];
extern EgoStdMat g_scene_mats[];
extern EgoNdPart g_caster_bone_part[];
extern EgoSe g_cast_start_se[];
extern CameraWork g_camera_task;
extern struct HeapMgr D_01B1A040;
extern EgoPartRes *g_particle_cfg;

extern void op_et_bindeff(Chr *);
extern void Ch_MotionSetHokan(Chr *, int);

void aerospark_uw_scene_task(EgoTaskCall *call)
{
    EgoFloat4 matrix[4];        /* not used */
    EgoFloat4 position;
    EgoFloat4 vector;           /* not used */
    s32 i;
    EgoChr *caster = &g_target_ego_chr[0];
    EgoChr *target = &g_target_ego_chr[1];
    EgoStdMat *casterMat = &g_scene_mats[3];
    SceneTranslation *focus = &g_offset_positions[1];
    EgoIVec *targetAngles = &g_scene_rots[3];
    SceneWork *work = call->context;
    BlurNode *blur = &g_scene_blur;

loop:
    switch (work->state) {
    case 0:
        ego_rt_pos2_init(&g_offset_positions[0], &g_scene_root, casterMat);
        g_offset_positions[0].translation[0] = 0.0f;
        g_offset_positions[0].translation[1] = -50.0f;
        g_offset_positions[0].translation[2] = 70.0f;
        work->stateFrames = 0;
        work->state++;
        break;
    case 1:
        if (work->stateFrames >= 2) {
            work->state = 90;
        }
        break;
    case 90:
        TkSetVibrateStream(7, 2, op_oef2_a_get(g_effect_oef2, 5, 0));
        {
            EgoVec *targetPosition = &g_scene_vecs_tail[4];
            EgoIVec *angles = &g_scene_rots[3];
            EgoVec *scale = &g_scene_vecs_tail[5];
            EgoStdMat *mat = &g_scene_mats[4];
            SceneTranslation *start = &g_offset_positions[0];
            EgoFloat4 unused;

            ego_vec_init(targetPosition, &g_scene_root);
            targetPosition->v.x = start->translation[0];
            targetPosition->v.y = start->translation[1] + 5.0f;
            targetPosition->v.z = start->translation[2] + 45.0f;
            targetPosition->v.w = 1.0f;
            ego_ivec_init(angles, &g_scene_root);
            angles->v.x = -0x1800;
            angles->v.y = 0;
            angles->v.z = 0;
            ego_vec_init(scale, &g_scene_root);
            ego_std_mat_init(mat, &g_scene_root, casterMat, targetPosition, angles, scale);

            ego_chr_init(target, &g_scene_root, g_caster_id, 0);
            ego_chr_set_org_mtx(target, mat);
            ego_chr_play_motion(target, 176);
            ego_chr_get_scale(target, &scale->v);
            ego_chr_set_hide(target, 0);
            ego_chr_set_draw_en_effect(target, 1);
            op_et_bindeff(target->chr);
        }
        {
            EgoBoneMat *boneMat = &g_caster_bone_mat;

            ego_bone_mat_init(boneMat, &g_scene_root, &g_root_pos, &g_root_rot, &D_01B00CD0);
            /* DEBT(TYPE): retail loads chr before it stores bone, as if both had one type; the union does that. */
            ((P5Val *)&boneMat->bone)->i = 114;
            boneMat->chr = target->chr;
            ego_rt_pos2_init(focus, &g_scene_root, &boneMat->base);
            focus->translation[0] = 0.5f;
            focus->translation[1] = 5.0f;
            focus->translation[2] = 0.0f;
            ego_se_init(&g_cast_start_se[0], &g_scene_root, &g_caster_bone_mat.base, &g_root_pos, g_effect_oef2, 1);
            ego_se_start(&g_cast_start_se[0], 0);
        }
        ego_blur_init(blur, &g_effect_root, &g_root_pos, &g_root_mat);
        blur->fade.currentColor[0] = blur->fade.currentColor[1] = blur->fade.currentColor[2] = 128.0f;
        blur->fade.currentColor[3] = 0.0f;
        blur->fade.targetColor[0] = blur->fade.targetColor[1] = blur->fade.targetColor[2] = 128.0f;
        blur->fade.targetColor[3] = 0.0f;
        blur->fade.currentScalar = 1.0f;
        blur->fade.targetScalar = 1.0f;
        ego_blur_start_fade(blur, 0, 1.0f, 1.0f);
        work->state++;
        break;
    case 91: {
        EgoVec *targetPosition = &g_scene_vecs_tail[4];

        targetPosition->v.x = -10.0f;
        targetPosition->v.y = 0.0f;
        targetPosition->v.z = -60.0f;
        targetPosition->v.w = 1.0f;
        targetAngles->v.x = 0;
        MsEffectSetMotion(g_caster_id, 179);
        Ch_MotionSetHokan(target->chr, 0);
        work->stateFrames = 0;
        work->state++;
        break;
    }
    case 92:
        if (work->stateFrames >= 32) {
            EgoVec *scale = &g_scene_vecs_tail[3];

            ego_vec_init(scale, &g_scene_root);
            scale->v.x = scale->v.y = scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            for (i = 0; i < 2; i++) {
                EgoVec *spark = &g_scene_vecs_tail[7 + i];
                EgoStdMat *mat = &g_scene_mats[8 + i];
                EgoNdPart *part = &g_caster_bone_part[5 + i];

                ego_vec_init(spark, &g_scene_root);
                ego_chr_get_bone_pos(target, D_01B00B78[i], &spark->v);
                spark->v.w = 1.0f;
                ego_std_mat_init(mat, &g_scene_root, &g_root_mat, spark, &g_root_rot, scale);
                mat->order = 1;
                ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &D_01B1A040, 5);
            }
            work->stateFrames = 0;
            work->state++;
        }
        break;
    case 93:
        if (work->stateFrames >= 50) {
            blur->fade.currentColor[3] = 0.0f;
            blur->fade.targetColor[3] = 80.0f;
            blur->fade.currentScalar = 1.0f;
            blur->fade.targetScalar = 0.95f;
            blur->position = &focus->node;
            ego_blur_start_fade(blur, 0, 1.0f / 45.0f, 1.0f);
            work->state++;
        }
        break;
    case 94:
        if (work->stateFrames >= 53) {
            EgoVec *scale = &g_caster_bone_part_scale;
            EgoStdMat *mat = &g_scene_mats[0];

            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.35f * 0.35f;
            ego_std_mat_init(mat, &g_scene_root, &g_root_mat, &focus->node, &g_root_rot, scale);
            focus->translation[1] = 2.5f;
            ego_se_init(&g_cast_start_se[5], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 2);
            ego_se_start(&g_cast_start_se[5], 0);
            work->state++;
        }
        break;
    case 95:
        if (work->stateFrames >= 60) {
            EgoStdMat *mat = &g_scene_mats[0];

            ego_part_init(&g_caster_bone_part[0], &g_effect_root, mat, g_particle_cfg, &D_01B1A040, 8);
            ego_se_init(&g_cast_start_se[4], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_cast_start_se[4], 0);
            work->state++;
        }
        break;
    case 96:
        if (work->stateFrames >= 100) {
            g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f;
            g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);
            work->state++;
        }
        break;
    case 97:
        if (work->stateFrames >= 125) {
            work->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        work->state = 10001;
        work->stateFrames = 0;
        /* fallthrough */
    case 10001:
        g_camera_task.state = 10000;
        work->state++;
        break;
    case 10002:
        ego_node_detach(&blur->node);
        ego_part_free(&g_caster_bone_part[0]);
        ego_part_stop(&g_caster_bone_part[0]);
        ego_chr_get_btl_pos(caster, &position);
        ego_chr_set_pos(caster, &position);
        ego_chr_detach(caster);
        ego_chr_restore(caster);
        ego_chr_get_btl_pos(target, &position);
        ego_chr_set_pos(target, &position);
        target->i6C = 0;
        ego_chr_detach(target);
        ego_chr_restore(target);
        ego_task_unlink(call->task);
        break;
    }

    work->stateFrames++;
    work->totalFrames++;
}
