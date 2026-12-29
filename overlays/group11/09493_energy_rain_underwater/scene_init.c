/* Effect 09493 (Energy Rain, underwater): init of the scene; an effect script drives the rest. The caster swims back
 * and up in 60 frames while a particle follows the weapon, then sends out 16 curved beams that land around the centre
 * of the targets. An explosion throws back the targets that can move, small ones tumbling; they take their damage
 * when that ends, the others after 4 frames (knockback.c). 09436 is the version above water. */
#include "shared/script/effect_script.h"
#include "shared/particle/particle_config.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern void energy_rain_script_task(P8Task *);
extern void energy_rain_uw_particle_task(P8Task *);
extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern void *g_scene_work;
extern void *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void energy_rain_uw_init_state(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);

#define SHARED_FN energy_rain_scene_start
#define SHARED_S1 g_work_mem
#define SHARED_S2 g_particle_mgr
#define SHARED_S3 g_particle_heap_buf
#define SHARED_S4 g_ppp_packet_buf
#define SHARED_S5 g_shape_packet_buf
#define SHARED_S6 g_scene_work
#define SHARED_S7 g_effect_oef2_data
#define SHARED_S8 particle_mgr_init
#define SHARED_S9 energy_rain_uw_init_state
#define SHARED_S10 effect_script_start
#define SHARED_S11 g_scene_script
#define SHARED_S12 g_scene_script_code
#define SHARED_S13 effect_set_map_color_mod
#define SHARED_S14 effect_task_alloc
#define SHARED_S15 energy_rain_script_task
#define SHARED_S16 effect_task_enqueue
#define SHARED_S17 energy_rain_uw_particle_task
#include "group11/09436_energy_rain/energy_rain_scene_start.inc.c"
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
