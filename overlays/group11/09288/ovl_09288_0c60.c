/* Effect 09288 (Appear): Shows two particle effects at one fixed point of the map, the second one 140 frames after
 * the first and turned by 90 degrees. Each has its own particle manager and its own particle data from the archive of
 * the overlay. The scene uses no position of the caster or the targets and ends when both managers are done. */
#include "ffx/oef2.h"
#include "p8_types.h"

extern u8 g_particle_prop_ops_cfg0[];
extern u8 g_particle_prop_ops_cfg1[];
extern void boss_appear_main_task(P8Task *);
extern P8PppMgr g_particle_mgrs[];
extern P8PObj g_appear_particles[];
extern u8 *g_particle_heap_bufs[2];
extern void *g_ppp_packet_bufs[2];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_heap_mem_cfg0[];
extern u8 g_ppp_packet_mem_cfg0[];
extern u8 g_particle_heap_mem_cfg1[];
extern u8 g_ppp_packet_mem_cfg1[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 boss_appear_scene_init(void)
{
    P8PppMgr *mgr = g_particle_mgrs;
    P8PObj *sub;

    g_particle_heap_bufs[0] = g_particle_heap_mem_cfg0;
    g_ppp_packet_bufs[0] = g_ppp_packet_mem_cfg0;
    g_particle_heap_bufs[1] = g_particle_heap_mem_cfg1;
    g_ppp_packet_bufs[1] = g_ppp_packet_mem_cfg1;

    mgr->cfg = op_oef2_a_get((struct Oef2Hdr *)g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops_cfg0, g_particle_heap_bufs[0], 0x80000);
    sub = g_appear_particles;
    particle_mgr_start(mgr, sub, 0, 0, 0, 0, 0.01f);
    sub->trans.f[0] = -90.0f;
    sub->trans.f[1] = -159.3f;
    sub->trans.f[2] = 566.0f;

    mgr++;
    mgr->cfg = op_oef2_a_get((struct Oef2Hdr *)g_effect_oef2_data, OEF2_TABLE_PARTICLES, 1);
    sub++;
    particle_mgr_init(mgr, g_particle_prop_ops_cfg1, g_particle_heap_bufs[1], 0x80000);
    particle_mgr_start(mgr, sub, 0, 0x8C, 0, 0, 0.09f);
    sub->trans.f[2] = 566.0f;
    sub->trans.f[0] = -90.0f;
    sub->trans.f[1] = -159.3f;
    sub->rot.v.y = -1.5707963705062866f;

    effect_task_enqueue(effect_task_alloc(boss_appear_main_task));
    return 0;
}
