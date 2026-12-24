#include "vector_ops.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "yojimbo_scene.h"
#include "externs.h"
#include "scene_scripts.h"

extern P8Motion g_caster_motion_seq;
extern P8Motion g_gate_motion_seq;

extern void yojimbo_summon_short_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);

#define SCRIPT_TASK yojimbo_summon_short_script_task
#define SCENE_CLEANUP yojimbo_summon_short_scene_cleanup
#include "../../yojimbo_script_task.inc.c"
