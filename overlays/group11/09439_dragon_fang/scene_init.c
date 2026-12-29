/* Effect 09439 (Dragon Fang): the init starts the scene script and the particle task of script.c. The script
 * waits for the overdrive input first; then a particle starts in front of the caster, and one burst after the other
 * appears at the targets, each with damage and a screen shake. If the input was good, other burst particles are used,
 * the shakes are stronger and the battle map is dark from the first particle until after the bursts begin. */
/* EE Battle-Effect Overlay: group 0x11, file 09439 (0x01B015E8..0x01B016E8)
 * Load base: 0x01B00000, .text: 0x01B015E8..0x01B016E8 (1 function)
 */
#include "shared/script/effect_script.h"
#include "ffx/oef2.h"
#include "scene.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void *g_particle_heap_buf;
extern EffectScript g_scene_script;
extern void *g_framebuffer_save_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

void particle_mgr_init(P8PppMgr *, void *, void *, int);
void dragon_fang_init_state(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

#define SHARED_SCENE_WORK g_scene_work
#define SHARED_INIT_STATE dragon_fang_init_state
#define SHARED_SCRIPT_TASK dragon_fang_script_task
#define SHARED_PARTICLE_TASK dragon_fang_particle_task
#include "families/bushido/script_scene_work_init.inc.c"
#undef SHARED_SCENE_WORK
#undef SHARED_INIT_STATE
#undef SHARED_SCRIPT_TASK
#undef SHARED_PARTICLE_TASK
