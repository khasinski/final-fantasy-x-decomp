/* Effect 09393 (Hellbiter): loads model 0x10AF and gives each target (three at most) its own copy of it. The scene
 * script then starts two strikes per target, about 30 frames apart: the copy appears at the target and plays its
 * motion; the first strike only shows a hit motion, the second applies the damage. The effect ends when the script,
 * the motion of the caster and the particles are done. Also used by 09635. */
/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B00C10..0x01B00DB4, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B00C10..0x01B00DB4 (3 functions)
 */
#include "effect_script.h"
#include "common.h"
#include "ffx/oef2.h"
#include "scene.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern P8Targets g_targets;
extern P8PppMgr g_particle_mgr;
extern int g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern HellbiterWork *g_scene_work;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];


void hellbiter_script_task(P8Task *a0);
void hellbiter_particles_task(P8Task *a0);
void hellbiter_work_init(void);
void effect_chr_load_start(int id);
int effect_chr_load_poll(int id);
void effect_set_map_color_mod(int a0);
P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_enqueue(P8Task *p);
void particle_mgr_init(void *a0, void *a1, void *a2, int a3);
void effect_script_start(EffectScript *, EffectScriptWord *);

void hellbiter_load_head_chr_start(void)
{
    effect_chr_load_start(0x10AF);
}

int hellbiter_load_head_chr_poll(void)
{
    return effect_chr_load_poll(0x10AF) == 1;
}

int hellbiter_scene_init(void)
{
    P8Targets *p = &g_targets;
    u8 *buf = g_work_mem;
    P8PppMgr *mgr;
    int i;
    P8Task *t;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = buf + 0x40000;
    g_scene_work = (HellbiterWork *)(buf + 0x140000);
    for (i = p->count - 1; i >= 0; i--) {
        p->ids[i + 3] = p->ids[i];
    }
    p->count += 3;
    mgr = &g_particle_mgr;
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, buf, 0x40000);
    hellbiter_work_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(hellbiter_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(hellbiter_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
