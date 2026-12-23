#include "effect_script.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0x18];
    u8 prio;
} Ovl09491Task;

extern u8 g_heap_buf[];
extern void *g_ppp_packet_buf;
extern void *g_scene_work;
extern int g_flag0;
extern P8PppMgr g_mgr;
extern u8 g_res_data[];
extern u8 g_particle_prop_ops[];
extern EffectScript g_scene_script;
extern EffectScriptWord g_seq_tbl[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void spiral_cut_init_state(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern Ovl09491Task *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(Ovl09491Task *);
extern void spiral_cut_script_task(void);
extern void spiral_cut_particle_task(void);

int effect_script_scene_init(void)
{
    u8 *heap = g_heap_buf;
    P8PppMgr *mgr = &g_mgr;
    Ovl09491Task *t;

    g_ppp_packet_buf = heap + 0x40000;
    g_scene_work = heap + 0x140000;
    g_flag0 = 0;
    mgr->cfg = P8ParticleConfig(g_res_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, heap, 0x40000);
    spiral_cut_init_state();
    effect_script_start(&g_scene_script, g_seq_tbl);
    effect_set_map_color_mod(1);

    t = effect_task_alloc(spiral_cut_script_task);
    t->prio = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(spiral_cut_particle_task);
    t->prio = 2;
    effect_task_enqueue(t);

    return 0;
}
