#include "shared/math/vector_ops.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "group11/09474_yojimbo_summon/yojimbo_scene.h"
#include "packet_state.h"
#include "shared/script/scene_scripts.h"

extern P8Motion g_caster_motion_seq;
extern P8Motion g_gate_motion_seq;

extern void yojimbo_summon_short_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);

#define SCRIPT_TASK yojimbo_summon_short_script_task
#define SCENE_CLEANUP yojimbo_summon_short_scene_cleanup
#include "group11/09474_yojimbo_summon/yojimbo_script_task.inc.c"
