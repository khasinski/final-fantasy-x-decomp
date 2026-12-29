#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "shared/math/vector_ops.h"
#include "scene.h"

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern void *g_shape_packet_buf;

extern void energy_rain_uw_cleanup_stub(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

#define ENERGY_RAIN_CLEANUP energy_rain_uw_cleanup_stub
#include "group11/09436_energy_rain/energy_rain_script_task.inc.c"
#undef ENERGY_RAIN_CLEANUP
