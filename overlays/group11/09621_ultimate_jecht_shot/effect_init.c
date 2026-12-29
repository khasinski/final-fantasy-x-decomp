#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shot_work.h"
#include "shared/battle/resident_api.h"

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern EgoTaskTag g_task_tag;
extern EgoTaskTag g_precam_task_tag;
extern ScreenShake g_screen_shake;
extern JechtShotCamera g_camera_task;
extern EgoChr g_caster_ego_chr;               /* the caster */
extern JechtShot g_scene_task;
extern u8 g_packet_buf[];
extern u8 g_work_mem[];

extern void ego_targets_init_battle(int id);
extern void EgoShake_init(void *);
extern void jecht_shot_camera_start(JechtShotCamera *, EgoChr *, ScreenShake *);
extern void jecht_shot_scene_start(JechtShot *, EgoChr *, ScreenShake *);

static __inline__ void screen_shake_init(ScreenShake *shake, EgoNode *parent)
{
    struct { ScreenShake *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

s32 jecht_shot_init(int id)
{
    ego_targets_init_battle(id);
    g_packet_buf_start = g_packet_buf;
    ego_task_tag_init(&g_task_tag);
    ego_task_tag_init(&g_precam_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_precam_scene_root, 0);
    g_precam_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);
    ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
    screen_shake_init(&g_screen_shake, &g_scene_root);
    ego_blur_init(&g_screen_blur, &g_effect_root, &g_root_pos, &g_root_mat);
    g_screen_blur.fade.currentColor[0] = g_screen_blur.fade.currentColor[1] = g_screen_blur.fade.currentColor[2] =
        g_screen_blur.fade.targetColor[0] = g_screen_blur.fade.targetColor[1] = g_screen_blur.fade.targetColor[2] = 128.0f;
    g_screen_blur.fade.currentColor[3] = g_screen_blur.fade.targetColor[3] = 0.0f;
    g_screen_blur.fade.targetScalar = g_screen_blur.fade.currentScalar = 1.0f;
    op_oef2_set2(g_effect_oef2);
    op_oef2_set2(g_tex_se_oef2);
    g_particle_cfg = (EgoPartRes *)P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(&g_particle_cfg->config, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg->config, g_work_mem, 0x00100000);
    op_oef2_tex_clut_cue_multi(g_tex_se_oef2, 0, 10, 2);
    op_oef2_sound_cue_multi(g_tex_se_oef2, 0, 1000, 2);
    ChN_ReadSystemMGRPstart(0x301E, 1);
    Ch_DataRead(0x301E);
    jecht_shot_camera_start(&g_camera_task, &g_caster_ego_chr, &g_screen_shake);
    jecht_shot_scene_start(&g_scene_task, &g_caster_ego_chr, &g_screen_shake);
    return 0;
}
