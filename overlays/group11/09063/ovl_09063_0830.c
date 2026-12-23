#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x2C];
    int w2C;
    u8 pad30[0x10];
} OvlSlot40_09063_0830;

extern u8 g_work_1b8d480[];
extern P8PppMgr g_mgr_6420;
extern void *g_ptr_6460;
extern void *g_ptr_6464;
extern void *g_ptr_6008;
extern OvlSlot40_09063_0830 *g_ptr_600c;
extern u8 g_res_c2b0[];
extern u8 g_data_0040[];
extern P8Motion g_ovl_5fe8;
extern const P8MotCmd g_data_03b8[];
extern int g_tbl_2e8[];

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

    p = g_work_1b8d480;
    g_ptr_6460 = p;
    g_ptr_600c = (OvlSlot40_09063_0830 *)(p + 0x147680);
    g_ptr_6464 = p + 0x40000;
    g_ptr_6008 = p + 0x140000;
    mgr = &g_mgr_6420;
    mgr->cfg = P8ParticleConfig(g_res_c2b0, 0);
    particle_mgr_init(mgr, g_data_0040, g_ptr_6460, 0x40000);
    s = g_ptr_600c;
    for (i = 0; i < 24; i++, s++) {
        s->w2C = 0;
    }
    effect_motion_seq_init(-1, &g_ovl_5fe8, g_data_03b8);
    effect_motion_seq_update(&g_ovl_5fe8);
    effect_task_enqueue(effect_task_alloc(spare_change_uw_drift_coins_task));
    idx = effect_get_caster_chr_id();
    t = effect_task_alloc(spare_change_uw_throw_coins_task);
    t->arg.value = g_tbl_2e8[idx];
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
