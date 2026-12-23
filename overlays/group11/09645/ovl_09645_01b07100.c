#include "ego_init.h"

#include "ovl_resident.h"

/* Scene of the summoning; the first object is the vector that the light follows. */
typedef struct AnimaScene {
    EgoVec offset;
    u8 pad030[0xB20];
    EgoNdPart part;             /* 0x0B50 */
    EgoStdMat transform;        /* 0x0C50 */
    EgoVec position;            /* 0x0DA0 */
    EgoVec scale;               /* 0x0DD0 */
    u8 padE00[0x1BE8];
    u32 state;                  /* 0x29E8 */
    float time;                 /* 0x29EC seconds */
    float phaseTime;            /* 0x29F0 seconds */
    u32 pad29F4;
    s32 frames;                 /* 0x29F8 */
} AnimaScene;

extern struct Oef2Hdr *g_effect_oef2;
extern struct Oef2Hdr *g_sound_oef2;
extern int g_caster_id;
extern EgoVec g_root_pos;       /* default position */
extern EgoVec g_ego_unit_scale;        /* default scale */
extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern int g_camera_state;
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct Chr *g_anima_chr;
extern EgoFloat4 g_caster_btl_pos;    /* position of the summoner */
extern EgoStdMat g_caster_bone_mat;
extern EgoVec *g_anima_pos_base;
extern EgoVec g_anima_pos_offset;
extern s32 g_anima_yaw;
extern float g_anima_world_mtx[16];
extern EgoStdMat *g_anima_parent_mat;
extern struct Chr *g_caster_chr;
extern EgoVec g_caster_scale;
extern EgoIVec g_caster_rot;
extern float g_caster_local_mtx[16];
extern EgoVec g_caster_bone_pos;
extern EgoVec g_target_pos;
extern u8 g_target_ego_chr[];
extern EgoSe g_scene_ses[];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern s8 Ch_SetShadowMode(struct Chr *chr, int v);
extern void Ch_ResetMotion(void *);
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void Ch_SetSysMotion(void *, s32, s32);
extern void Ch_MotionSetHokan(void *, s32);
extern void op_et_bindeff(void *);

extern void EgoAddVec_init(void *);
extern void func_01B0A900(void *);
extern void func_01B0A7F8(void *);

static __inline__ void vec_add_init(EgoVec *add, EgoVec *vec)
{
    struct { EgoVec *add; EgoVec *vec; } m;
    m.add = add;
    m.vec = vec;
    EgoAddVec_init(&m);
}

static __inline__ void node_a900(void *node)
{
    void *m = node;
    func_01B0A900(&m);
}

static __inline__ void node_a7f8(void *node)
{
    void *m = node;
    func_01B0A7F8(&m);
}

static __inline__ void scene_se_start(EgoSe *se, EgoStdMat *frame, int index)
{
    ego_se_init(se, &g_scene_root, frame, &g_root_pos, g_sound_oef2, index);
    se->flags |= 6;
    ego_se_start(se, 0);
}

