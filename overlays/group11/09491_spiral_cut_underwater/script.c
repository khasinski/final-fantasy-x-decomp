/* Effect 09491 (Spiral Cut, underwater): the two tasks and the start state of the scene. The effect script moves the
 * caster in 30 frames to a place in front of the first target, where a particle starts, the damage of all targets is
 * applied and the screen flashes. After 20 frames the caster moves back in 30 frames. These steps are in
 * approach.c. 09434 is the version above water and uses the same init. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "common.h"
#include "shared/battle/resident_api.h"
#include "target_pose.h"
#include "group11/09434_spiral_cut/spiral_cut_scene.h"

extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_effect_id;
extern u8 g_caster_sound_cmds[];
extern int g_caster_motion_seq_done;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_optional_callback_stub(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

void spiral_cut_script_task(P8Task *task)
{
    SpiralCutWork *w = g_scene_work;
    int a = effect_script_run(&g_scene_script);
    int b = effect_motion_seq_update(&g_caster_motion_seq);

    if (a != 0 && b != 0) {
        w->finished = 1;
        effect_optional_callback_stub();
        effect_task_free(task);
    }
}

void spiral_cut_particle_task(P8Task *task)
{
    SpiralCutWork *w = g_scene_work;

    if (particle_mgr_update(&g_mgr, g_ppp_packet_buf) == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void spiral_cut_init_state(void)
{
    SpiralCutWork *w = g_scene_work;
    P8SoundFollower *sound = &w->casterSound;

    effect_target_get_pos(-1, &w->origin, 0);
    w->yaw = effect_target_get_yaw(-1);
    w->success = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
    effect_sound_follower_start(sound, g_res_data, g_caster_sound_cmds, 1);
    sound->target = -1;
    w->afterimage = -1;
    w->finished = 0;
    g_caster_motion_seq_done = 1;
}
