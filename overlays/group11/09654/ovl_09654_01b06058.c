#include "paired_scene.h"
#include "ovl_resident.h"

extern Scene9654 *g_state_db20;
extern u8 g_sym_dae0[];

extern void effect_task_free(void *);
extern void effect_target_set_org_mtx(int, int);
extern void effect_motion_seq_end(void *, int);
extern void effect_target_set_visible(int, int);
extern void effect_set_other_allies_visible(int);
extern void effect_set_opponents_visible(int);
extern void effect_camera_free(void);

int zanmato_is_unslicable_mode(void)
{
    return g_state_db20->mode == 0;
}

void zanmato_finish_camera_restore(void)
{
    Scene9654 *st = g_state_db20;
    P8Task *p = st->scene.reflectionTask;

    if (p != 0) {
        effect_task_free(p);
        st->scene.reflectionTask = 0;
    }
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(g_sym_dae0, 0);
    effect_target_set_visible(-1, 1);
    effect_set_other_allies_visible(1);
    effect_set_opponents_visible(1);
    MsEffectCameraEnd(0);
    effect_camera_free();
    st->cleanedUp = 1;
}
