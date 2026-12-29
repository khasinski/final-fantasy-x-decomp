#include "common.h"
#include "ffx/oef2_sound.h"
#include "families/death_magic/reaper_target.h"

extern int g_effect_id;
extern Oef2SoundCue *g_hit_sound_cue;
extern int g_hits_done;
extern int g_hit_target_count;
extern int g_hit_started_count;

#ifdef FFX_EFFECT_JP
extern int death_fury_ppp_step_part(void *);
#else
extern void death_fury_ppp_step_part(void *);
#endif
extern int MsSetDamage(int a, int v, int z);
extern int particle_free_pobject_done(void *);

int reaper_targets_update(ReaperTarget *targets)
{
    ReaperTarget *target = targets;
    int i;

    for (i = 0; i < g_hit_started_count; i++, target++) {
        if (target->framesLeft != 0) {
            if (target->framesLeft == REAPER_FRAMES) {
                op_oef2_se_3d_on(g_hit_sound_cue, target->partMatrix, 256);
            }
            death_fury_ppp_step_part(target->part);
            if (--target->framesLeft == REAPER_HIT_FRAME) {
                int a;
                if (++g_hit_started_count > g_hit_target_count) {
                    g_hit_started_count = g_hit_target_count;
                }
                a = g_effect_id;
#ifndef FFX_EFFECT_JP
                __asm__("" : "+r"(a) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
#endif
                MsSetDamage(a, target->id, 0);
            }
            if (target->framesLeft == 0) {
                int dummy = g_hit_started_count;
                __asm__("" : : "r"(dummy)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                particle_free_pobject_done(target->part);
            }
        }
    }
    target = targets;
    for (i = 0; i < g_hit_target_count; i++, target++) {
        if (target->framesLeft != 0) {
            return 1;
        }
    }
    g_hits_done = 1;
    return 0;
}
