#include "effect_script.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0x18];
    u8 prio;
} Ovl09491Task;

extern u8 g_heap_buf[];
extern void *g_ptr1;
extern void *g_work;
extern int g_flag0;
extern P8PppMgr g_mgr;
extern u8 g_res_data[];
extern u8 g_hdr_40[];
extern EffectScript g_seq;
extern EffectScriptWord g_seq_tbl[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void ovl_setup(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern Ovl09491Task *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(Ovl09491Task *);
extern void ovl_task1(void);
extern void ovl_task2(void);

int effect_script_scene_init(void)
{
    u8 *heap = g_heap_buf;
    P8PppMgr *mgr = &g_mgr;
    Ovl09491Task *t;

    g_ptr1 = heap + 0x40000;
    g_work = heap + 0x140000;
    g_flag0 = 0;
    mgr->cfg = P8ParticleConfig(g_res_data, 0);
    particle_mgr_init(mgr, g_hdr_40, heap, 0x40000);
    ovl_setup();
    effect_script_start(&g_seq, g_seq_tbl);
    effect_set_map_color_mod(1);

    t = effect_task_alloc(ovl_task1);
    t->prio = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(ovl_task2);
    t->prio = 2;
    effect_task_enqueue(t);

    return 0;
}
