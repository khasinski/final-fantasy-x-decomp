#include "p8_motion.h"
#include "effect_script.h"
#include "three_pass_mesh_state.h"
#include "vu0.h"

extern s32 g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_prop_motion_seq;
extern P8Motion g_cloak_motion_seq;
extern MeshEffect09630 *g_scene_work;
extern s32 g_shape_packet_buf;

extern void shape_draw_work_reset(void);
extern s32 effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void effect_screen_fade_gray_start(P8Fade *, s32, s32, float, float);
extern void dark_shiva_summon_scene_cleanup(void);
extern void effect_task_free(void *);

void dark_shiva_summon_script_task(void *task) {
    MeshEffect09630 *work = g_scene_work;
    s32 script_done;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    script_done = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (script_done == 0) {
        MMI_COPY_VEC_A3(work->transforms[0].r[3].f, work->poses[0].position.f);
        MMI_COPY_VEC_A3(work->transforms[1].r[3].f, work->poses[1].position.f);
        MMI_COPY_VEC_A3(work->transforms[2].r[3].f, work->poses[2].position.f);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_prop_motion_seq);
        effect_motion_seq_update(&g_cloak_motion_seq);
        effect_camera_update_all();
    } else {
        effect_screen_fade_gray_start(&work->fades[1], 1, 0, 0.5f, 1.0f);
        work->finished = 1;
        dark_shiva_summon_scene_cleanup();
        effect_task_free(task);
    }
}
