/* Effect 09642: short version of the last part of the scene in 09206; no battle command uses it. This task runs two
 * scripts every frame, one for the characters and effects, one for camera and sound. The caster appears with a prop
 * model (0x3013) in a burst of particles and disappears after 50 frames; then the prop gives off sparks. At the end
 * the first target appears with the prop, plays a motion, and the picture brightens. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "scene_work.h"
#include "vu0.h"
#include "shared/script/scene_scripts.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern P8Motion g_yuna_motion_seq;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_cloak_motion_seq;
extern Scene9642 *g_scene_work;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern void effect_camera_update_all(void);

void shiva_summon_short_script_task(P8Task *task)
{
    Scene9642 *work = g_scene_work;
    int finished;

    finished = run_scene_scripts();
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
