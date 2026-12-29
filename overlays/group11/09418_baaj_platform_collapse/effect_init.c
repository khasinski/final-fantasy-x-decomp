/* Effect 09418: event scene effect in which Tidus falls into the water. One task starts seven particle effects on the
 * water surface. Another watches the height of Tidus: it starts one more effect just above the surface before he
 * arrives, and when he passes the surface it stops these and starts the final effects at the point where he fell in
 * and at a fixed place. No battle command uses it. */
#include "scene.h"

#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"
extern void *g_packet_buf_start;
extern u8 g_particle_prop_ops[];
extern void *g_effect_oef2;
extern EgoTaskTag g_task_tag;
extern CollapseDebris g_tidus_fall_task;
extern CollapseScene g_scene_task;
extern u8 g_work_mem;
extern u8 g_packet_buf;

extern void ego_targets_init_simple(int id);
extern void geosgano_collapse_debris_start(CollapseDebris *);
extern void geosgano_collapse_scene_task(EgoTaskCall *);

void geosgano_collapse_scene_start(CollapseScene *scene)
{
    ego_task_init(&scene->task, geosgano_collapse_scene_task, scene);
    ego_task_push_back(&g_task_tag, &scene->task);
    scene->state = 0;
    scene->seconds[0] = scene->seconds[1] = 0.0f;
    scene->frames = 0;
}

int geosgano_collapse_init(int id)
{
    ego_targets_init_simple(id);
    g_packet_buf_start = &g_packet_buf;
    ego_task_tag_init(&g_task_tag);
    ego_ctrl_init(&g_scene_root, 0);
    g_scene_root.pausable = 1;
    ego_ctrl_init(&g_effect_root, 0);

    op_oef2_set2(g_effect_oef2);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(&g_particle_cfg->config, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, &g_particle_cfg->config, &g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 2);
    op_oef2_sound_cue_multi(g_effect_oef2, 0, 1000, 2);
    geosgano_collapse_debris_start(&g_tidus_fall_task);
    geosgano_collapse_scene_start(&g_scene_task);
    return 0;
}
