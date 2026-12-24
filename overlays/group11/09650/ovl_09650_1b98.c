#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"
#include "scene.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern void *g_shape_packet_buf;

extern void MsEffectTerminate(int);
extern void diamond_dust_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void diamond_dust_script_task(P8Task *task)
{
    DiamondDustWork *work = g_scene_work;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        copy_vec(&work->casterMatrix.r[3], &work->casterPosition);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        work->finished = 1;
        diamond_dust_scene_cleanup();
        effect_task_free(task);
    }
}

void diamond_dust_particle_task(P8Task *task)
{
    DiamondDustWork *work = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && work->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
