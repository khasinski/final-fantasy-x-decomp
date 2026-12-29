/* Effect 09650 (Diamond Dust): starts the scene of the short version; 09209 is the full one. It starts two effect
 * scripts, one for the action, one for camera and sound, and one task runs both every frame. The targets are tinted
 * blue and stand still at once. After 70 frames a spark appears at a bone of the caster, then the ice shatters into
 * 100 shards with a flash and blur, and all targets take damage 12 frames later. */
#include "shared/particle/particle_config.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "group11/09209_diamond_dust/diamond_dust_scene_work.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern u8 *g_shiva_mdc;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void diamond_dust_short_init_state(void);
extern void diamond_dust_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void *animated_particle_pool_init(void *, s32);
extern void diamond_dust_script_task(P8Task *);
extern void diamond_dust_particle_task(P8Task *);

s32 diamond_dust_short_scene_start(void) {
    u8 *work_buf = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = work_buf + 0x40000;
    g_shape_packet_buf = work_buf + 0x1C0000;
    g_shiva_mdc = work_buf + 0x1E0000;
    g_scene_work = (DiamondDustWork *)(work_buf + 0x230000);
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, work_buf, 0x40000);
    diamond_dust_short_init_state();
    diamond_dust_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    task = effect_task_alloc(diamond_dust_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(work_buf + 0x220000, 0x200);
    task = effect_task_alloc(diamond_dust_particle_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
