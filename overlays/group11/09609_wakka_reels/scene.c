#include "shared/particle/particle_config.h"
#include "shared/battle/overdrive/reels_scene_work.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/packet/packet_state.h"

extern u8 g_particle_prop_ops;
extern void reels_overdrive_script_task(P8Task *);
extern void reels_overdrive_particles_task(P8Task *);
extern void *g_particle_heap_buf;
extern void *g_weapon_mdc;
extern void *g_framebuffer_save_buf;
extern u8 g_effect_oef2_data;
extern u8 g_tex_se_oef2_data;
extern u8 g_work_mem[];

extern void blitz_weapon_build_mdc(void);
extern void reels_overdrive_state_reset(void);
extern void effect_set_map_color_mod(s32);
extern void particle_mgr_init(P8PppMgr *, void *, void *, s32);
extern void *animated_particle_pool_init(void *, s32);

void reels_overdrive_cue_extra_tex(void) {
    op_oef2_set2(&g_tex_se_oef2_data);
    effect_tex_clut_cue_range(&g_tex_se_oef2_data, 0, 0x16);
}

s32 reels_overdrive_scene_init(void) {
    P8Task *task;
    P8PppMgr *mgr;
    u8 *base = g_work_mem;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x180000;
    g_weapon_mdc = base + 0x1C0000;
    g_scene = (ReelsScene *)(base + 0x1D8000);
    g_framebuffer_save_buf = base + 0x40000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(mgr, &g_particle_prop_ops, base, 0x40000);
    blitz_weapon_build_mdc();
    reels_overdrive_state_reset();
    effect_set_map_color_mod(1);
    effect_sound_cue_range(&g_tex_se_oef2_data, 2, 0x16);
    task = effect_task_alloc(reels_overdrive_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(base + 0x1C8000, 0x200);
    task = effect_task_alloc(reels_overdrive_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
