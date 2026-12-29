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

#define SHARED_FN effect_script_work_scene_init
#define SHARED_S1 g_work_mem
#define SHARED_S2 g_particle_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 g_framebuffer_save_buf
#define SHARED_S5 g_scene
#define SHARED_S6 g_particle_heap_buf
#define SHARED_S7 g_effect_oef2_data
#define SHARED_S8 particle_mgr_init
#define SHARED_S9 tornado_init_state
#define SHARED_S10 effect_script_start
#define SHARED_S11 g_scene_script
#define SHARED_S12 g_scene_script_code
#define SHARED_S13 effect_set_map_color_mod
#define SHARED_S14 effect_task_alloc
#define SHARED_S15 tornado_script_task
#define SHARED_S16 effect_task_enqueue
#define SHARED_S17 tornado_particle_task
#include "families/bushido/script_scene_work_init.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
#undef SHARED_S12
#undef SHARED_S13
#undef SHARED_S14
#undef SHARED_S15
#undef SHARED_S16
#undef SHARED_S17
