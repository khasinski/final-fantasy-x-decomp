#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/particle/model_particle_scene.h"
#include "vu0.h"
#include "shared/script/scene_scripts.h"

extern ParticleScene9607 *g_scene_work;
extern P8Motion g_caster_motion_seq;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void effect_camera_free_thunk(void);
extern void effect_task_free(P8Task *);

void dark_hellfire_script_task(P8Task *task) {
    ParticleScene9607 *scene = g_scene_work;
    s32 done;

    done = run_scene_scripts();
    if (done == 0) {
        RestoreParticleSource(scene);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        scene->finished = 1;
        effect_camera_free_thunk();
        effect_task_free(task);
    }
}
