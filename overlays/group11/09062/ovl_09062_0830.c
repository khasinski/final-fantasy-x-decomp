#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x3C];
    int w3C;
    u8 pad40[0x10];
} OvlSlot50_09062_0830;

extern u8 g_work_1b7d5c0[];
extern P8PppMgr g_mgr_6540;
extern void *g_ptr_6580;
extern void *g_ptr_6584;
extern void *g_ptr_6128;
extern OvlSlot50_09062_0830 *g_ptr_612c;
extern u8 g_res_c3f0[];
extern u8 g_data_0040[];
extern P8Motion g_ovl_6108;
extern const P8MotCmd g_data_03b8[];
extern int g_tbl_2e8[];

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
    u8 *p;
    P8PppMgr *mgr;
    OvlSlot50_09062_0830 *s;
    int i;
    int idx;
    P8Task *t;

    p = g_work_1b7d5c0;
    g_ptr_6580 = p;
    g_ptr_612c = (OvlSlot50_09062_0830 *)(p + 0x147680);
    g_ptr_6584 = p + 0x40000;
    g_ptr_6128 = p + 0x140000;
    mgr = &g_mgr_6540;
    mgr->cfg = P8ParticleConfig(g_res_c3f0, 0);
    particle_mgr_init(mgr, g_data_0040, g_ptr_6580, 0x40000);
    s = g_ptr_612c;
    for (i = 0; i < 24; i++, s++) {
        s->w3C = 0;
    }
    effect_motion_seq_init(-1, &g_ovl_6108, g_data_03b8);
    effect_motion_seq_update(&g_ovl_6108);
    effect_task_enqueue(effect_task_alloc(spare_change_bounce_coins_task));
    idx = effect_get_caster_chr_id();
    t = effect_task_alloc(spare_change_throw_coins_task);
    t->arg.value = g_tbl_2e8[idx];
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
