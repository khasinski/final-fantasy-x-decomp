/* Effect 09396 (Mind Blast): start of the scene, which breaks the picture on the screen into pieces. The scene script
 * starts particles at two bones of the caster, then copies the shown frame into memory and uses it as the texture of
 * particle models that are placed in front of the camera, with a white flash and a zoom blur. 40 frames later the
 * result is applied to all targets. */
/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B00B50..0x01B00C58)
 * Load base: 0x01B00000, .text: 0x01B00B50..0x01B00C58 (1 function)
 */
#include "effect_script.h"
#include "common.h"
#include "ffx/oef2.h"
#include "p8_types.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern P8PppMgr g_particle_mgr;
extern int g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern void *g_scene_work;
extern void *g_screen_capture_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

extern void mind_blast_script_task(void);
extern void mind_blast_particles_task(void);

void particle_mgr_init(void *, void *, void *, int);
void mind_blast_work_init(void);
void mind_blast_rebind_shatter_tex0(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int);
u8 *effect_task_alloc(void *);
void effect_task_enqueue(void *);

int mind_blast_scene_init(void)
{
    u8 *buf = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    u8 *t;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = buf + 0x40000;
    g_screen_capture_buf = buf + 0xE0000;
    g_scene_work = buf + 0x148000;
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, buf, 0x40000);
    mind_blast_work_init();
    mind_blast_rebind_shatter_tex0();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(mind_blast_script_task);
    t[0x18] = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(mind_blast_particles_task);
    t[0x18] = 2;
    effect_task_enqueue(t);
    return 0;
}
