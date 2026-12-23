#include "effect_script.h"
#include "vu0.h"

extern SceneWork *g_scene;
extern void *g_shape_packet_buf;
extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern u8 g_motion_seq[];
extern u8 g_blade_motion_seq[];

extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern void effect_motion_seq_update(void *);
extern void effect_camera_update_all(void);
extern void zanmato_scene_cleanup(void);
extern void effect_task_free(void *);

void PAIRED_STEP(void *a0)
{
    SceneWork *st = g_scene;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        {
            u_long128 *dst = &st->scene.transforms[0].r[3].q;
            u_long128 *src = &st->scene.poses[0].position.q;
            MMI_COPY_VEC_A3(dst, src);
        }
        {
            u_long128 *dst = &st->scene.transforms[1].r[3].q;
            u_long128 *src = &st->scene.poses[1].position.q;
            MMI_COPY_VEC_A3(dst, src);
        }
        effect_motion_seq_update(g_motion_seq);
        effect_motion_seq_update(g_blade_motion_seq);
        effect_camera_update_all();
    } else {
        st->finished = 1;
        zanmato_scene_cleanup();
        effect_task_free(a0);
    }
}
