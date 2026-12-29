#include "shared/draw/model/model_emitter_init.h"

extern ParticleScene9607 *g_scene_work;
extern struct YiMesh1854D8 *g_ground_slab_mesh;
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void hellfire_slab_emitter_task(P8Task *);
extern void hellfire_slab_pieces_emit_task(P8Task *);

#define SHARED_FN hellfire_slab_emitter_start
#define SHARED_S1 g_scene_work
#define SHARED_S2 g_ground_slab_mesh
#define SHARED_S3 effect_task_alloc
#define SHARED_S4 hellfire_slab_emitter_task
#define SHARED_S5 effect_task_enqueue
#define SHARED_S6 hellfire_slab_pieces_emit_task
#include "group11/09607_hellfire/hellfire_slab_emitter_start.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
