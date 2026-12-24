/* Effect 09063 (Spare Change, underwater): sets up the coin throw and starts two tasks. ovl_09063_0978.c breaks the
 * gil amount of the command into up to 24 coins worth 1000 to 1 gil and throws them from a bone of the caster at the
 * first target. When coin 0 hits, the damage is applied; ovl_09063_0fe8.c then lets the coins spin, sink slowly
 * without a floor and fade out, where 09062 (above water) makes them bounce. */
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "scene.h"

extern SpareChangeUwScene g_work_mem;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern int g_throw_delay_frames[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int effect_get_caster_chr_id(void);
extern void spare_change_uw_drift_coins_task(P8Task *);
extern void spare_change_uw_throw_coins_task(P8Task *);

int spare_change_uw_scene_init(void)
{
    SpareChangeUwScene *scene;
    P8PppMgr *mgr;
    DriftingCoin *s;
    int i;
    int idx;
    P8Task *t;

    scene = &g_work_mem;
    g_particle_heap_buf = scene->particleHeap;
    g_drifting_coins = scene->drifting;
    g_ppp_packet_buf = scene->packets;
    g_coins = scene->coins;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    s = g_drifting_coins;
    for (i = 0; i < 24; i++, s++) {
        s->fadeFrames = 0;
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_motion_seq_update(&g_caster_motion_seq);
    effect_task_enqueue(effect_task_alloc(spare_change_uw_drift_coins_task));
    idx = effect_get_caster_chr_id();
    t = effect_task_alloc(spare_change_uw_throw_coins_task);
    t->arg.value = g_throw_delay_frames[idx];
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
