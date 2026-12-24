#include "p8_motion.h"
#include "effect_script.h"
#include "task_transition.h"

extern P8Motion g_caster_motion_seq;
extern EffectScript g_scene_script;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern void effect_task_terminate_after_delay(P8Task *);

extern int effect_motion_seq_update(P8Motion *);
extern s32 effect_script_run(EffectScript *);
extern s32 particle_mgr_update(void *, void *);

void mana_beam_main_task(P8Task *s2)
{
    s32 s0 = effect_motion_seq_update(&g_caster_motion_seq);
    s32 s1 = effect_script_run(&g_scene_script);

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s0 == 1 && s1 == 1) {
        SetTaskCountdown(s2, 3, effect_task_terminate_after_delay);
    }
}
