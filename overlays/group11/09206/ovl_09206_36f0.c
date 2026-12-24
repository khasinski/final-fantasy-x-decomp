/* Effect 09206: Summoning scene of an aeon. This task runs two scripts every frame, one for the characters and
 * effects, one for camera and sound, then updates motions and cameras. The background darkens, the aeon, hidden at
 * first, comes down in front of the first target of the effect, a crystal of 20 parts is drawn, and a flash and blur
 * follow. Effect 09630 (command Summon) is a variant with the same prop models. */
#include "p8_motion.h"
#include "effect_script.h"
#include "three_pass_mesh_state.h"

#include "vector_ops.h"
extern u8 *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_yuna_motion_seq;
extern P8Motion g_shiva_motion_seq;
extern P8Motion g_prop_motion_seq;
extern P8Motion g_cloak_motion_seq;
extern MeshEffect09206 *g_scene_work;
extern u8 *g_shape_packet_buf;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern s32 effect_script_run(EffectScript *);

void shiva_summon_script_task(P8Task *a0)
{
    MeshEffect09206 *s1 = g_scene_work;
    s32 s0;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s0 = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (s0 == 0) {
        copy_vec(s1->transforms[0].r[3].f, s1->poses[0].position.f);
        copy_vec(s1->transforms[1].r[3].f, s1->poses[1].position.f);
        copy_vec(s1->transforms[2].r[3].f, s1->poses[2].position.f);
        copy_vec(s1->transforms[3].r[3].f, s1->poses[3].position.f);
        effect_motion_seq_update(&g_yuna_motion_seq);
        effect_motion_seq_update(&g_shiva_motion_seq);
        effect_motion_seq_update(&g_prop_motion_seq);
        effect_motion_seq_update(&g_cloak_motion_seq);
        effect_camera_update_all();
    } else {
        s1->finished = 1;
        effect_task_free(a0);
    }
}
