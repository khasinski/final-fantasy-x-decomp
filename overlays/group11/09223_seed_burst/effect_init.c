#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/api.h"
#include "shared/ego/character/targets_init.h"
#include "shared/battle/resident_api.h"

extern int MsSetChrRot(s32, float);
extern s32 MsGetDamageResult(s32, s32, void *, void *, void *);

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_effect_id;
extern s32 g_caster_id;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoChrPos g_caster_pos;
extern EgoChrAng g_caster_ang;
extern EgoChrScl g_caster_scale;
extern EgoStdMat g_caster_mat;
extern EgoChrPos g_target_pos;
extern EgoChrAng g_target_ang;
extern EgoChrScl g_target_scale;
extern EgoStdMat g_target_mat;
extern EgoVec g_seed_scale;
extern EgoIVec g_seed_rot;
extern EgoVec g_hit_effect_scale;
extern EgoIVec g_hit_effect_rot;
extern float g_caster_yaw;
extern s32 g_attack_missed;
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_packet_buf[];
extern u8 g_work_mem[];

static __inline__ void face_target(void) {
    EgoFloat4 casterPos;
    EgoFloat4 targetPos;
    u8 targetId = g_target_ids;
    MsGetChrPos(g_caster_id, &casterPos);
    MsGetChrPos(targetId, &targetPos);
    sceVu0SubVector(&casterPos, &targetPos, &casterPos);
    g_caster_yaw = ego_vec_angle_xz(&casterPos);
    MsSetChrRot(g_caster_id, g_caster_yaw);
}

s32 seed_burst_init(int id) {
    s32 tmp;

    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    ego_task_tag_init(&g_task_tag);

    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;

    ego_ctrl_init(&g_effect_root, 0);

    ego_chr_pos_init(&g_caster_pos, &g_scene_root);
    ego_chr_ang_init(&g_caster_ang, &g_scene_root);
    ego_chr_scl_init(&g_caster_scale, &g_scene_root);
    {
        u8 casterId = (u8)g_caster_id;
        g_caster_pos.chrId = casterId;
        g_caster_ang.chrId = casterId;
        g_caster_scale.chrId = casterId;
    }
    ego_std_mat_init(&g_caster_mat, &g_scene_root, &g_root_mat, &g_caster_pos.base, &g_caster_ang.base,
                     &g_caster_scale.base);

    ego_chr_pos_init(&g_target_pos, &g_scene_root);
    ego_chr_ang_init(&g_target_ang, &g_scene_root);
    ego_chr_scl_init(&g_target_scale, &g_scene_root);
    {
        u8 targetId = g_target_ids;
        g_target_pos.chrId = targetId;
        g_target_ang.chrId = targetId;
        g_target_scale.chrId = targetId;
    }
    ego_std_mat_init(&g_target_mat, &g_scene_root, &g_root_mat, &g_target_pos.base, &g_target_ang.base,
                     &g_target_scale.base);

    ego_vec_init(&g_seed_scale, &g_scene_root);
    g_seed_scale.v.x = 1.0f;
    g_seed_scale.v.y = 1.0f;
    g_seed_scale.v.z = 1.0f;
    g_seed_scale.v.w = 0.1f;

    ego_vec_init(&g_hit_effect_scale, &g_scene_root);
    g_hit_effect_scale.v.x = 1.0f;
    g_hit_effect_scale.v.y = 1.0f;
    g_hit_effect_scale.v.z = 1.0f;
    g_hit_effect_scale.v.w = 0.6f;

    ego_ivec_init(&g_seed_rot, &g_scene_root);
    g_seed_rot.v.x = 0;
    g_seed_rot.v.y = 0;
    g_seed_rot.v.z = 0;

    face_target();

    ego_ivec_init(&g_hit_effect_rot, &g_scene_root);
    g_hit_effect_rot.v.z = 0;
    g_hit_effect_rot.v.x = 0;
    g_hit_effect_rot.v.y = (s32)((4.712389f - g_caster_yaw) * 32768.0f / 3.1415927f);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x200000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
#ifndef FFX_EFFECT_EARLY
    g_attack_missed = (MsGetDamageResult(g_effect_id, g_target_ids, &tmp, &tmp, &tmp) == 1);
#endif
    ego_effect_start_task_clear_frame();
    return 0;
}
