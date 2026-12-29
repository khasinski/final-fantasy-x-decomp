/* Effect 09688 (Element, Attack, Status and Aurochs Reels, underwater): the scene task of the overdrive. It runs the
 * reel window script, asks the battle code for the target groups of the result, and plays one attack script per
 * group. In these the thrown ball is drawn from the model of the caster's weapon. Also used by 09736, 09738, 09740
 * and 09742, the versions for other languages. */
#include "shared/motion/motion_sequence.h"
#include "reels_underwater_scene_work.h"

extern EffectScriptWord g_limit_window_script_code;
extern EffectScriptWord *g_reel_result_scripts[];
extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern void *g_shape_packet_buf;

extern int MsRestartMagicCamera(s32);
extern void reels_overdrive_build_target_slots(void);
extern void reels_scene_cleanup_unpause(void);
extern s32 effect_target_get_chr_id(s32);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_controller_poll_history(void);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run(EffectScript *);

#include "reels_script_task.inc.c"
