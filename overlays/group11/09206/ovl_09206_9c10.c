#include "p9_camera.h"
#include "vu0.h"

P9Track *func_01B0A0D0(P9Camera *a0, s32 a1);

void func_01B09C10(P9Camera *a0, s32 a1, void *a2, void *a3, s32 t0)
{
    P9Track *p = func_01B0A0D0(a0, a1);

    MMI_COPY_LQ_A3(&p->from, a2);
    MMI_COPY_SQ_A3(&p->from);
    MMI_COPY_LQ_A3(&p->to, a3);
    MMI_COPY_SQ_A3(&p->to);
    p->pos = 0;
    p->type = 1;
    p->to.w = 1.0f;
    p->from.w = 1.0f;
    p->step = 1.0f / (float)t0;
}

void func_01B09C98(P9Camera *a0, s32 a1, void *a2, void *a3, s32 t0)
{
    P9Track *p = func_01B0A0D0(a0, a1);
    float z;

    MMI_COPY_LQ_A3(&p->from, a2);
    MMI_COPY_SQ_A3(&p->from);
    MMI_COPY_LQ_A3(&p->to, a3);
    MMI_COPY_SQ_A3(&p->to);
    z = 0.0f;
    p->total = t0;
    p->to.w = z;
    p->from.w = z;
    p->type = 2;
}
