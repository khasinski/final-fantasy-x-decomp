/* Effect 09176 (Drain, Stamina Spring, Absorb, Mortibsorption): init of the scene. It reads how much HP the caster
 * absorbs, which decides the size of the final burst, dims the map to half brightness for a while and starts the task
 * that sends a trail from the target to the caster. Also used by 09177 (Drain under water) and by 09178 and 09179
 * (Osmose, Mana Spring). */
#include "beam_projectile.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/resident_api.h"
#include "drain_scene_globals.h"

extern u8 g_ovl_buf[];
extern u8 g_particle_prop_ops[];
extern int g_effect_id;
extern int g_caster_damage[4];
extern P8Fade g_screen_fades[];
extern void *g_shape_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern void *g_particle_heap_buf;

extern void shape_draw_work_reset_packet(P8Task *);
extern void drain_beam_particles_task(P8Task *);
extern void drain_beam_flight_task(P8Task *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void animated_particle_pool_init(void *, int);

int drain_beam_scene_init(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    BeamWork *work;
    P8Task *t;
    int i;
    int delay;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(&g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    {
        int *info = g_caster_damage;
        info[3] = MsGetDamageInfo(g_effect_id, effect_target_get_chr_id(-1), &info[0], &info[1], &info[2]);
    }

    work = (BeamWork *)(p + 0x190000);
    delay = 1;
    for (i = 0; i < 1; i++, work++) {
        work->target = 0;
        work->flightFrames = 12;
        work->launchDelay = delay;
        delay += 30;
        t = effect_task_alloc(drain_beam_flight_task);
        t->arg.work = work;
        effect_task_enqueue(t);
    }

    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(g_screen_fades + 1, 0.5f, 1.0f, 16, 54);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x180000, 512);
    t = effect_task_alloc(drain_beam_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
