/* One function shared by containers 09439, 09441: the includer defines SHARED_INIT_STATE, SHARED_PARTICLE_TASK, SHARED_SCENE_WORK and SHARED_SCRIPT_TASK and declares the types and externs. */
#include "ffx/oef2.h"
int effect_script_work_scene_init(void)
{
    u8 *buf = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8Task *t;

    g_ppp_packet_buf = buf + 0x40000;
    g_framebuffer_save_buf = buf + 0x140000;
    SHARED_SCENE_WORK = (SceneWork *)(buf + 0x1A8000);
    g_particle_heap_buf = buf;
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    SHARED_INIT_STATE();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(SHARED_SCRIPT_TASK);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(SHARED_PARTICLE_TASK);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
