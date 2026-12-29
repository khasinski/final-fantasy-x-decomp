/* Effect 09391 (Drain Fury): init of the scene. For every hit in the random target list of the command it starts one
 * beam that flies from that target to the caster, 25 frames after the previous one; the flight itself is the code of
 * Drain in 09176. The caster's motion waits for the last beam and the map is dimmed until the beams are done. Also
 * used by 09535 (Osmose Fury). */
#include "families/drain/beam_projectile.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/motion/motion_sequence.h"
#include "fury_packet_globals.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern P8Fade g_screen_fades[];
extern void *g_shape_packet_buf;
extern void *g_particle_heap_buf;

extern u8 *MsGetTargetRandomList2(int, int *);
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_motion_particles_anim_wait_task(P8Task *);
extern int effect_targets_find_chr_index(int);
extern void drain_beam_flight_task(P8Task *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void animated_particle_pool_init(void *, int);

int drain_fury_scene_init(void)
{
    int count;
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    u8 *list;
    BeamWork *work;
    P8Task *t;
    int i;
    int delay;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    list = MsGetTargetRandomList2(g_effect_id, &count);
    work = (BeamWork *)(p + 0x190000);
    delay = 1;
    for (i = 0; i < count; i++, work++) {
        work->target = effect_targets_find_chr_index(list[i]);
        work->flightFrames = 12;
        work->launchDelay = delay;
        delay += 25;
        t = effect_task_alloc(drain_beam_flight_task);
        t->arg.work = work;
        effect_task_enqueue(t);
    }

    {
        int d = delay - 25;
        g_caster_motion_cmds[0].arg = d;
        effect_motion_seq_init(-1, &g_caster_motion_seq, (d > 0) ? &g_caster_motion_cmds[0] : &g_caster_motion_cmds[1]);
    }
    effect_screen_fade_gray_start(&g_screen_fades[0], 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 16, delay + 20);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(p + 0x180000, 512);
    t = effect_task_alloc(effect_motion_particles_anim_wait_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
