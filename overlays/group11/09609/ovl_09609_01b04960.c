#include "scene.h"
#include "vu0.h"

void func_01B04960(void) {
    FlightScene *work = D_01B0DF78;
    P8PObj *sub = &work->objects[16];
    float *dst;
    float *src;

    func_01B09F18(&D_01B0DEB0, sub, 0x10, 0, 0, 0, 0.1f);
    dst = sub->trans.f;
    src = work->origin.f;
    MMI_COPY_VEC_A3(dst, src);
    sub->rot.v.y = *(float *)((u8 *)work + 0x8000 + (offsetof(FlightScene, yaw) - 0x8000));
}
