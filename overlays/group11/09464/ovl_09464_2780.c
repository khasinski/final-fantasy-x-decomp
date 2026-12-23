#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "particle_scene_410.h"
#include "effect.h"
#include "ovl_resident.h"
#include "externs.h"

extern void *g_packet_buf_start;                /* end of the memory of the overlay */
extern T6_PrOps g_particle_prop_ops;
extern u8 g_work_mem[];                 /* particle memory */
extern u8 g_packet_buf[];

extern int MsSetChrRot(s32, float);
extern float ego_vec_angle_xz(EgoFloat4 *);
extern void ego_targets_init_battle(void);
extern void ronso_seed_cannon_init_stub_1(void);
extern void ronso_seed_cannon_init_stub_2(void);
extern void ego_effect_start_task_clear_frame(void);

int ronso_seed_cannon_init(void)
{
    /* DEBT(REG): keep the overlay base in s7 across resource lookups. */
    register ParticleScene410 *scene __asm__("$23") = (ParticleScene410 *)0x01B00000;

    ego_targets_init_battle();
    g_packet_buf_start = g_packet_buf;

    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.b1B = 1;
    ego_ctrl_init(&g_effect_root, 0);

    ego_chr_init(&g_ego_chrs[0], &g_scene_root, g_caster_id, 0);
    ego_chr_init(&g_ego_chrs[1], &g_scene_root, g_target_ids, 0);

    ego_chr_pos_init(&g_caster_pos, &g_scene_root);
    ego_chr_ang_init(&g_caster_ang, &g_scene_root);
    ego_chr_scl_init(&g_caster_scale, &g_scene_root);
    g_caster_pos.chrId = g_caster_id;
    g_caster_ang.chrId = g_caster_id;
    g_caster_scale.chrId = g_caster_id;
    ego_std_mat_init(&g_caster_mat, &g_scene_root, &g_root_mat, &g_caster_pos.base, &g_caster_ang.base, &g_caster_scale.base);

    ego_vec_init(&g_target_pos, &g_scene_root);
    ego_chr_get_optpos17(&g_ego_chrs[1], &g_target_pos.v);
    g_target_pos.v.w = 1.0f;
    ego_chr_ang_init(&g_target_ang, &g_scene_root);
    ego_chr_scl_init(&g_target_scale, &g_scene_root);
    g_target_ang.chrId = g_target_ids;
    g_target_scale.chrId = g_target_ids;
    ego_std_mat_init(&g_target_mat, &g_scene_root, &g_root_mat, &g_target_pos, &g_target_ang.base, &g_target_scale.base);

    {
        /* Turn the caster to the target. */
        EgoFloat4 pos, targetPos;

        MsGetChrPos(g_caster_id, &pos);
        MsGetChrPos(g_target_ids, &targetPos);
        sceVu0SubVector(&pos, &targetPos, &pos);
        MsSetChrRot(g_caster_id, ego_vec_angle_xz(&pos));

        ego_vec_init(&g_hit_effect_scale, &g_scene_root);
        g_hit_effect_scale.v.x = 1.0f;
        g_hit_effect_scale.v.y = 1.0f;
        g_hit_effect_scale.v.z = 1.0f;
        g_hit_effect_scale.v.w = 2.0f;
    }

    op_oef2_set2(scene->resource);
    g_particle_cfg = (EgoPartRes *)P8ParticleConfig(scene->resource, 0);
    _pppInitData(&g_particle_cfg->config, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg->config, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(scene->resource, 0, 1000, 2);
    op_oef2_sound_cue_multi(scene->resource, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(scene->resource, 6, 2), 0, 2);
    ronso_seed_cannon_init_stub_1();
    ronso_seed_cannon_init_stub_2();
    ego_effect_start_task_clear_frame();
    return 0;
}
