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

#define SHARED_INIT_STATE energy_rain_uw_init_state
#define SHARED_PARTICLE_TASK energy_rain_uw_particle_task
#include "group11/09436_energy_rain/energy_rain_scene_start.inc.c"
#undef SHARED_INIT_STATE
#undef SHARED_PARTICLE_TASK
