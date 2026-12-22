#include "p8_particle_setup.h"
#include "scene.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 D_01B00040;
extern void reels_overdrive_script_task(P8Task *);
extern void reels_overdrive_particles_task(P8Task *);
extern s32 D_01B0DEF0;
extern void *D_01B0DF7C;
extern void *D_01B0DF80;
extern u8 D_01B17DF0;
extern u8 D_01C03DD0;
extern u8 D_01C50C80[];

extern void blitz_weapon_build_mdc(void);
extern void reels_overdrive_state_reset(void);
extern void effect_set_map_color_mod(s32);
extern void particle_mgr_init(P8PppMgr *, void *, void *, s32);
extern void func_01B0D8B0(void *, s32);

void reels_overdrive_cue_extra_tex(void) {
    op_oef2_set2(&D_01C03DD0);
    effect_tex_clut_cue_range(&D_01C03DD0, 0, 0x16);
}

s32 reels_overdrive_scene_init(void) {
    P8Task *task;
    P8PppMgr *st;
    u8 *base = D_01C50C80;

    D_01B0DEF0 = 0;
    D_01B0DEF4 = base + 0x40000;
    D_01B0DF84 = base + 0x180000;
    D_01B0DF7C = base + 0x1C0000;
    D_01B0DF78 = (FlightScene *)(base + 0x1D8000);
    D_01B0DF80 = base + 0x40000;
    st = &D_01B0DEB0;
    st->cfg = P8ParticleConfig(&D_01B17DF0, 0);
    particle_mgr_init(st, &D_01B00040, base, 0x40000);
    blitz_weapon_build_mdc();
    reels_overdrive_state_reset();
    effect_set_map_color_mod(1);
    effect_sound_cue_range(&D_01C03DD0, 2, 0x16);
    task = effect_task_alloc(reels_overdrive_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    func_01B0D8B0(base + 0x1C8000, 0x200);
    task = effect_task_alloc(reels_overdrive_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
