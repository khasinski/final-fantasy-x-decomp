#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/particle_part_scene.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"
#include "shared/script/scene_scripts.h"

extern PartScene9348 *g_scene_work;
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_caster_motion_seq;

extern void effect_camera_free_thunk(void);

void ifrit_summon_script_task(P8Task *a0) {
    PartScene9348 *s = g_scene_work;
    s32 r;

    r = run_scene_scripts();
    if (r == 0) {
        copy_vec(s->vec1520, s->vec1560);
        effect_motion_seq_update(&g_yuna_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        s->finished = 1;
        effect_camera_free_thunk();
        effect_task_free(a0);
    }
}
