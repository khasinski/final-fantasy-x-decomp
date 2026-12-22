#include "paired_scene.h"
#include "ovl_resident.h"

extern Scene9478 *D_01B102F0;
extern u8 D_01B102B0[];

extern void effect_task_free(void *);
extern void effect_target_set_org_mtx(int, int);
extern void effect_motion_seq_end(void *, int);
extern void effect_target_set_visible(int, int);
extern void func_01B09B78(int);
extern void func_01B09C30(int);
extern void func_01B0D768(void);

void func_01B08840(void)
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
    func_01B09B78(1);
    func_01B09C30(1);
    MsEffectCameraEnd(0);
    func_01B0D768();
    s0->cleanedUp = 1;
}
