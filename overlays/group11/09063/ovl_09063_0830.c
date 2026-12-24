#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x2C];
    int w2C;
    u8 pad30[0x10];
} OvlSlot40_09063_0830;

extern u8 g_work_mem[];
extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern void *g_coins;
extern OvlSlot40_09063_0830 *g_drifting_coins;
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
    u8 *p;
    P8PppMgr *mgr;
    OvlSlot40_09063_0830 *s;
    int i;
    int idx;
    P8Task *t;

    p = g_work_mem;
    g_particle_heap_buf = p;
    g_drifting_coins = (OvlSlot40_09063_0830 *)(p + 0x147680);
    g_ppp_packet_buf = p + 0x40000;
    g_coins = p + 0x140000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    s = g_drifting_coins;
    for (i = 0; i < 24; i++, s++) {
        s->w2C = 0;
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
