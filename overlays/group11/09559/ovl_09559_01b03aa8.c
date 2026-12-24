/* Overlay 09559: rank 69 track selector and dispatcher (0x01B03AA8..0x01B03B9C). */
#include "scene_camera.h"

extern char g_kacam_file_name[];
extern char g_msg_illegal_move_camera_sts[];

void effect_camera_track_step_lerp(CameraTrack *, float *);
void effect_camera_track_step_vel(CameraTrack *, float *);
void effect_camera_track_step_table(CameraTrack *, float *);
void effect_camera_track_step_table_eased(CameraTrack *, float *);
void effect_camera_track_step_orbit(CameraTrack *, float *);
void effect_camera_track_step_orbit_eased(CameraTrack *, float *);
int printf(const char *, ...);
void effect_debug_error_screen(int, const char *, int);

CameraTrack *effect_camera_get_track(SceneCamera *a0, int a1) {
    return (a1 == 0) ? &a0->eyeTrack : &a0->refTrack;
}

void effect_camera_track_step_checked(CameraTrack *a0, float *a1) {
    switch (a0->mode) {
        case 0:
            break;
        case 1:
            effect_camera_track_step_lerp(a0, a1);
            break;
        case 2:
            effect_camera_track_step_vel(a0, a1);
            break;
        case 3:
            effect_camera_track_step_table(a0, a1);
            break;
        case 4:
            effect_camera_track_step_table_eased(a0, a1);
            break;
        case 5:
            effect_camera_track_step_orbit(a0, a1);
            break;
        case 6:
            effect_camera_track_step_orbit_eased(a0, a1);
            break;
        default:
            printf(g_msg_illegal_move_camera_sts, a0->mode);
            effect_debug_error_screen(14, g_kacam_file_name, 0x59C);
            break;
    }
}
