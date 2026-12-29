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

CameraTrack *effect_camera_get_track(SceneCamera *camera, int trackIndex) {
    return (trackIndex == 0) ? &camera->eyeTrack : &camera->refTrack;
}

void effect_camera_track_step_checked(CameraTrack *track, float *out) {
    switch (track->mode) {
        case 0:
            break;
        case 1:
            effect_camera_track_step_lerp(track, out);
            break;
        case 2:
            effect_camera_track_step_vel(track, out);
            break;
        case 3:
            effect_camera_track_step_table(track, out);
            break;
        case 4:
            effect_camera_track_step_table_eased(track, out);
            break;
        case 5:
            effect_camera_track_step_orbit(track, out);
            break;
        case 6:
            effect_camera_track_step_orbit_eased(track, out);
            break;
        default:
            printf(g_msg_illegal_move_camera_sts, track->mode);
            effect_debug_error_screen(14, g_kacam_file_name, 0x59C);
            break;
    }
}
