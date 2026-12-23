#include "paired_scene.h"
#include "ovl_resident.h"

extern Scene9478 *D_01B102F0;
extern u8 D_01B102B0[];

extern void effect_task_free(void *);
extern void effect_target_set_org_mtx(int, int);
extern void effect_motion_seq_end(void *, int);
extern void effect_target_set_visible(int, int);
extern void effect_set_other_allies_visible(int);
extern void effect_set_opponents_visible(int);
extern void effect_camera_free(void);

void zanmato_finish_camera_restore(void)
{
    Scene9478 *s0 = D_01B102F0;
    P8Task *p = s0->scene.reflectionTask;

    if (p != 0) {
        effect_task_free(p);
        s0->scene.reflectionTask = 0;
    }
    effect_target_set_org_mtx(-1, 0);
    effect_motion_seq_end(D_01B102B0, 0);
    effect_target_set_visible(-1, 1);
    effect_set_other_allies_visible(1);
    effect_set_opponents_visible(1);
    MsEffectCameraEnd(0);
    effect_camera_free();
    s0->cleanedUp = 1;
}
