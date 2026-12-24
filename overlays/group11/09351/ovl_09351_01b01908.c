#include "p8_motion.h"
#include "effect_script.h"
#include "model_particle_scene.h"

extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern ParticleScene9351 *g_scene_work;
extern void *g_ppp_packet_ptr;
extern void *g_shape_packet_buf;

extern void MsEffectTerminate(int);
extern void hellfire_camera_free(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void hellfire_script_task(P8Task *a0)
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
        effect_task_free(a0);
    }
}

void hellfire_particle_task(P8Task *task)
{
    ParticleScene9351 *s = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_ptr) == 1 && s->acknowledged == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
