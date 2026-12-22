#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x9F0];
    float vec9F0[4];
    u8 padA00[0x5870];
    void *task6270;
} OvlState_09209_01b045d0;

extern OvlState_09209_01b045d0 *D_01B0BD58;

extern void effect_task_free(void *);
extern void *effect_camera_get_slot(int);

void func_01B045D0(void)
{
    OvlState_09209_01b045d0 *s = D_01B0BD58;

    if (s->task6270 != 0) {
        effect_task_free(s->task6270);
        s->task6270 = 0;
    }
}

void func_01B04610(float *out)
{
    float mtx[16];
    OvlState_09209_01b045d0 *s = D_01B0BD58;

    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out, mtx, s->vec9F0);
}
