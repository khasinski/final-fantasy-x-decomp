/* Effect 09097 (Provoke): start of the scene; the caster's motion and sound begin here, and a voice line if the
 * caster is Tidus. If the command will give the target the Provoke status, the target is tinted red for a moment and
 * three puffs of four particles come from its attach point 1. provoke_main_task ends the effect when motion,
 * particles and voice are done. The underwater version is 09109. */
#include "shared/motion/motion_sequence.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_api.h"
#include "shared/target/target_shade_pulse.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern int g_hit_delay_frames[];
extern int g_target_success_sound_cmds[];
extern int g_target_miss_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern int g_target_new_status_flags;
extern P8Motion g_caster_motion_seq;
extern TargetShadePulse g_target_shade_pulse;
extern P8SoundFollower g_target_sound_follower;
extern void *g_shape_packet_buf;
extern int g_provoke_frame;
extern int g_hit_frame;
extern int g_voice_started;
extern int g_provoke_succeeded;

extern void provoke_main_task(P8Task *);
extern void voice_start_task(P8Task *);
extern void effect_timed_opt1_particle_burst_task(P8Task *);

int provoke_scene_init(void)
{
    u8 *p = g_ovl_buf;
    int newStatus;
    int flag;
    int idx;
    int val;
    int *dat;
    P8Task *t;

    newStatus = g_target_new_status_flags;
    g_shape_packet_buf = p;
    flag = newStatus >> 10;
    flag &= 1;
    g_provoke_succeeded = flag;
    idx = effect_get_caster_chr_id();
    g_provoke_frame = 0;
    val = g_hit_delay_frames[idx];
    g_hit_frame = val;
    if (flag == 1) {
        TargetShadePulse *q = &g_target_shade_pulse;
        q->shadeR = 1.5f;
        q->shadeG = 0.5f;
        q->shadeB = 0.5f;
        q->shadeFadeFrames = 0x20;
        q->shadeFadeDelay = val;
        q->endFadeFrames = 0x10;
        q->endFadeDelay = 0x28;
        q->targetIndex = 0;
        effect_target_shade_pulse_start(q);
        dat = g_target_success_sound_cmds;
    } else {
        dat = g_target_miss_sound_cmds;
    }
    dat[1] = g_hit_frame;
    effect_sound_follower_start(&g_target_sound_follower, g_ovl_res, dat, 1);
    g_target_sound_follower.target = 0;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    g_voice_started = 0;
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    if (idx == 0) {
        t = effect_task_alloc(voice_start_task);
        t->group = 1;
        effect_task_enqueue(t);
    }
    animated_particle_pool_init(p + 0x20000, 0x80);
    switch (flag) {
    case 1:
        effect_task_enqueue(effect_task_alloc(effect_timed_opt1_particle_burst_task));
        break;
    }
    t = effect_task_alloc(provoke_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
