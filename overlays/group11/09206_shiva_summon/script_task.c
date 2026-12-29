/* Effect 09206: Summoning scene of an aeon. This task runs two scripts every frame, one for the characters and
 * effects, one for camera and sound, then updates motions and cameras. The background darkens, the aeon, hidden at
 * first, comes down in front of the first target of the effect, a crystal of 20 parts is drawn, and a flash and blur
 * follow. Effect 09630 (command Summon) is a variant with the same prop models. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "three_pass_mesh_state.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/effect_api.h"
#include "shared/script/scene_scripts.h"
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_shiva_motion_seq;
extern P8Motion g_prop_motion_seq;
extern P8Motion g_cloak_motion_seq;
extern MeshEffect09206 *g_scene_work;


void shiva_summon_script_task(P8Task *task)
{
    MeshEffect09206 *work = g_scene_work;
    s32 s0;

    s0 = run_scene_scripts();
    if (s0 == 0) {
        copy_vec(work->transforms[0].r[3].f, work->poses[0].position.f);
        copy_vec(work->transforms[1].r[3].f, work->poses[1].position.f);
        copy_vec(work->transforms[2].r[3].f, work->poses[2].position.f);
        copy_vec(work->transforms[3].r[3].f, work->poses[3].position.f);
        effect_motion_seq_update(&g_yuna_motion_seq);
        effect_motion_seq_update(&g_shiva_motion_seq);
        effect_motion_seq_update(&g_prop_motion_seq);
        effect_motion_seq_update(&g_cloak_motion_seq);
        effect_camera_update_all();
    } else {
        work->finished = 1;
        effect_task_free(task);
    }
}
