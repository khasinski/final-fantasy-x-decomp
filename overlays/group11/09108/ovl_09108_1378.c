/* Effect 09108 (Threaten, underwater): start of the scene; the caster's motion begins here. If the command will give
 * the target the Threaten status, threaten_uw_main_task draws the target with a blue glow, shakes it from side to
 * side and applies the result; otherwise only the result is applied. Same scene as 09096, whose glow and shake code
 * it uses, but without the voice line. */
#include "p8_motion.h"
#include "p8_effects.h"
#include "externs.h"

extern int g_target_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern u8 g_target_base_pos[];
extern P8SoundFollower g_target_sound_follower;
extern void *g_target_mdc;
extern u8 g_sound_oef2_data[];
extern u8 g_work_mem[];

extern void effect_target_get_pos(int, void *, int);
extern void threaten_target_apply_tex_and_mdc(void);
extern void effect_sound_follower_start(P8SoundFollower *, void *, int *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void threaten_uw_main_task(P8Task *);

int threaten_uw_scene_init(void)
{
    int flag;
    int idx;
    int val;

    g_target_mdc = g_work_mem;
    flag = (g_target_new_status_flags >> 11) & 1;
    g_threaten_succeeded = flag;
    idx = effect_get_caster_chr_id();
    g_threaten_frame = 0;
    val = g_hit_delay_frames[idx];
    g_hit_frames_left = val;
    if (flag == 1) {
        effect_target_get_pos(0, g_target_base_pos, 0);
        threaten_target_apply_tex_and_mdc();
        effect_target_set_draw_en_effect(0, 1);
        g_target_sound_cmds[1] = g_hit_frames_left;
        effect_sound_follower_start(&g_target_sound_follower, g_sound_oef2_data, g_target_sound_cmds, 1);
        g_target_sound_follower.target = 0;
    } else {
        g_hit_frames_left = val + 0xF;
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(threaten_uw_main_task));
    return 0;
}
