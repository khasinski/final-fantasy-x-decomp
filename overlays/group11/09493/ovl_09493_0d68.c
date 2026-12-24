#include "effect_script.h"
#include "p8_particle_setup.h"

extern u8 g_particle_prop_ops[];
extern EffectScriptWord D_01B007A8[];
extern void energy_rain_script_task(P8Task *);
extern void energy_rain_uw_particle_task(P8Task *);
extern P8PppMgr g_particle_mgr;
extern void *D_01B08DA0;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern void *g_scene_work;
extern void *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 D_01BD8DC0[];

extern void energy_rain_uw_init_state(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);

#define SHARED_FN energy_rain_scene_start
#define SHARED_S1 D_01BD8DC0
#define SHARED_S2 g_particle_mgr
#define SHARED_S3 D_01B08DA0
#define SHARED_S4 g_ppp_packet_buf
#define SHARED_S5 g_shape_packet_buf
#define SHARED_S6 g_scene_work
#define SHARED_S7 g_effect_oef2_data
#define SHARED_S8 particle_mgr_init
#define SHARED_S9 energy_rain_uw_init_state
#define SHARED_S10 effect_script_start
#define SHARED_S11 g_scene_script
#define SHARED_S12 D_01B007A8
#define SHARED_S13 effect_set_map_color_mod
#define SHARED_S14 effect_task_alloc
#define SHARED_S15 energy_rain_script_task
#define SHARED_S16 effect_task_enqueue
#define SHARED_S17 energy_rain_uw_particle_task
#include "shared/func_01B00EC8_09436.inc.c"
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
