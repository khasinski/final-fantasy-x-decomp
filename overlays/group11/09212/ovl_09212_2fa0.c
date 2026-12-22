#include "vu0.h"
#include "p8_types.h"
#include "model_trail.h"

extern u8 *D_01B0A8E8;
extern u8 D_01B0A7A0[];

void **particle_mgr_get_shape_anim(void *a0, int a1);
void func_01B01DC8(ModelTrail *trail, TrailRes *resource);
void particle_mgr_free(void *a0, void *a1);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void func_01B02F80(P8Task *);

#define SHARED_FN func_01B02FA0
#define SHARED_S1 D_01B0A8E8
#define SHARED_S2 particle_mgr_get_shape_anim
#define SHARED_S3 D_01B0A7A0
#define SHARED_S4 func_01B01DC8
#define SHARED_S5 particle_mgr_free
#define SHARED_S6 particle_mgr_start
#define SHARED_S7 effect_target_make_scale_rot_mtx
#define SHARED_S8 effect_task_alloc
#define SHARED_S9 func_01B02F80
#define SHARED_S10 effect_task_enqueue
#include "shared/func_01B02FA0_09212.inc.c"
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
