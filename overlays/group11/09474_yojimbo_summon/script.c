#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "shared/math/vector_ops.h"
#include "shared/yojimbo_scene.h"
#include "effect_runtime.h"
#include "shared/script/scene_scripts.h"

extern P8Motion g_yuna_motion_seq;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_daigoro_motion_seq;
extern P8Motion g_gate_motion_seq;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void yojimbo_summon_scene_cleanup(void);

#define SCRIPT_TASK yojimbo_summon_script_task
#define SCENE_CLEANUP yojimbo_summon_scene_cleanup
#define FULL_SCENE
#include "shared/yojimbo_script_task.inc.c"
