#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "externs.h"
#include "scene.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_gate_motion_seq;

extern void MsEffectTerminate(int);
extern void dark_yojimbo_summon_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void dark_yojimbo_summon_script_task(P8Task *task)
{
    YojimboScene *scene = g_scene_work;
    int finished;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    finished = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (finished == 0) {
        copy_vec(scene->casterMatrix[3], scene->casterPosition);
        copy_vec(scene->gateMatrix[3], scene->gatePosition);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_gate_motion_seq);
        effect_camera_update_all();
    } else {
        scene->finished = 1;
        dark_yojimbo_summon_scene_cleanup();
        effect_task_free(task);
    }
}

void yojimbo_summon_particle_task(P8Task *task)
{
    YojimboScene *scene = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && scene->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
