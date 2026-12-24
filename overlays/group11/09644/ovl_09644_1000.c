#include "effect_script.h"
#include "ffx/oef2.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x4];
    s32 w04;
    u8 pad08[0xD];
    u8 b15;
    u8 pad16[0xA6];
    void *pBC;
} WorkA90;

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern WorkA90 g_targets;
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern void *g_scene;
extern void *g_shape_packet_buf;
extern Oef2Hdr g_effect_oef2_data;

extern void *MsGetChrHandle(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void yojimbo_summon_short_init_state(void);
extern void yojimbo_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern void particle_obj_pool_init(void *, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);
extern void yojimbo_summon_short_script_task(P8Task *);
extern void yojimbo_summon_particle_task(P8Task *);

int yojimbo_summon_short_scene_start(void)
{
    u8 *base = g_work_mem;
    P8Task *t;
    P8PppMgr *w;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_scene = base + 0x1D1400;

    g_targets.b15 = 0x1E;
    {
        void *h = MsGetChrHandle(0x1E);
        w = &g_particle_mgr;
        g_targets.w04 = 2;
        g_targets.pBC = h;
    }
    w->cfg = op_oef2_a_get(&g_effect_oef2_data, 8, 0);
    particle_mgr_init(w, g_particle_prop_ops, base, 0x40000);
    yojimbo_summon_short_init_state();
    yojimbo_summon_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    particle_obj_pool_init(base + 0x1D0000, 0x10);

    t = effect_task_alloc(yojimbo_summon_short_script_task);
    t->group = 1;
    effect_task_enqueue(t);

    animated_particle_pool_init(base + 0x1B0000, 0x400);

    t = effect_task_alloc(yojimbo_summon_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
