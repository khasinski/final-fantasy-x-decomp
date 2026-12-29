#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/particle/model_particle_scene.h"
#include "packet_state.h"

extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern ParticleScene9649 *g_scene_work;
extern u8 *g_ppp_packet_ptr;

extern void effect_camera_free_thunk(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern s32 effect_script_run(EffectScript *);

void hellfire_script_task(P8Task *task)
{
    ParticleScene9649 *scene = g_scene_work;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    g_ppp_packet_ptr = g_ppp_packet_buf;
    if (effect_script_run(&g_scene_script) == 0) {
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else if (scene->finished == 1) {
        scene->acknowledged = 1;
        effect_camera_free_thunk();
        effect_task_free(task);
    }
}
