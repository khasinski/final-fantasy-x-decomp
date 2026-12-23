/* EE Battle-Effect Overlay: group 0x11, file 09635 (unique 0x01B009C0)
 * Load base: 0x01B00000, .text: 0x01B009C0..0x01B00A70 (1 function)
 */
#include "common.h"

#include "ovl_resident.h"
extern void *D_01B00000[];
extern int D_01B07500;
extern int D_01B07504;

void effect_run_camera_tasks(void);
void effect_run_update_tasks(void);
int hellbiter_load_head_chr_poll(void);
void hellbiter_scene_init(void);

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
    if (D_01B07504 == 0) {
        MsEffectReady(D_01B07500, 1);
        D_01B07504 = ready;
    }
    if (MsEffectMotionLevel(D_01B07500) <= 0) {
        return 0;
    }
    hellbiter_scene_init();
    D_01B00000[3] = effect_run_camera_tasks;
    D_01B00000[4] = effect_run_update_tasks;
    return 0;
}
