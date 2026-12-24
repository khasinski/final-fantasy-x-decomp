/* Effect 09062 (Spare Change): sets up the coin throw above water and starts two tasks. ovl_09062_0978.c breaks the
 * gil amount of the command into up to 24 coins worth 1000 to 1 gil and throws them from a bone of the caster at the
 * first target, after a delay that depends on the character. The hit of coin 0 applies the damage; ovl_09062_1250.c
 * lets the coins bounce on the ground and fade out. 09063 is the underwater version. */
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "scene.h"

extern SpareChangeScene g_work_mem;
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
extern void spare_change_bounce_coins_task(P8Task *);
extern void spare_change_throw_coins_task(P8Task *);

int spare_change_scene_init(void)
{
    SpareChangeScene *scene;
    P8PppMgr *mgr;
    BouncingCoin *s;
    int i;
    int idx;
    P8Task *t;

    scene = &g_work_mem;
    g_particle_heap_buf = scene->particleHeap;
    g_bouncing_coins = scene->bouncing;
    g_ppp_packet_buf = scene->packets;
    g_coins = scene->coins;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    s = g_bouncing_coins;
    for (i = 0; i < 24; i++, s++) {
        s->fadeFrames = 0;
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_motion_seq_update(&g_caster_motion_seq);
    effect_task_enqueue(effect_task_alloc(spare_change_bounce_coins_task));
    idx = effect_get_caster_chr_id();
    t = effect_task_alloc(spare_change_throw_coins_task);
    t->arg.value = g_throw_delay_frames[idx];
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
