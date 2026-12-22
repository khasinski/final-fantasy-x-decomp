#include "scene.h"
#include "ovl_resident.h"

extern int D_01B004A0[];
extern int D_01B004B0[];

extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern int effect_target_get_model_id(int);
extern void effect_targets_apply_int(int);

void func_01B00D88(void)
{
    TargetScene *s2 = D_01B09098;
    TargetMotion_09492 *s1 = &s2->motion;
    int res;

    effect_target_get_pos(-1, s2->origin, 0);
    s2->yaw = effect_target_get_yaw(-1);

    res = -1;
    {
        int id = MsGetBattleScene();
        int idx = 0;
        int *p0 = D_01B004A0;
        for (; *p0 != -1; p0++, idx++) {
            if (*p0 == id) {
                res = idx;
                break;
            }
        }
    }
    s1->preset = res;
    if (res == -1) {
        int id = effect_target_get_model_id(0);
        int idx = 0;
        int *p0 = D_01B004B0;
        for (; *p0 != -1; p0++, idx++) {
            if (*p0 == id) {
                res = idx;
                break;
            }
        }
        if (res != -1) {
            s1->alternate = res;
            s1->preset = -2;
        }
    }

    s1->limitRadius = 0;
    s1->alternateSide = 0;
    effect_targets_apply_int(-1);
    s2->character = -1;
    s2->done = 0;
    D_01B09078.done = 1;
}
