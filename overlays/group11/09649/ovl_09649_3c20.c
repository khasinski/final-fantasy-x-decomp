#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x2E30];
    u8 sub2E30[0x10];
} Work3C20;

extern Work3C20 *g_scene_work;
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern void *effect_camera_get_slot(int);
extern void effect_targets_get_center_pos(void *);

void hellfire_restore_gray_fade(void)
{
    effect_screen_fade_gray_start(g_scene_work->sub2E30, 30, 0, 0.5f, 1.0f);
}

void hellfire_targets_center_cam_local(void *dst)
{
    float mtx[16];
    float vec[4];
    sceVu0InversMatrix(mtx, effect_camera_get_slot(0));
    effect_targets_get_center_pos(vec);
    sceVu0ApplyMatrix(dst, mtx, vec);
}