void unused_anima_summon_scene_task(EgoTaskCall *call)
{
    AnimaScene *scene = call->context;
    u8 *light = g_target_ego_chr;

    scene->time += 1.0f / 30.0f;
    scene->phaseTime += 1.0f / 30.0f;
    scene->frames++;

again:
    switch (scene->state) {
    case 0:
        scene->state = 0x36;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 0x36:
        ChN_ReadSystemMGRP(0x300F, 1);
        g_anima_chr = Ch_Allocate(0x300F);
        Ch_SetShadowMode(g_anima_chr, 0);
        Ch_ResetMotion(g_anima_chr);
        Ch_EnClip(g_anima_chr, 0);
        Ch_SetHideEffect(g_anima_chr, 1);
        Ch_SetOrgMatrix(g_anima_chr, g_anima_world_mtx);
        g_target_pos.v.x = 100.0f;
        g_target_pos.v.y = 0.0f;
        g_target_pos.v.z = -50.0f;
        Ch_SetHideEffect(g_anima_chr, 0);
        Ch_SetSysMotion(g_anima_chr, 1, 0xB2);
        Ch_MotionSetHokan(g_anima_chr, 0);
        vec_add_init(&scene->offset, &g_anima_pos_offset);
        scene->offset.v.x = 0.0f;
        scene->offset.v.y = 3.0f;
        scene->offset.v.z = 0.0f;
        scene->offset.v.w = 0.0f;
        MsSetChrVisible(g_caster_id, 1);
        Ch_SetSysMotion(g_caster_chr, 1, 0xC9);
        Ch_MotionSetHokan(g_caster_chr, 0);
        Ch_SetOrgMatrix(g_caster_chr, g_caster_local_mtx);
        g_caster_scale.v.w *= 4.0f;
        scene->frames = 0;
        scene->state++;
        scene->phaseTime = 0.0f;

    case 0x37:
        ego_vec_init(&scene->position, &g_scene_root);
        sceVu0CopyVector(&scene->position.v, &g_caster_btl_pos);
        scene->position.v.y -= 3.5f;
        ego_vec_init(&scene->scale, &g_scene_root);
        scene->scale.v.z = scene->scale.v.y = scene->scale.v.x = 1.0f;
        scene->scale.v.w = 0.35f;
        ego_std_mat_init(&scene->transform, &g_scene_root, &g_root_mat, &scene->position, &g_root_rot, &scene->scale);
        ego_part_init(&scene->part, &g_effect_root, &scene->transform, g_particle_cfg, &g_particle_heap_mgr, 2);
        scene->state++;

    case 0x38:
        ego_std_mat_init(&g_caster_bone_mat, &g_scene_root, &g_root_mat, &g_caster_bone_pos, &g_caster_rot, &g_ego_unit_scale);
        scene->offset.v.y = 0.0f;
        g_anima_parent_mat = &g_caster_bone_mat;
        g_anima_yaw = 0;
        g_anima_pos_base = &g_root_pos;
        g_anima_pos_offset.v.x = g_caster_scale.v.x * 2.0f;
        g_anima_pos_offset.v.z = g_caster_scale.v.z * 15.0f;
        g_anima_pos_offset.v.y = g_caster_scale.v.y * -317.0f;
        Ch_SetSysMotion(g_anima_chr, 1, 0xB1);
        Ch_MotionSetHokan(g_anima_chr, 0);
        scene->frames = 0;
        scene_se_start(&g_scene_ses[0], &scene->transform, 0);
        scene_se_start(&g_scene_ses[5], &scene->transform, 1);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 0xC, 0xC, 2);
        scene->state++;
        scene->phaseTime = 0.0f;

    case 0x39:
        if (scene->phaseTime < 1.2f) {
            break;
        }
        g_camera_state = 0x46;
        scene->state++;
    case 0x3A:
        if (scene->phaseTime < 4.45f) {
            break;
        }
        scene->offset.v.z = -0.4f;
        scene->offset.v.y = -1.0f;
        scene->state = 0x46;
        break;

    case 0x46:
        op_et_bindeff(g_caster_chr);
        g_camera_state = 0x50;
        scene->state++;
        scene->phaseTime = 0.0f;
        break;

    case 0x47:
        if (scene->frames < 0xB2) {
            break;
        }
        g_camera_state = 0x6E;
        Ch_SetSysMotion(g_caster_chr, 1, 0xC8);
        Ch_MotionSetHokan(g_caster_chr, 0);
        scene_se_start(&g_scene_ses[1], &scene->transform, 2);
        scene->state = 0x50;
        scene->frames = 0;
        break;

    case 0x50:
        if (scene->frames < 0x7E) {
            break;
        }
        scene->state = 0x2710;
    case 0x2710:
        g_camera_state = 0x2710;
        scene->state++;
    case 0x2711:
        Ch_ResetMotion(g_caster_chr);
        node_a900(light);
        node_a7f8(light);
        ego_task_unlink(call->task);
        break;
    }
}
