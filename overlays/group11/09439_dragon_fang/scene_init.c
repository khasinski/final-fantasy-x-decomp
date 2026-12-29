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

#define SHARED_FN effect_script_work_scene_init
#define SHARED_S1 g_work_mem
#define SHARED_S2 g_particle_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 g_framebuffer_save_buf
#define SHARED_S5 g_scene_work
#define SHARED_S6 g_particle_heap_buf
#define SHARED_S7 g_effect_oef2_data
#define SHARED_S8 particle_mgr_init
#define SHARED_S9 dragon_fang_init_state
#define SHARED_S10 effect_script_start
#define SHARED_S11 g_scene_script
#define SHARED_S12 g_scene_script_code
#define SHARED_S13 effect_set_map_color_mod
#define SHARED_S14 effect_task_alloc
#define SHARED_S15 dragon_fang_script_task
#define SHARED_S16 effect_task_enqueue
#define SHARED_S17 dragon_fang_particle_task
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
