#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x9F0];
    float vec9F0[4];
    u8 padA00[0x5870];
    void *task6270;
} OvlState_09209_01b045d0;

extern OvlState_09209_01b045d0 *g_scene_work;

extern void effect_task_free(void *);
extern void *effect_camera_get_slot(int);

void diamond_dust_shatter_stop(void)
{
    OvlState_09209_01b045d0 *s = g_scene_work;

    if (s->task6270 != 0) {
        effect_task_free(s->task6270);
        s->task6270 = 0;
    }
}

void diamond_dust_focus_to_cam_local(float *out)
{
    float mtx[16];
    OvlState_09209_01b045d0 *s = g_scene_work;

    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    sceVu0ApplyMatrix(out, mtx, s->vec9F0);
}
