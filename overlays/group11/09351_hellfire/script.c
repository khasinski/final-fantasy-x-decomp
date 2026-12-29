#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/particle/model_particle_scene.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"

extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern ParticleScene9351 *g_scene_work;
extern void *g_ppp_packet_ptr;
extern void *g_shape_packet_buf;

extern void hellfire_camera_free(void);

void hellfire_script_task(P8Task *task)
{
    ParticleScene9351 *s = g_scene_work;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    g_ppp_packet_ptr = g_ppp_packet_buf;
    if (effect_script_run(&g_scene_script) == 0) {
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else if (s->finished == 1) {
        s->acknowledged = 1;
        hellfire_camera_free();
        effect_task_free(task);
    }
}

void hellfire_particle_task(P8Task *task)
{
    ParticleScene9351 *s = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_ptr) == 1 && s->acknowledged == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
