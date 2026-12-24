/* Effect 09096 (Threaten): start of the scene; the caster's motion and voice line begin here. If the command will
 * give the target the Threaten status, a sound plays and threaten_main_task draws the target with a blue glow, shakes
 * it from side to side and applies the result; otherwise only the result is applied. The wait before the hit depends
 * on the caster. The underwater version is 09108. */
#include "p8_motion.h"
#include "p8_effects.h"
#include "externs.h"

extern int g_target_new_status_flags;
extern int g_hit_delay_frames[];
extern int g_target_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern P8SoundFollower g_target_sound_follower;
extern u8 g_sound_oef2_data[];
extern u8 g_work_mem[];

extern int effect_get_caster_chr_id(void);
extern void threaten_target_apply_tex_and_mdc(void);
extern void effect_sound_follower_start(P8SoundFollower *, void *, int *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void voice_start_task(P8Task *);
extern void threaten_main_task(P8Task *);

int threaten_scene_init(void)
{
    int flag;
    int idx;
    int val;
    P8Task *t;

    g_target_mdc = g_work_mem;
    flag = (g_target_new_status_flags >> 11) & 1;
    g_threaten_succeeded = flag;
    idx = effect_get_caster_chr_id();
    g_threaten_frame = 0;
    val = g_hit_delay_frames[idx];
    g_target_delay_frames_left = val;
    if (flag == 1) {
        effect_target_get_pos(0, g_target_base_pos, 0);
        threaten_target_apply_tex_and_mdc();
        effect_target_set_draw_en_effect(0, 1);
        g_target_sound_cmds[1] = g_target_delay_frames_left;
        effect_sound_follower_start(&g_target_sound_follower, g_sound_oef2_data, g_target_sound_cmds, 1);
        g_target_sound_follower.target = 0;
    } else {
        g_target_delay_frames_left = val + 0xF;
    }
    g_voice_started = 0;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    t = effect_task_alloc(voice_start_task);
    t->group = 1;
    effect_task_enqueue(t);
    effect_task_enqueue(effect_task_alloc(threaten_main_task));
    return 0;
}
