/* Effect 09635 (Hellbiter): waits until the effect data and the extra model 0x10AF are loaded, then starts the scene.
 * The scene is shared with 09393, the other Hellbiter: up to three copies of the model, one for each target, strike
 * their target twice, first only with a hit motion, then with the damage. This version darkens the screen before the
 * strikes and brightens it again, but has no caster motion and no shake. */
/* EE Battle-Effect Overlay: group 0x11, file 09635 (unique 0x01B009C0)
 * Load base: 0x01B00000, .text: 0x01B009C0..0x01B00A70 (1 function)
 */
#include "common.h"

#include "shared/battle/resident_api.h"
extern void *g_overlay_header[];
extern int g_effect_id;
extern int g_ready_sent;

int effect_run_camera_tasks(void);
int effect_run_update_tasks(void);
int hellbiter_load_head_chr_poll(void);
int hellbiter_scene_init(void);

int hellbiter_ready_poll(void)
{
    int ready;

    if (op_et_cue_busy_check(1) != 0) {
        return 0;
    }
    ready = hellbiter_load_head_chr_poll();
    if (ready != 1) {
        return 0;
    }
    if (g_ready_sent == 0) {
        MsEffectReady(g_effect_id, 1);
        g_ready_sent = ready;
    }
    if (MsEffectMotionLevel(g_effect_id) <= 0) {
        return 0;
    }
    hellbiter_scene_init();
    g_overlay_header[3] = effect_run_camera_tasks;
    g_overlay_header[4] = effect_run_update_tasks;
    return 0;
}
