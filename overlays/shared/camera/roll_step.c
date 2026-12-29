/* Overlay 09559: rank 505 CameraRoll dispatcher (0x01B040C8..0x01B04150). */
#include "scene_camera.h"

extern char g_kacam_file_name[];
extern char g_msg_illegal_rot_camera_sts[];

void effect_camera_roll_step_lerp(CameraRoll *, float *);
void effect_camera_roll_step_table(CameraRoll *, float *);
int printf(const char *, ...);
void effect_debug_error_screen(int, const char *, int);

void effect_camera_roll_step_checked(CameraRoll *roll, float *out) {
    switch (roll->mode) {
        case 0:
            break;
        case 1:
            effect_camera_roll_step_lerp(roll, out);
            break;
        case 2:
            effect_camera_roll_step_table(roll, out);
            break;
        default:
            printf(g_msg_illegal_rot_camera_sts, roll->mode);
            effect_debug_error_screen(14, g_kacam_file_name, 0x6BA);
            break;
    }
}
