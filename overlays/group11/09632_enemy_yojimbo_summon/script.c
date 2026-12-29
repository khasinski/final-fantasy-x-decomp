/* Effect 09632 (Summon): this task runs two scripts every frame, one for the characters and effects, one for camera
 * and sound. The picture warps, the map disappears and particles play in the dark. After 200 frames the map is back
 * and the caster, hidden until then, stands there with a prop model (0x3016). Both play a motion while two particle
 * effects repeat every 100 frames; then the prop is hidden and the cleanup removes it. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "packet_state.h"
#include "scene_work.h"
#include "vu0.h"
#include "shared/script/scene_scripts.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern P8Motion g_caster_motion_seq;
extern P8Motion g_gate_motion_seq;

extern void MsEffectTerminate(int);
extern void dark_yojimbo_summon_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_camera_update_all(void);

void dark_yojimbo_summon_script_task(P8Task *task)
{
    YojimboScene *scene = g_scene_work;
    int finished;

    finished = run_scene_scripts();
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
