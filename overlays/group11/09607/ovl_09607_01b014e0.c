#include "p8_motion.h"
#include "effect_script.h"
#include "model_particle_scene.h"
#include "vu0.h"

extern ParticleScene9607 *g_scene_work;
extern u32 g_shape_packet_buf;
extern u32 g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void effect_camera_free_thunk(void);
extern void effect_task_free(P8Task *);

void dark_hellfire_script_task(P8Task *task)
{
    ParticleScene9607 *scene = g_scene_work;
    int scriptEnded;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    scriptEnded = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (scriptEnded == 0) {
        RestoreParticleSource(scene);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        scene->finished = 1;
        effect_camera_free_thunk();
        effect_task_free(task);
    }
}
