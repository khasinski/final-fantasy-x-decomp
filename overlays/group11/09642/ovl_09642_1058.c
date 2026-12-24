#include "p8_motion.h"
#include "effect_script.h"
#include "scene.h"
#include "vu0.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_cloak_motion_seq;
extern Scene9642 *g_scene_work;
extern void *g_shape_packet_buf;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void shiva_summon_short_script_task(P8Task *task)
{
    Scene9642 *work = g_scene_work;
    int finished;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    finished = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (finished == 0) {
        copy_vec4_a3(work->transforms[0].r[3].f, work->poses[0].position.f);
        copy_vec4_a3(work->transforms[1].r[3].f, work->poses[1].position.f);
        copy_vec4_a3(work->transforms[2].r[3].f, work->poses[2].position.f);
        effect_motion_seq_update(&g_yuna_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_cloak_motion_seq);
        effect_camera_update_all();
    } else {
        work->finished = 1;
        effect_task_free(task);
    }
}
