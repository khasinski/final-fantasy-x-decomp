#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "scene.h"
#include "shared/math/vector_ops.h"

extern u8 *g_shape_packet_buf;
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void energy_rain_clear_caster_mtx(void);
extern void effect_task_free(void *);

#define ENERGY_RAIN_CLEANUP energy_rain_clear_caster_mtx
#include "shared/energy_rain_script_task.inc.c"
#undef ENERGY_RAIN_CLEANUP
