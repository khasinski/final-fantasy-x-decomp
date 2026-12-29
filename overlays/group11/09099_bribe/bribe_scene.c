#include "shared/motion/motion_sequence.h"
#include "shared/task/task_transition.h"
#include "bribe_scene_globals.h"

extern int g_result_frames_left;
extern int g_target_new_status_flags2;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_target_motion_seq;
extern const P8MotCmd g_caster_arrival_motion_cmds[];
extern int g_particle_delay_frames[];
extern int g_result_delay_frames[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_bribe_particle;
extern u8 g_particle_sound_seq[];
extern u8 g_particle_sound_cmds[];

extern void bribe_attach_caster_bone_cb(P8PObj *);
extern void bribe_flee_start(void);

void bribe_main_task(P8Task *task)
{
    int a;
    int b;

    if (g_approach_frames_left > 0) {
        if (--g_approach_frames_left == 0) {
            int idx;
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_arrival_motion_cmds);
            idx = g_particle_delay_frames[effect_get_caster_chr_id()];
            particle_mgr_start(&g_particle_mgr, &g_bribe_particle, 0, 0.02f, idx, 0, 0);
            g_bribe_particle.rot.v.y = effect_target_get_yaw(-1);
            g_bribe_particle.on_tick = bribe_attach_caster_bone_cb;
            effect_sound_seq_init(g_particle_sound_seq, g_res_data, g_particle_sound_cmds);
            g_bribe_particle.attachment = g_particle_sound_seq;
            g_result_frames_left = g_result_delay_frames[effect_get_caster_chr_id()] + idx;
        }
    } else if (g_result_frames_left > 0) {
        if (--g_result_frames_left == 0) {
            if ((g_target_new_status_flags2 >> 8) & 1) {
                bribe_flee_start();
            } else {
                effect_apply_damage(-5, 0);
                g_damage_applied = 1;
            }
        }
    }

    a = effect_motion_seq_update(&g_caster_motion_seq);
    effect_motion_seq_update(&g_target_motion_seq);
    b = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    if (b == 1 && g_damage_applied == 1 && a == 1) {
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}
