#include "p8_motion.h"
#include "scene.h"
#include "externs.h"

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

#include "../../reels_script_task.inc.c"

void reels_overdrive_particles_task(P8Task *task) {
    ReelsScene *work = g_scene;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1) {
        if (work->done == 1) {
            effect_caster_weapon_show();
            MsEffectTerminate(g_effect_id);
        }
    }
}

#include "../../reels_target_slots.inc.c"
