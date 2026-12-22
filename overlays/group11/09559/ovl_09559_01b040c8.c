/* Overlay 09559: rank 505 CameraRoll dispatcher (0x01B040C8..0x01B04150). */
#include "scene_camera.h"

extern char D_01B0B4D0[];
extern char D_01B0B6C8[];

void effect_camera_roll_step_lerp(CameraRoll *, float *);
void effect_camera_roll_step_table(CameraRoll *, float *);
int func_002EF240(const char *, ...);
void effect_debug_error_screen(int, const char *, int);

void effect_camera_roll_step_checked(CameraRoll *a0, float *a1) {
    switch (a0->mode) {
        case 0:
            break;
        case 1:
            effect_camera_roll_step_lerp(a0, a1);
            break;
        case 2:
            effect_camera_roll_step_table(a0, a1);
            break;
        default:
            func_002EF240(D_01B0B6C8, a0->mode);
            effect_debug_error_screen(14, D_01B0B4D0, 0x6BA);
            break;
    }
}
