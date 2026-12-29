/* Effect 09630 (Summon): this task runs two scripts every frame, one for the characters and effects, one for camera
 * and sound, and then updates motions and cameras. The picture darkens, and the caster, hidden at first, comes down
 * together with a prop model. A crystal of 20 parts is drawn at its place, then a flash and a particle burst follow
 * and a second prop appears. Effect 09206 is a longer version, in which the first target plays motions too. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "group11/09206_shiva_summon/three_pass_mesh_state.h"
#include "vu0.h"
#include "shared/script/scene_scripts.h"

extern P8Motion g_caster_motion_seq;
extern P8Motion g_prop_motion_seq;
extern P8Motion g_cloak_motion_seq;
extern MeshEffect09630 *g_scene_work;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, s32, s32);
extern void dark_shiva_summon_scene_cleanup(void);
extern void effect_task_free(void *);

void dark_shiva_summon_script_task(void *task) {
    MeshEffect09630 *work = g_scene_work;
    s32 script_done;

    script_done = run_scene_scripts();
    if (script_done == 0) {
        MMI_COPY_VEC_A3(work->transforms[0].r[3].f, work->poses[0].position.f);
        MMI_COPY_VEC_A3(work->transforms[1].r[3].f, work->poses[1].position.f);
        MMI_COPY_VEC_A3(work->transforms[2].r[3].f, work->poses[2].position.f);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_prop_motion_seq);
        effect_motion_seq_update(&g_cloak_motion_seq);
        effect_camera_update_all();
    } else {
        effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 1, 0);
        work->finished = 1;
        dark_shiva_summon_scene_cleanup();
        effect_task_free(task);
    }
}
