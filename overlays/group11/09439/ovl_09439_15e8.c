/* EE Battle-Effect Overlay: group 0x11, file 09439 (0x01B015E8..0x01B016E8)
 * Load base: 0x01B00000, .text: 0x01B015E8..0x01B016E8 (1 function)
 */
#include "effect_script.h"
#include "ffx/oef2.h"
#include "scene.h"

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00588[];
extern void *D_01B08118;
extern EffectScript D_01B08120;
extern void *D_01B081A4;
extern Oef2Hdr D_01B0DF70;
extern u8 D_01BD3200[];


void particle_mgr_init(P8PppMgr *, void *, void *, int);
void dragon_fang_init_state(void);
void effect_script_start(EffectScript *, EffectScriptWord *);
void effect_set_map_color_mod(int);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

#define SHARED_FN effect_script_work_scene_init
#define SHARED_S1 D_01BD3200
#define SHARED_S2 D_01B080D8
#define SHARED_S3 D_01B0811C
#define SHARED_S4 D_01B081A4
#define SHARED_S5 D_01B081A0
#define SHARED_S6 D_01B08118
#define SHARED_S7 D_01B0DF70
#define SHARED_S8 particle_mgr_init
#define SHARED_S9 dragon_fang_init_state
#define SHARED_S10 effect_script_start
#define SHARED_S11 D_01B08120
#define SHARED_S12 D_01B00588
#define SHARED_S13 effect_set_map_color_mod
#define SHARED_S14 effect_task_alloc
#define SHARED_S15 dragon_fang_script_task
#define SHARED_S16 effect_task_enqueue
#define SHARED_S17 dragon_fang_particle_task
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
