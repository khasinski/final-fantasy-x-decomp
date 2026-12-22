#include "trail_scene.h"

#include "ovl_resident.h"
struct Vec4;
s32 Ch_SetHideEffect(struct Chr *a, s32 b);

void func_01B03E00(float *arg0) {
    Ch_ElemGetPos(func_01B03CD8(), 0, 0, (struct Vec4 *)arg0);
    arg0[3] = 1.0f;
}

void func_01B03E48(void) {
    Ch_SetHideEffect(func_01B03CD8(), 1);
}

void func_01B03E70(void) {
    Ch_SetHideEffect(func_01B03CD8(), 0);
}
