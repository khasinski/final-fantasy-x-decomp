#include "scene.h"

#include "ovl_resident.h"
int effect_simple_ovl_ready_poll(void)
{
    if (op_et_cue_busy_check(D_01B02C40) != 0) {
        return 0;
    }
    if (D_01B02C44 == 0) {
        int one = 1;
        MsEffectReady(D_01B02C40, one);
        D_01B02C44 = one;
    }
    if (MsEffectMotionLevel(D_01B02C40) <= 0) {
        return 0;
    }
    effect_simple_single_particle_start();
    D_01B00000.update = effect_run_update_tasks;
    D_01B00000.draw = effect_run_camera_tasks;
    return 0;
}
