#include "shared/particle/particle_resource_bindings.h"
#include "attack_objects.h"
#include "shared/battle/resident_api.h"

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern SceneController g_camisade_scene;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

extern void ego_targets_init_battle(int);
extern void camisade_scene_task(EgoTaskCall *);
extern void EgoShake_init(void *);
extern void effect_clear_screen_offset(void *);

static __inline__ void screen_shake_init(ScreenShake *shake, EgoNode *parent)
{
    struct { ScreenShake *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

static __inline__ void screen_shake_clear_offset(ScreenShake *shake)
{
    ScreenShake *m = shake;
    effect_clear_screen_offset(&m);
}

void camisade_scene_start(SceneController *w)
{
    ego_task_init(&w->task, camisade_scene_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    w->frame = 0;
    w->state = 0;
}

int camisade_effect_init(int effect_id)
{
    ego_targets_init_battle(effect_id);
    g_packet_buf_start = g_packet_buf;
    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);
    screen_shake_init(&g_screen_shake, &g_scene_root);
    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, 8, 0);
    _pppInitData(&g_particle_cfg->config, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg->config, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    camisade_scene_start(&g_camisade_scene);
    return 0;
}

int camisade_effect_fini(void)
{
    ego_node_detach(&g_screen_shake.node);
    screen_shake_clear_offset(&g_screen_shake);
    return 0;
}
