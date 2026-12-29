/* Effect 09609 (Element, Attack, Status and Aurochs Reels): the task that directs the overdrive. It first runs the
 * window in which the player stops three reels within 20 seconds, and hands the symbols to the battle code. That
 * returns up to four attacks with their targets, and the task plays the matching script for each one: the caster's
 * weapon flies at the targets and deals the damage. Also used by 09735, 09737, 09739 and 09741 (other languages). */
#include "shared/motion/motion_sequence.h"
#include "shared/battle/overdrive/reels_scene_work.h"
#include "shared/draw/packet/packet_state.h"

extern EffectScriptWord g_limit_window_script_code;
extern EffectScriptWord *g_reel_result_scripts[];
extern s32 g_target_count;
extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;

extern void MsEffectTerminate(int);
extern int MsRestartMagicCamera(s32);
extern u8 *MsGetTargetListWakka(int, s32 *, s32, s32 *);
extern void reels_scene_cleanup_unpause(void);
extern int effect_motion_seq_update(P8Motion *);
extern s32 particle_mgr_update(void *, void *);
extern void effect_controller_poll_history(void);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run(EffectScript *);

void reels_overdrive_build_target_slots(void);

#include "reels_script_task.inc.c"

void reels_overdrive_particles_task(P8Task *task) {
    ReelsScene *work = g_scene;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (work->done == 1) {
            effect_caster_weapon_show();
            MsEffectTerminate(g_effect_id);
        }
    }
}

#include "reels_target_slots.inc.c"
