/* Effect 09209 (Diamond Dust): starts the scene. It sets up the particle manager, the camera and a copy of the
 * caster's model, then starts two effect scripts: one runs the ice blocks, blurs and the shatter, the other the
 * camera and the sounds. One task runs both scripts every frame, a second one updates the particles and ends the
 * effect. The targets turn blue and slow down, and take damage shortly after the shatter. */
#include "p8_particle_setup.h"
#include "effect_script.h"
#include "common.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8PppMgr g_particle_mgr;
extern int g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern u8 *g_scene_work;
extern u8 *g_shiva_mdc;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];

extern void diamond_dust_script_task(void);
extern void diamond_dust_particle_task(void);
extern void diamond_dust_init_state(void);
extern void diamond_dust_capture_shiva_mdc(void);
extern void diamond_dust_camera_init(void);
extern void effect_set_map_color_mod(int);
extern u8 *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(void *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void animated_particle_pool_init(void *, int);

int diamond_dust_scene_start(void)
{
    u8 *s1 = g_work_mem;
    P8PppMgr *s0;
    u8 *p;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = s1 + 0x40000;
    g_shape_packet_buf = s1 + 0x1C0000;
    g_shiva_mdc = s1 + 0x1E0000;
    g_scene_work = s1 + 0x230000;
    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, s1, 0x40000);
    diamond_dust_init_state();
    diamond_dust_capture_shiva_mdc();
    diamond_dust_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    effect_set_map_color_mod(1);
    p = effect_task_alloc(diamond_dust_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);
    animated_particle_pool_init(s1 + 0x220000, 0x200);
    p = effect_task_alloc(diamond_dust_particle_task);
    p[0x18] = 2;
    effect_task_enqueue(p);
    return 0;
}
