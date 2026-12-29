#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "group11/09348_ifrit_summon/particle_part_scene.h"
#include "scene_resources.h"
#include "vu0.h"
#include "shared/script/scene_scripts.h"

extern PartScene9612 *g_scene_work;
extern P8Motion g_caster_motion_seq;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_free_thunk(void);
extern void effect_task_free(P8Task *);

void dark_ifrit_summon_script_task(P8Task *task) {
    PartScene9612 *s = g_scene_work;
    s32 r;

    r = run_scene_scripts();
    if (r == 0) {
        MMI_COPY_VEC_A3(s->matrix[3], s->position);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        s->finished = 1;
        effect_camera_free_thunk();
        effect_task_free(task);
    }
}
