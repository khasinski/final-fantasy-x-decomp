/* Effect 09222 (Seed Cannon): the start entry of the overlay. It builds the transforms of the caster and its target,
 * turns the caster to the target, loads the particles, textures and sounds, and starts the scene task. That task
 * fires one shot 0.85 seconds into the caster's motion. The seed flies in an arc to the target, bounces off, and
 * applies the damage when it hits. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/api.h"
#include "shared/ego/character/targets_init.h"
#include "shared/battle/resident_api.h"

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern struct Oef2Hdr *g_effect_oef2;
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
extern EgoVec g_target_pos;
extern EgoChrAng g_target_ang;
extern EgoChrScl g_target_scale;
extern EgoStdMat g_target_mat;
extern EgoVec g_hit_effect_scale;
extern EgoChr g_ego_chrs[2];
extern HeapMgr g_particle_heap_mgr;
extern HeapCfg *g_particle_cfg;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern int MsSetChrRot(s32, float);
extern void seed_cannon_init_stub_1(void);
extern void seed_cannon_init_stub_2(void);

int seed_cannon_init(int id)
{
    EgoChr *targetChr;

    ego_targets_init_battle(id);

    g_packet_buf_start = g_packet_buf;

    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);

    ego_chr_init(&g_ego_chrs[0], &g_scene_root, g_caster_id, 0);
    targetChr = &g_ego_chrs[1];
    ego_chr_init(targetChr, &g_scene_root, g_target_ids, 0);

    ego_chr_pos_init(&g_caster_pos, &g_scene_root);
    ego_chr_ang_init(&g_caster_ang, &g_scene_root);
    ego_chr_scl_init(&g_caster_scale, &g_scene_root);
    g_caster_pos.chrId = (u8)g_caster_id;
    g_caster_ang.chrId = (u8)g_caster_id;
    g_caster_scale.chrId = (u8)g_caster_id;
    ego_std_mat_init(&g_caster_mat, &g_scene_root, &g_root_mat, &g_caster_pos.base, &g_caster_ang.base,
                     &g_caster_scale.base);

    ego_vec_init(&g_target_pos, &g_scene_root);
    ego_chr_get_optpos17(targetChr, &g_target_pos.v);
    g_target_pos.v.w = 1.0f;

    ego_chr_ang_init(&g_target_ang, &g_scene_root);
    ego_chr_scl_init(&g_target_scale, &g_scene_root);
    g_target_ang.chrId = g_target_ids;
    g_target_scale.chrId = g_target_ids;
    ego_std_mat_init(&g_target_mat, &g_scene_root, &g_root_mat, &g_target_pos, &g_target_ang.base,
                     &g_target_scale.base);

    {
        EgoFloat4 casterPos;
        EgoFloat4 targetPos;
        MsGetChrPos(g_caster_id, &casterPos);
        MsGetChrPos(g_target_ids, &targetPos);
        sceVu0SubVector(&casterPos, &targetPos, &casterPos);
        MsSetChrRot(g_caster_id, ego_vec_angle_xz(&casterPos));
    }

    ego_vec_init(&g_hit_effect_scale, &g_scene_root);
    g_hit_effect_scale.v.x = 1.0f;
    g_hit_effect_scale.v.y = 1.0f;
    g_hit_effect_scale.v.z = 1.0f;
    g_hit_effect_scale.v.w = 0.8f;

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(g_effect_oef2, OEF2_TABLE_SOUNDS, 2), 0, 2);
    seed_cannon_init_stub_1();
    seed_cannon_init_stub_2();
    ego_effect_start_task_clear_frame();
    return 0;
}
