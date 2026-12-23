#include "effect_script.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B007A0[];
extern void energy_rain_script_task(P8Task *);
extern void energy_rain_particle_task(P8Task *);
extern P8PppMgr D_01B09290;
extern void *D_01B092D0;
extern void *D_01B092D4;
extern EffectScript D_01B092D8;
extern void *D_01B09358;
extern void *D_01B0935C;
extern u8 D_01B10360[];
extern u8 D_01BD9FC0[];

extern void energy_rain_init_state(void);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);

#define SHARED_FN energy_rain_scene_start
#define SHARED_S1 D_01BD9FC0
#define SHARED_S2 D_01B09290
#define SHARED_S3 D_01B092D0
#define SHARED_S4 D_01B092D4
#define SHARED_S5 D_01B0935C
#define SHARED_S6 D_01B09358
#define SHARED_S7 D_01B10360
#define SHARED_S8 particle_mgr_init
#define SHARED_S9 energy_rain_init_state
#define SHARED_S10 effect_script_start
#define SHARED_S11 D_01B092D8
#define SHARED_S12 D_01B007A0
#define SHARED_S13 effect_set_map_color_mod
#define SHARED_S14 effect_task_alloc
#define SHARED_S15 energy_rain_script_task
#define SHARED_S16 effect_task_enqueue
#define SHARED_S17 energy_rain_particle_task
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
