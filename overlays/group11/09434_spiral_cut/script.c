/* Effect 09434 (Spiral Cut): preparation of the scene and its two tasks, for the start function in group11/09434_spiral_cut/spiral_cut_scene_init.c.
 * The script task runs the effect script: the caster gets a weapon afterimage and moves in 50 frames to the near side
 * of the first target, where the hit effect applies the damage to all targets. Its look depends on the result of the
 * overdrive. The particle task ends the effect. The underwater version is 09491. */
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "scene.h"
#include "shared/battle/resident_api.h"
#include "target_pose.h"

extern EffectScript g_scene_script;
extern P8Motion g_motion_seq;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern u8 g_caster_sound_cmds[];
extern int g_motion_seq_done;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_optional_callback_stub(void);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern int effect_target_get_chr_id(int);
extern void effect_sound_follower_start(void *, void *, void *, int);

void spiral_cut_script_task(void *task)
{
    SpiralCutScene *scene = g_scene_work;
    int script_done = effect_script_run(&g_scene_script);
    int motion_done = effect_motion_seq_update(&g_motion_seq);

    if (script_done != 0 && motion_done != 0) {
        scene->done = 1;
        effect_optional_callback_stub();
        effect_task_free(task);
    }
}

void spiral_cut_particle_task(void)
{
    SpiralCutScene *scene = g_scene_work;

    if (particle_mgr_update(g_mgr, g_ppp_packet_buf) == 1 && scene->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void spiral_cut_init_state(void)
{
    SpiralCutScene *scene = g_scene_work;
    P8SoundFollower *sound = &scene->casterSound;

    effect_target_get_pos(-1, scene->origin, 0);
    scene->yaw = effect_target_get_yaw(-1);
    scene->success = MsGetDamageLimit(g_effect_id, effect_target_get_chr_id(0));
    effect_sound_follower_start(sound, g_res_data, g_caster_sound_cmds, 1);
    sound->target = -1;
    scene->afterimageId = -1;
    scene->done = 0;
    g_motion_seq_done = 1;
}
