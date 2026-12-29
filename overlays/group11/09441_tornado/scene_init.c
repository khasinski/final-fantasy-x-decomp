/* Effect 09441 (Tornado): the init starts the scene script and the particle task. A whirlwind starts at the caster
 * and moves to the middle of the enemies, where the targets are lifted and circle in it. Then the script waits for
 * the overdrive input: if it is good, a burst applies damage to all targets. In both cases the targets then drop from
 * above and take damage when they land; those that cannot be lifted take it where they stand. */
#include "shared/script/effect_script.h"
#include "ffx/oef2.h"
#include "scene.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern void *g_framebuffer_save_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

void particle_mgr_init(void *, void *, void *, int);
void tornado_init_state(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int);

#define SHARED_SCENE_WORK g_scene
#define SHARED_INIT_STATE tornado_init_state
#define SHARED_SCRIPT_TASK tornado_script_task
#define SHARED_PARTICLE_TASK tornado_particle_task
#include "families/bushido/script_scene_work_init.inc.c"
#undef SHARED_SCENE_WORK
#undef SHARED_INIT_STATE
#undef SHARED_SCRIPT_TASK
#undef SHARED_PARTICLE_TASK
