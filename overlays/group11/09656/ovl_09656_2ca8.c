#include "init_model_emitter.h"

extern ParticleScene9607 *D_01B0A988;
extern struct YiMesh1854D8 *D_01B0A98C;
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void func_01B02C28(P8Task *);
extern void func_01B01F40(P8Task *);

#define SHARED_FN func_01B02CA8
#define SHARED_S1 D_01B0A988
#define SHARED_S2 D_01B0A98C
#define SHARED_S3 effect_task_alloc
#define SHARED_S4 func_01B02C28
#define SHARED_S5 effect_task_enqueue
#define SHARED_S6 func_01B01F40
#include "shared/func_01B03ED8_09607.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
