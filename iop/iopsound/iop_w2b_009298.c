#include "iopsound.h"

#include "types/FadeParam.h"

extern s32 D_019328;
extern FadeParam D_122440;

void func_009298(s32 time, s32 target) {
    s32 val;
    FadeParam *p;

    val = target << 12;
    val |= 0x800;

#if IOP_SOUND_VERSION != 0x136
    if (D_019328 != 120) {
        time *= 60;
        time /= 50;
    }

#endif
    p = &D_122440;
    val -= p->val;
    p->delta = val / time;
    p->cnt = time;
}
