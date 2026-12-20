#include "trail_scene.h"
#include "vu0.h"

void func_01B02340(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[17];
    /* DEBT(REG): use v1 for the high scene offset after the copy. */

    func_01B07360(&D_01B0B2D0, w, 0x11, 0, 0, 0, 0.1f);
    MMI_COPY_VEC_A3((&w->trans), &s->origin);
    w->rot.v.y = *(float *)((u8 *)s + 0x8000 + (offsetof(TrailScene, yaw) - 0x8000));
}
