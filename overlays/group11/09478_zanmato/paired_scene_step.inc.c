#include "shared/script/effect_script.h"
#include "vu0.h"
#include "shared/script/scene_scripts.h"

extern SceneWork *g_scene;
extern u8 g_motion_seq[];
extern u8 g_blade_motion_seq[];

extern int effect_motion_seq_update(void *);
extern void effect_camera_update_all(void);
extern void zanmato_scene_cleanup(void);
extern void effect_task_free(void *);

void PAIRED_STEP(void *task)
{
    SceneWork *scene = g_scene;
    int r;

    r = run_scene_scripts();
    if (r == 0) {
        {
            u_long128 *dst = &scene->scene.transforms[0].r[3].q;
            u_long128 *src = &scene->scene.poses[0].position.q;
            MMI_COPY_VEC_A3(dst, src);
        }
        {
            u_long128 *dst = &scene->scene.transforms[1].r[3].q;
            u_long128 *src = &scene->scene.poses[1].position.q;
            MMI_COPY_VEC_A3(dst, src);
        }
        effect_motion_seq_update(g_motion_seq);
        effect_motion_seq_update(g_blade_motion_seq);
        effect_camera_update_all();
    } else {
        scene->finished = 1;
        zanmato_scene_cleanup();
        effect_task_free(task);
    }
}
