#include "effect_script.h"
#include "ffx/oef2.h"
#include "scene.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B005B0[];
extern void *D_01B09320;
extern void *D_01B09324;
extern EffectScript D_01B09328;
extern void *D_01B093AC;
extern Oef2Hdr D_01B10250;
extern u8 D_01C01380[];

void particle_mgr_init(void *, void *, void *, int);
void tornado_init_state(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int);

#define SHARED_FN effect_script_work_scene_init
#define SHARED_S1 D_01C01380
#define SHARED_S2 D_01B092E0
#define SHARED_S3 D_01B09324
#define SHARED_S4 D_01B093AC
#define SHARED_S5 D_01B093A8
#define SHARED_S6 D_01B09320
#define SHARED_S7 D_01B10250
#define SHARED_S8 particle_mgr_init
#define SHARED_S9 tornado_init_state
#define SHARED_S10 effect_script_start
#define SHARED_S11 D_01B09328
#define SHARED_S12 D_01B005B0
#define SHARED_S13 effect_set_map_color_mod
#define SHARED_S14 effect_task_alloc
#define SHARED_S15 tornado_script_task
#define SHARED_S16 effect_task_enqueue
#define SHARED_S17 tornado_particle_task
#include "shared/func_01B015E8_09439.inc.c"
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
